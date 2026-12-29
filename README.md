# Gunplay Governor

Changes all weapon gunplay. Weapon handling is snappier, aim holds steadier, and recoil feels more relevant and predictable.

Part of the **Helldivers Hotfixer Modpack**, a set of HellForge mods for Helldivers 2 ([github.com/Telair-JC/helldivers-hotfixer](https://github.com/Telair-JC/helldivers-hotfixer)). Required together with Arsenal Augmenter. Included in: Complete Experience and Vanilla+ Experience.

**Version 0.9.6 (beta).** Patch notes: [Complete](https://telair-jc.github.io/helldivers-hotfixer/complete.html), [Vanilla+](https://telair-jc.github.io/helldivers-hotfixer/vanilla-plus.html). Per-mod changes: [CHANGELOG.md](CHANGELOG.md).

## What it does

- Weapon ergonomics generally increased and normalized.
- Weapon sway significantly reduced, especially for the most standard-issue weapons.
- Recoil and spread adjustments modified with the goal of recoil feeling more normalized across the board.
- Third-person crosshairs added for weapons that were missing them.
- Includes support for weapons added by other mods, such as the AR-23L Liberator Legacy and Scope of Authority Backports, so that they feel like the rest of the arsenal when you have them installed.
- (See compatibility lists for details; this is an ongoing work in progress.)
- Changes were designed around the Complete Experience.
- As such, some underperforming vanilla weapons may feel slightly worse (due to recoil) as a result, while only using the Vanilla+ modpack.

## Weapons added by other mods

Handling for the R-40 Sightliner, P-44 Mist, AMW-20 Apex, LAS-44 Nova, GL-I4 Incinerator, ARC-11 Pylon Launcher, Sanitiser, AR-23L Liberator Legacy, Laser Bushwhacker, Laser DMR and the HELLDIVERS X DUNE warbond's CE-96 Lasgun is set by this mod's own code (src/gunplay_governor.c with src/mod_content.c) rather than the stats file. Nothing here needs those mods: a weapon that is not installed has its values skipped with one log line.

LAS-22 Shear (Helldrivers Warbond): the explosive shot it fires when it overheats goes where the gun points, the same way as its beam (src/shear_aim.c), for every player's Shear in a lobby. It does nothing without that mod.

## Install

1. Put `gunplay-governor-0.9.6.zip` in `<HellForge>\mods` (keep it as the zip).
2. Switch it on on the Mods page.
3. Play. Changes apply to the next session.

### Load order

No order is needed against the pack's other mods. Where two mods change the same stat, the one higher up the Mods page wins.

### Co-op

Flagged as a shared gameplay mod: every player in a lobby must run the same copy. HellForge compares gameplay mods between the players and refuses a join when the files differ; MOD SYNC can offer a joiner the host's copy.

## Log

`mod-local.gunplay-governor.log` (under the CONSOLE page's log folder). It lists every value applied, refused or skipped.

## Credits

- Written for the Helldivers Hotfixer Modpack by Telair.
- Values for weapons added by other mods are for those mods by their authors; they are changed only while installed.
- cJSON (MIT, Dave Gamble) parses the values files; its licence is in cJSON-LICENSE.txt.

## Repo layout

```
gunplay-governor/ the mod folder: hellforge-mod.json, hellforge-stats.json, mod-content-stats.json, src/ (gunplay_governor.c, mod_content.c, shear_aim.c, mod_pages.h, cJSON)
CHANGELOG.md
LICENSE
```

License: MIT, see `LICENSE`.

## Releasing (maintainers)

Nothing in this mod holds the game's own bytes. Use **Prepare for sharing** (or `prepare-for-sharing.bat`) all the same, so every mod in the pack is zipped the same way, and upload `<HellForge>\exports\gunplay-governor-0.9.6.zip` to the Release.
