#pragma once

#include <cstdint>

// With VSync on, every presented frame waits for its own retrace, so interpolating to more frames
// than the display refreshes slows the game itself down: 360 FPS on a 120 Hz display runs the game
// at 120 / 6 = 20 FPS. Cap the target to the highest supported rate the display can show.
namespace VsyncInterpolationCap {

// The interpolation target to hand the renderer. Unchanged with VSync off, interpolation off or an
// unknown refresh rate; otherwise the largest multiple of 60 at or below the refresh rate (with a
// 1 Hz tolerance, so 119.88 Hz still counts as 120), or 0 when the display is no faster than 60 Hz.
inline uint32_t CappedFps(uint32_t targetFps, bool vsync, double refreshHz) {
    if (!vsync || targetFps == 0 || refreshHz <= 0.0) {
        return targetFps;
    }
    const uint32_t frames = static_cast<uint32_t>((refreshHz + 1.0) / 60.0);
    const uint32_t displayFps = frames * 60;
    if (displayFps < 120) {
        return 0;
    }
    return targetFps < displayFps ? targetFps : displayFps;
}

} // namespace VsyncInterpolationCap
