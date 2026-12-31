# Changelog

Every value is listed old → new on the [Vanilla+ patch notes](https://telair-jc.github.io/helldivers-hotfixer/vanilla-plus.html), which cover just Gunplay Governor and Arsenal Augmenter. The [Complete patch notes](https://telair-jc.github.io/helldivers-hotfixer/) cover the whole modpack. "Old" is the game's own value.

## 0.9.8 (beta)

- No changes, revision changed to keep parity with modpack

## 0.9.7 (beta)

Changes below are listed from 0.9.6 to 0.9.7.

- Machine gun recoil retuned: the guns now climb much more while firing
  - MG-43 Machine Gun: vertical climb 16 → 90, horizontal climb 12 → 8, vertical drift 40 → 45, horizontal drift 18 → 20
  - MG-206 Heavy Machine Gun: vertical climb 24 → 120, horizontal climb 18 → 12, horizontal drift 24 → 30
  - M-105 Stalwart: vertical climb 8 → 60, vertical drift 20 → 30, horizontal drift 12 → 15
  - M-1000 Maxigun: vertical climb 30 → 80, vertical drift 20 → 40, horizontal drift 16 → 20
  - MGX-42 Bullet Storm: vertical climb 8 → 20, horizontal drift 5 → 10

## 0.9.6 (beta)

- No gameplay changes
- Newer HellForge versions now warn on the Mods page when Arsenal Augmenter is missing or switched off, since the two are required together

## 0.9.5 (beta)

- LAS-22 Shear (Helldrivers Warbond mod): the explosive shot it fires when it overheats now goes where the gun points. The game fires it about 0.84 degrees too low, so it landed below the beam, and further below at longer range. Applied only while that mod is on. Tested solo; co-op testing is still to come.
- Changes to weapons and stratagems from other mods are now checked for 30 seconds after they are made and put back if the other mod overwrites them

## 0.9.1 (beta)

- AR-23L Liberator Legacy: recoil retuned (horizontal climb 7 → 6, vertical climb 26 → 60, horizontal drift 10 → 15, vertical drift 13 → 30)

## 0.9.0 (beta)

Initial release. Gunplay Governor is the weapon-handling mod of the Helldivers Hotfixer Modpack: every weapon ergonomics, sway, recoil and spread change, plus third-person crosshairs. Required together with Arsenal Augmenter.

### Handling
- Recoil, spread, sway and ergonomics retuned across the primary, secondary and support weapons. Sway is lower on most weapons; recoil and spread are tuned weapon by weapon. Per-weapon values are in the patch notes.

### Third-person crosshairs
- Added a third-person crosshair to the R-40 Sightliner, the APW-1 Anti-Materiel Rifle and the AMW-20 Apex

### Weapons added by other mods
- Handling for the R-40 Sightliner, P-44 Mist, AMW-20 Apex, LAS-44 Nova, GL-I4 Incinerator, ARC-11 Pylon Launcher, Sanitiser, AR-23L Liberator Legacy, Laser Bushwhacker, Laser DMR and the HELLDIVERS X DUNE warbond's CE-96 Lasgun is set by this mod's own code rather than the stats file.
