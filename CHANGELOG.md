# Changelog

## v0.1.9

- Added `HideVcoToggleClothing` to BareFrontier.ini. The default `1` keeps VCO's Toggle Clothing button hidden. Set it to `0` to show the button.
- Reads the new preference alongside NudeOnByDefault when Character Creator opens. Missing or invalid values preserve the default.
- Added a versioned optional clothing classifier API for the MOS compatibility plugin, removing dependency on specific compiled code offsets or hashes.
- Preserved the original four-piece BODY-slot policy without an extension, preview actor safety checks, manual and automatic NUDE behavior, and native Toggle Hab Suit functionality.

If using MOS, update its optional compatibility plugin to v1.0.2 or a compatible newer version.

## v0.1.8

- Added native compatibility with VCO's redundant Toggle Clothing footer action. Hides and disables that action when detected in the BODY tab, with automatic footer reflow.
- Preserved the original Toggle Hab Suit action and the rest of the Character Creator controls.
- Added a bounded initialization safeguard for CharGenMenu preset callbacks when SFEE is loaded.
- Preserved existing vanilla and CharGenMenu compatibility, keyboard and controller navigation, preview-only clothing restoration, and the optional automatic NUDE setting.
- No replacement SWF files or new dependencies are required.

Bare Frontier v0.1.8 pairs with MOS Compatibility v1.0.1.

## v0.1.7

- Added `BareFrontier.ini` with optional `NudeOnByDefault` setting (`0` is the backwards-compatible default).
- When enabled, NUDE automatically activates as soon as the Character Creator preview outfit is ready, even if BODY is not the active tab.
- Removed the fixed startup delay in favor of faster readiness checks to minimize visible clothing flashes.
- Preserved manual ON/OFF, tab persistence, controller support, and the separate-preview-actor safeguards.
- Community suggestion: [gluonman](https://next.nexusmods.com/profile/gluonman) on Nexus Mods proposed the optional automatic NUDE-on-open feature.

## v0.1.6

- Native BODY-tab NUDE toggle with controller, keyboard and mouse support.
- NUDE state persists across Character Creator tabs; preview outfit is restored on manual OFF.
- Preview-only changes that do not modify the actual player's equipment.
