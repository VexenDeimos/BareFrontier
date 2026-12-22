// SPDX-License-Identifier: GPL-3.0-only
#pragma once
#include <string_view>

namespace BF
{
    struct Preferences
    {
        bool nudeOnByDefault = false;
        bool hideVcoToggleClothing = true;
    };

    // Only explicit 0 opts out. Missing, malformed, or truncated values
    // preserve the v0.1.8 default instead of exposing the redundant action.
    constexpr bool HideVcoFromIni(std::wstring_view value) noexcept
    {
        return value != L"0";
    }
}
