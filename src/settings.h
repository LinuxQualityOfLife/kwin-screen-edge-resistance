// SPDX-License-Identifier: GPL-2.0-or-later

#pragma once

#include <array>

namespace EdgeResistance
{

struct Setting {
    const char *key;
    const char *label;
    bool enabledByDefault = false;
};

// The first eight positions follow KWin::ElectricBorder.
inline constexpr std::array settings{
    Setting{"Top", "Top"},
    Setting{"TopRight", "Top right"},
    Setting{"Right", "Right"},
    Setting{"BottomRight", "Bottom right"},
    Setting{"Bottom", "Bottom", true},
    Setting{"BottomLeft", "Bottom left"},
    Setting{"Left", "Left"},
    Setting{"TopLeft", "Top left"},
    Setting{"PanelTop", "Top"},
    Setting{"PanelRight", "Right"},
    Setting{"PanelBottom", "Bottom"},
    Setting{"PanelLeft", "Left"},
};

inline constexpr int maxPressureDistance = 1000;
inline constexpr auto pressureDistanceKey = "PressureDistance";
inline constexpr auto configGroup = "Effect-bottomedgeresistance";

}
