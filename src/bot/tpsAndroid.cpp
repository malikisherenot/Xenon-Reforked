#include <Geode/Geode.hpp>

#ifdef GEODE_IS_ANDROID64
#include "tpsAndroid.hpp"
#include "tpsBypass.hpp"

#include <Geode/modify/GJBaseGameLayer.hpp>
#include <cmath>
#include <cstring>

using namespace geode::prelude;

namespace
{
    constexpr uintptr_t stepRateOffset = 0x9ed6e4;
    constexpr uint32_t fmovD13Base = 0x1E60100D;
    constexpr uint8_t vanillaImm8 = 0x10;

    Patch* stepRatePatch = nullptr;
    uint8_t activeImm8 = vanillaImm8;

    uint32_t encodeStepRate(uint8_t imm8) { return fmovD13Base | (static_cast<uint32_t>(imm8) << 13); }

    ByteVector toBytes(uint32_t instruction)
    {
        ByteVector bytes(sizeof(instruction));
        std::memcpy(bytes.data(), &instruction, sizeof(instruction));
        return bytes;
    }

    bool setStepRate(uint8_t imm8)
    {
        if (imm8 != activeImm8)
        {
            if (!stepRatePatch->updateBytes(toBytes(encodeStepRate(imm8)))) { return false; }
            activeImm8 = imm8;
        }
        // releaseFix toggles every patch owned by the mod, so this one may have been disabled
        return stepRatePatch->isEnabled() || stepRatePatch->enable().isOk();
    }
}

$execute
{
    auto address = reinterpret_cast<void*>(geode::base::get() + stepRateOffset);

    uint32_t original = 0;
    std::memcpy(&original, address, sizeof(original));
    if (original != encodeStepRate(vanillaImm8))
    {
        log::error("TPS bypass disabled: unexpected instruction {:#x}", original);
        return;
    }

    auto result = Mod::get()->patch(address, toBytes(original));
    if (!result)
    {
        log::error("TPS bypass disabled: {}", result.unwrapErr());
        return;
    }

    stepRatePatch = result.unwrap();
    tpsPatchReady = true;
}

class $modify(AndroidTPSLayer, GJBaseGameLayer)
{
    double getModifiedDelta(float dt)
    {
        if (!tpsPatchReady) { return GJBaseGameLayer::getModifiedDelta(dt); }

        auto editor = LevelEditorLayer::get();
        bool playtesting = editor && editor->m_playbackActive;
        auto preset = replayStatus == 2 || playtesting ? nullptr : findTpsPreset(tps);

        if (!setStepRate(preset ? preset->imm8 : vanillaImm8) || !preset)
        {
            return GJBaseGameLayer::getModifiedDelta(dt);
        }

        double available = m_extraDelta;
        if (m_resumeTimer > 0) { --m_resumeTimer; }
        else { available = static_cast<float>(dt + m_extraDelta); }

        double stepDelta = getPhysicsDt() * std::fmin(m_gameState.m_timeWarp, 1.0f);
        if (stepDelta <= 0.0) { return 0.0; }

        double result = stepDelta * std::llroundf(static_cast<float>(available / stepDelta));
        m_extraDelta = available - result;
        return result;
    }
};
#endif
