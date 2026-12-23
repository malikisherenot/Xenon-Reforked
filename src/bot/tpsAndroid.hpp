#pragma once

#include <array>
#include <cstdint>

struct TpsPreset
{
    int tps;
    uint8_t imm8;
};

inline constexpr std::array<TpsPreset, 10> tpsPresets {{
    {240, 0x10}, {300, 0x14}, {360, 0x18}, {480, 0x20}, {600, 0x24},
    {720, 0x28}, {960, 0x30}, {1200, 0x34}, {1440, 0x38}, {1680, 0x3C}
}};

inline bool tpsPatchReady = false;

inline TpsPreset const* findTpsPreset(int value)
{
    for (auto const& preset : tpsPresets)
    {
        if (preset.tps == value) { return &preset; }
    }
    return nullptr;
}
