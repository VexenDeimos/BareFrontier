// SPDX-License-Identifier: GPL-3.0-only
// Bare Frontier: narrowly scoped VCO footer interoperability.
#pragma once

#include <cmath>
#include <cstdint>
#include <cstring>
#include <initializer_list>
#include <optional>

namespace BF::FooterCompatibility
{
    enum class Result { DisabledByConfig, NotPresent, Unsupported, AlreadyHidden, Suppressed, Failed };
    inline constexpr unsigned kMaxManagedButtons = 32;
    inline constexpr const char* kVcoButtonName = "vcoClothingButton";

    template<class V> bool ObjectMember(const V& p, const char* name, V& out)
    {
        return p.IsObject() && p.GetMember(name, &out) && out.IsObject();
    }

    template<class V> bool BoolMember(const V& p, const char* name, bool& out)
    {
        V value;
        if (!p.GetMember(name, &value) || !value.IsBoolean()) return false;
        out = value.GetBoolean();
        return true;
    }

    template<class V> std::optional<unsigned> ManagedCount(const V& mgr)
    {
        V value;
        if (!mgr.GetMember("NumButtons", &value)) return std::nullopt;
        double count = -1;
        if (value.IsUInt()) count = value.GetUInt();
        else if (value.IsInt()) count = value.GetInt();
        else if (value.IsNumber()) count = value.GetNumber();
        if (!std::isfinite(count) || count < 0 || count > kMaxManagedButtons ||
            std::floor(count) != count) return std::nullopt;
        return static_cast<unsigned>(count);
    }

    template<class V> bool IsPresetUI(const V& main)
    {
        V page;
        return ObjectMember(main, "PresetPage_mc", page) && page.IsDisplayObject();
    }

    // The three fields used by CharGenMenu's preset page to decide whether to
    // display the SFSE/SFEE warning. Do not invoke or alter those callbacks.
    // Diagnostic2 observed native functions as type 8; AS3 closures are 11.
    template<class V> bool WaitForPresetCallbacks(const V& main, bool sfeeLoaded)
    {
        if (!sfeeLoaded || !IsPresetUI(main)) return false;
        for (const auto* key : {"GetDocumentsDirectory", "GetExecutableDirectory", "GetDirectoryListing"}) {
            V value;
            if (!main.GetMember(key, &value)) return true;
            const auto type = static_cast<int>(value.GetType());
            if (type != 8 && type != 11) return true;
        }
        return false;
    }

    // Caller confines this to the live Character Creator BODY tab, after
    // Bare Frontier's row is installed. Probe only if VCOCore.dll is loaded.
    // Name is the exact live identity from Diagnostic2, not a translated
    // label, index, or inferred key binding. Never remove from the manager:
    // VCO can retain a reference and toggle the button on tab changes.
    template<class V> Result Suppress(const V& main, bool vcoLoaded, bool hideRequested = true)
    {
        if (!hideRequested) return Result::DisabledByConfig;
        if (!vcoLoaded) return Result::NotPresent;
        V bar, manager;
        if (!ObjectMember(main, "ButtonBar_mc", bar) || !bar.IsDisplayObject() ||
            !ObjectMember(bar, "MyButtonManager", manager)) return Result::NotPresent;
        const auto count = ManagedCount(manager);
        if (!count) return Result::Unsupported;

        V target;
        unsigned matches = 0;
        for (unsigned i = 0; i < *count; ++i) {
            V button, name;
            const V args[] = { V(static_cast<std::uint32_t>(i)) };
            if (!manager.Invoke("GetButtonByIndex", &button, args, 1) ||
                !button.IsDisplayObject() || !button.GetMember("name", &name) ||
                !name.IsString() || !name.GetString()) return Result::Unsupported;
            if (std::strcmp(name.GetString(), kVcoButtonName) == 0) {
                target = button;
                if (++matches > 1) return Result::Unsupported;
            }
        }
        if (!matches) return Result::NotPresent;

        bool enabled, visible, displayVisible;
        if (!BoolMember(target, "Enabled", enabled) ||
            !BoolMember(target, "Visible", visible) ||
            !BoolMember(target, "visible", displayVisible)) return Result::Unsupported;
        if (!enabled && !visible && !displayVisible) return Result::AlreadyHidden;

        // MinimalButton.Enabled gates both mouse and mapped event callbacks.
        // MinimalButton.Visible sets the internal flag used by ButtonBar
        // layout and hides the display object. Do not set the global
        // control map or disable/replace any other button.
        if (enabled && (!target.SetMember("Enabled", V(false)) ||
                        !BoolMember(target, "Enabled", enabled) || enabled)) return Result::Failed;
        if ((visible || displayVisible) && !target.SetMember("Visible", V(false))) return Result::Failed;

        // RefreshButtons requests the native dirty/redraw cycle, whose
        // width/layout calculation skips buttons with Visible=false.
        const bool refreshed = bar.Invoke("RefreshButtons", nullptr, nullptr, 0);
        if (!refreshed || !BoolMember(target, "Enabled", enabled) ||
            !BoolMember(target, "Visible", visible) ||
            !BoolMember(target, "visible", displayVisible) ||
            enabled || visible || displayVisible) return Result::Failed;
        return Result::Suppressed;
    }
}
