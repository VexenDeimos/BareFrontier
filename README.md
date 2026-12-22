# Bare Frontier

A native SFSE plugin for Starfield that adds a **NUDE: ON/OFF** option directly to the **BODY** tab of Character Creator, including Enhance. Built by **VexenDeimos**.

**Version:** v0.1.9

## Features

- Native-style BODY tab toggle; mouse, keyboard and controller navigation (DualSense tested).
- Removes equipped body clothing from the **temporary Character Creator preview actor only**. Your actual character equipment and saved inventory are not modified.
- NUDE remains enabled while you move between Character Creator tabs, including body-editing tabs.
- NUDE OFF restores the preview outfit. The temporary preview state is discarded when the editor closes; the actual player retains their equipment.
- Optional **NudeOnByDefault** INI setting to automatically remove preview clothing as soon as the preview is ready, without first visiting BODY.
- Fast preview-readiness checking minimizes any clothing flash when the editor opens.
- Works with vanilla Character Creator and CharGenMenu. Does not require an ESP/ESM/ESL, Papyrus scripts or a replacement SWF.
- Hides VCO's redundant **Toggle Clothing** footer action by default, with native footer reflow. Set `HideVcoToggleClothing=0` to leave the original VCO action available. The native **Toggle Hab Suit** action is unchanged.
- Briefly waits for CharGenMenu's preset callbacks when SFEE is loaded but has not yet initialized them, without replacing or hiding its functionality.

## Requirements

- A compatible version of **Starfield** and **Starfield Script Extender (SFSE)**.
- **Address Library for SFSE Plugins**, for native-plugin address resolution.
- Optional: **CharGenMenu** (the mod also works with vanilla Character Creator).
- Optional: [Bare Frontier - Modular Outfit System Compatibility v1.0.2](https://github.com/VexenDeimos/BareFrontier-MOS-Compatibility) if you use Modular Outfit System v2.2 (VCO or Vanilla). The updated compatibility plugin uses Bare Frontier's clothing classifier API V1.
- Optional: a compatible nude body replacer. **Bare Frontier includes no nude meshes or textures.**

## Installation

Install **BareFrontier_v0.1.9.zip** using Vortex or Mod Organizer 2, or manually copy `SFSE/Plugins/BareFrontier.dll` and `SFSE/Plugins/BareFrontier.ini` into `Starfield/Data/SFSE/Plugins/`.

If you use the optional MOS compatibility patch, update it to v1.0.2 alongside Bare Frontier v0.1.9. The previous MOS patch targets the exact v0.1.8 DLL and will not activate with this version. Preserve any customized INI settings. You can keep your existing INI if you prefer the default hidden button. No additional UI files or ESM modifications are needed.

The separate [Character Creator Controller Compatibility](https://github.com/VexenDeimos/CharacterCreator-Controller-Compatibility) plugin remains optional.

## Optional configuration

Edit `Starfield/Data/SFSE/Plugins/BareFrontier.ini`:

```ini
[General]
NudeOnByDefault=0
HideVcoToggleClothing=1
```

**NudeOnByDefault**

- `0` (the shipped default): begin with clothing and `NUDE: OFF`, as in v0.1.6.
- `1`: automatically remove the preview outfit when Character Creator is ready, without navigating to BODY. Manual NUDE ON/OFF still works.

**HideVcoToggleClothing**

- `1` (default): hide and disable VCO's redundant Toggle Clothing footer action.
- `0`: leave VCO's original Toggle Clothing button and behavior untouched. Bare Frontier's own NUDE toggle and the native Toggle Hab Suit action are unaffected.

If the new flag is absent or invalid, its default is to hide the button. Without VCO installed it has no effect. The two INI settings are read when Character Creator opens. Close and reopen Character Creator after editing the file.

If you keep both toggles visible, restore the outfit with the same toggle you used to remove it before switching to the other one.

If a preview is already undressed (for example, in some New Game Plus flows), the mod has no removable outfit to act on; it will not force a change.

## Safety and compatibility

Bare Frontier checks that it is working with the **separate preview actor** before changing clothing. Starfield may discard that preview before the final restoration attempt when you close Character Creator. This can produce a warning in the log without changing your character's actual equipment.

Bare Frontier v0.1.9 passed in-game tests with both VCO button settings, DualSense over USB and Bluetooth, and Character Creator Controller Compatibility. The vanilla footer remained unchanged with VCO disabled. With MOS Compatibility v1.0.2, the NUDE toggle removed and restored Barrett's modular outfit in both the Vanilla and VCO versions of MOS. Automatic NUDE worked with modular clothing, and closing Character Creator left the player's equipped items unchanged.

## Credits

- **Feature idea:** [gluonman](https://next.nexusmods.com/profile/gluonman) on Nexus Mods suggested the optional automatic NUDE-on-open setting added in v0.1.7.
- [CommonLibSF](https://github.com/libxse/commonlibsf) contributors
- [Starfield Script Extender (SFSE)](https://sfse.silverlock.org/) developers
- [Address Library for SFSE Plugins](https://www.nexusmods.com/starfield/mods/3256) by meh321
- Bethesda Game Studios, creators of Starfield

## Source and license

Source: https://github.com/VexenDeimos/BareFrontier

Licensed under **GPL-3.0**. See `LICENSE` for full terms.
