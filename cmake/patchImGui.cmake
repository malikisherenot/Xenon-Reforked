function(patch_source file marker anchor replacement)
    file(READ "${file}" content)
    string(FIND "${content}" "${marker}" patched)
    if (NOT patched EQUAL -1)
        return()
    endif()
    string(FIND "${content}" "${anchor}" found)
    if (found EQUAL -1)
        message(FATAL_ERROR "Cannot patch ${file}: missing '${anchor}'")
    endif()
    string(REPLACE "${anchor}" "${replacement}" content "${content}")
    file(WRITE "${file}" "${content}")
endfunction()

get_target_property(IMGUI_COCOS_DIR imgui-cocos SOURCE_DIR)

patch_source("${IMGUI_COCOS_DIR}/src/hooks.cpp"
    "#include <imgui_internal.h>\n#include <imgui-cocos.hpp>"
    "#include <imgui-cocos.hpp>"
    "#include <imgui_internal.h>\n#include <imgui-cocos.hpp>")

patch_source("${IMGUI_COCOS_DIR}/src/hooks.cpp"
    "isOverImGuiWindow"
    "class $modify(ImGuiCocosCCTouchDispatcher, CCTouchDispatcher) {"
[==[#ifdef GEODE_IS_MOBILE
static bool isOverImGuiWindow(const ImVec2& pos) {
	for (ImGuiWindow* window : ImGui::GetCurrentContext()->Windows) {
		if (window->WasActive && !window->Hidden && !(window->Flags & ImGuiWindowFlags_NoMouseInputs) && window->OuterRectClipped.Contains(pos))
			return true;
	}
	return false;
}
#endif

class $modify(ImGuiCocosCCTouchDispatcher, CCTouchDispatcher) {]==])

patch_source("${IMGUI_COCOS_DIR}/src/hooks.cpp"
    "s_capturedTouch"
    "if (!touch) return CCTouchDispatcher::touches(touches, event, type);"
[==[if (!touch) return CCTouchDispatcher::touches(touches, event, type);

#ifdef GEODE_IS_MOBILE
		if (!ImGuiCocos::get().isVisible())
			return CCTouchDispatcher::touches(touches, event, type);

		static bool s_capturedTouch = false;
		const auto touchPos = ImGuiCocos::cocosToFrame(touch->getLocation());
		io.AddMouseSourceEvent(ImGuiMouseSource_TouchScreen);
		io.AddMousePosEvent(touchPos.x, touchPos.y);

		if (type == CCTOUCHBEGAN) {
			s_capturedTouch = shouldBlockInput() || isOverImGuiWindow(touchPos);
			io.AddMouseButtonEvent(0, true);
		} else if (type == CCTOUCHENDED || type == CCTOUCHCANCELLED) {
			io.AddMouseButtonEvent(0, false);
		}

		if (!s_capturedTouch)
			CCTouchDispatcher::touches(touches, event, type);
		return;
#endif]==])

patch_source("${IMGUI_COCOS_DIR}/src/backend.cpp"
    "GEODE_MOBILE(&& false)"
    "!pos.isZero()) {"
    "!pos.isZero() GEODE_MOBILE(&& false)) {")
