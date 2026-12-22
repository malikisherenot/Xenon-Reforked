#pragma once

#include <Geode/Geode.hpp>
#include <vector>

using namespace geode::prelude;


void applyPatches();
void disablePatches();

extern bool patchesEnabled;

#ifndef GEODE_IS_ANDROID
$execute
{
    if (!Mod::get()->patch(
            reinterpret_cast<void*>(geode::base::get() + 0x23B4EA),
            std::vector<uint8_t>(24, 0x90))) {
        geode::log::error("Failed to patch GJBaseGameLayer::resetLevelVariables");
    }
    else { geode::log::info("Succesfully patched GJBaseGameLayer::resetLevelVariables"); }

    if (!Mod::get()->patch(
            reinterpret_cast<void*>(geode::base::get() + 0x3BA501),
            std::vector<uint8_t>(12, 0x90))) {
        geode::log::error("Failed to patch PlayLayer::resumeAndRestart");
    }
    else { geode::log::info("Succesfully patched PlayLayer::resumeAndRestart"); }
    
    if (!Mod::get()->patch(
            reinterpret_cast<void*>(geode::base::get() + 0x3BA872),
            std::vector<uint8_t>(12, 0x90))) {
        geode::log::error("Failed to patch PlayLayer::resume");
    }
    else { geode::log::info("Succesfully patched PlayLayer::resume"); }

    if (!Mod::get()->patch(
            reinterpret_cast<void*>(geode::base::get() + 0x3BA232),
            std::vector<uint8_t>(12, 0x90))) {
        geode::log::error("Failed to patch PlayLayer::pauseGame");
    }
    else { geode::log::info("Succesfully patched PlayLayer::pauseGame"); }

    if (!Mod::get()->patch(
            reinterpret_cast<void*>(geode::base::get() + 0x3BA275),
            std::vector<uint8_t>(12, 0x90))) {
        geode::log::error("Failed to patch PlayLayer::pauseGame other one");
    }
    else { geode::log::info("Succesfully patched PlayLayer::pauseGame other one"); } 
    
    disablePatches();

}
#endif

