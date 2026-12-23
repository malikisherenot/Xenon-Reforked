#pragma once

#include <Geode/Geode.hpp>
#include <vector>

using namespace geode::prelude;

void applyPatches();
void disablePatches();

extern bool patchesEnabled;

#ifdef GEODE_IS_WINDOWS
$execute
{
    if (!Mod::get()->patch(
            reinterpret_cast<void*>(geode::base::get() + 0x34549C),
            std::vector<uint8_t>(24, 0x90))) {
        geode::log::error("Failed to patch GJBaseGameLayer::resetLevelVariables");
    }
    else { geode::log::info("Succesfully patched GJBaseGameLayer::resetLevelVariables"); }

    if (!Mod::get()->patch(
            reinterpret_cast<void*>(geode::base::get() + 0x51A8A1),
            std::vector<uint8_t>(12, 0x90))) {
        geode::log::error("Failed to patch PlayLayer::resumeAndRestart");
    }
    else { geode::log::info("Succesfully patched PlayLayer::resumeAndRestart"); }
    
    if (!Mod::get()->patch(
            reinterpret_cast<void*>(geode::base::get() + 0x51AC7E),
            std::vector<uint8_t>(12, 0x90))) {
        geode::log::error("Failed to patch PlayLayer::resume");
    }
    else { geode::log::info("Succesfully patched PlayLayer::resume"); }

    if (!Mod::get()->patch(
            reinterpret_cast<void*>(geode::base::get() + 0x51A511),
            std::vector<uint8_t>(12, 0x90))) {
        geode::log::error("Failed to patch PlayLayer::pauseGame");
    }
    else { geode::log::info("Succesfully patched PlayLayer::pauseGame"); }

    if (!Mod::get()->patch(
            reinterpret_cast<void*>(geode::base::get() + 0x51A567),
            std::vector<uint8_t>(12, 0x90))) {
        geode::log::error("Failed to patch PlayLayer::pauseGame other one");
    }
    else { geode::log::info("Succesfully patched PlayLayer::pauseGame other one"); } 
    
    disablePatches();
}
#endif
