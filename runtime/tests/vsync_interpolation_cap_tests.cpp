#include "vsync_interpolation_cap.h"

#include <cstdio>
#include <string>

namespace {

int g_failures = 0;

void Check(bool ok, const std::string& what) {
    if (!ok) {
        std::printf("  FAIL: %s\n", what.c_str());
        ++g_failures;
    }
}

void VsyncOffKeepsTheTarget() {
    using VsyncInterpolationCap::CappedFps;
    Check(CappedFps(360, false, 120.0) == 360, "VSync off: 360 stays 360");
    Check(CappedFps(360, false, 60.0) == 360, "VSync off: a 60 Hz display changes nothing");
}

void VsyncOnCapsToTheDisplay() {
    using VsyncInterpolationCap::CappedFps;
    Check(CappedFps(360, true, 120.0) == 120, "360 on 120 Hz -> 120");
    Check(CappedFps(360, true, 119.88) == 120, "360 on 119.88 Hz -> 120");
    Check(CappedFps(360, true, 118.8) == 120, "360 on 118.8 Hz -> 120");
    Check(CappedFps(360, true, 117.0) == 0, "360 on 117 Hz -> 0 (too far under 120)");
    Check(CappedFps(360, true, 144.0) == 120, "360 on 144 Hz -> 120");
    Check(CappedFps(360, true, 143.9) == 120, "360 on 143.9 Hz -> 120");
    Check(CappedFps(360, true, 200.0) == 180, "360 on 200 Hz -> 180");
    Check(CappedFps(240, true, 200.0) == 180, "240 on 200 Hz -> 180");
    Check(CappedFps(360, true, 237.0) == 240, "360 on 237 Hz -> 240");
    Check(CappedFps(360, true, 165.0) == 120, "360 on 165 Hz -> 120");
    Check(CappedFps(360, true, 240.0) == 240, "360 on 240 Hz -> 240");
    Check(CappedFps(180, true, 240.0) == 180, "180 on 240 Hz stays 180");
    Check(CappedFps(360, true, 360.0) == 360, "360 on 360 Hz stays 360");
    Check(CappedFps(240, true, 59.94) == 0, "a 60 Hz display turns interpolation off");
}

void NothingToCap() {
    using VsyncInterpolationCap::CappedFps;
    Check(CappedFps(0, true, 120.0) == 0, "interpolation off stays off");
    Check(CappedFps(360, true, 0.0) == 360, "unknown refresh rate keeps the target");
}

} // namespace

int main() {
    VsyncOffKeepsTheTarget();
    VsyncOnCapsToTheDisplay();
    NothingToCap();
    if (g_failures != 0) {
        std::printf("%d check(s) failed\n", g_failures);
        return 1;
    }
    std::printf("vsync_interpolation_cap_tests passed\n");
    return 0;
}
