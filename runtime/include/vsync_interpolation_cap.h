#pragma once

#include <cstdint>

// With VSync on, every presented frame waits for its own retrace, so interpolating to more frames
// than the display refreshes slows the game itself down: 360 FPS on a 120 Hz display runs the game
// at 120 / 6 = 20 FPS. Cap the target to the highest supported rate the display can show.
namespace VsyncInterpolationCap {

// Displays that run slightly under a step (118.8 or 119.88 Hz for 120) still count as that step.
// The game then runs at most this much slower, instead of losing a whole step of interpolation.
constexpr double kRefreshTolerance = 0.02;

// The interpolation target to hand the renderer. Unchanged with VSync off, interpolation off or an
// unknown refresh rate; otherwise the largest multiple of 60 the display can show (see
// kRefreshTolerance), or 0 when the display is no faster than 60 Hz.
inline uint32_t CappedFps(uint32_t targetFps, bool vsync, double refreshHz) {
    if (!vsync || targetFps == 0 || refreshHz <= 0.0) {
        return targetFps;
    }
    const uint32_t frames = static_cast<uint32_t>(refreshHz * (1.0 + kRefreshTolerance) / 60.0);
    const uint32_t displayFps = frames * 60;
    if (displayFps < 120) {
        return 0;
    }
    return targetFps < displayFps ? targetFps : displayFps;
}

} // namespace VsyncInterpolationCap
