Gunplay Governor 0.9.7 beta (HellForge shared gameplay mod)
Part of the Helldivers Hotfixer Modpack (https://github.com/Telair-JC/helldivers-hotfixer). Required together with Arsenal Augmenter.
In: Complete Experience and Vanilla+ Experience.

WHAT IT DOES
  Changes all weapon gunplay. Weapon handling is snappier, aim holds steadier, and recoil feels more relevant and predictable.
  - Weapon ergonomics generally increased and normalized.
  - Weapon sway significantly reduced, especially for the most standard-issue weapons.
  - Recoil and spread adjustments modified with the goal of recoil feeling more normalized across the board.
  - Third-person crosshairs added for weapons that were missing them.
  - Includes support for weapons added by other mods, such as the AR-23L Liberator Legacy and Scope of Authority Backports, so that
    they feel like the rest of the arsenal when you have them installed.
  - (See compatibility lists for details; this is an ongoing work in progress.)
  - Changes were designed around the Complete Experience.
  - As such, some underperforming vanilla weapons may feel slightly worse (due to recoil) as a result, while only using the Vanilla+
    modpack.

WEAPONS ADDED BY OTHER MODS
  Handling for the R-40 Sightliner, P-44 Mist, AMW-20 Apex, LAS-44 Nova, GL-I4 Incinerator, ARC-11 Pylon Launcher, Sanitiser, AR-23L
  Liberator Legacy, Laser Bushwhacker, Laser DMR and the HELLDIVERS X DUNE warbond's CE-96 Lasgun is set by this mod's own code
  (src/gunplay_governor.c with src/mod_content.c) rather than the stats file. Nothing here needs those mods: a weapon that is not
  installed has its values skipped with one log line. Each value is read back every 3 seconds for 30 seconds after it is written, and
  after the game reloads its data; one that another mod has rewritten is put back.

LAS-22 SHEAR (HELLDRIVERS WARBOND)
  The explosive shot the Shear fires when it overheats goes where the gun points, the same way as its beam (src/shear_aim.c), for
  every player's Shear in a lobby. It does nothing without the Helldrivers Warbond mod.

INSTALL
  1. Put gunplay-governor-0.9.7.zip in <HellForge>\mods (keep it as the zip).
  2. Switch it on on the Mods page.
  3. Play. Changes apply to the next session.

LOAD ORDER
  No order is needed against the pack's other mods. Where two mods change the same stat, the one higher up the Mods page wins.

CO-OP
  Flagged as a shared gameplay mod: every player in a lobby must run the same copy. HellForge compares gameplay mods between the
  players and refuses a join when the files differ; MOD SYNC can offer a joiner the host's copy.

LOG
  mod-local.gunplay-governor.log (under the CONSOLE page's log folder). It lists every value applied, refused or skipped.
  The lines starting "verify:" list every value another mod rewrote, what it was changed to, and whether it was put back.

CREDITS
  Written for the Helldivers Hotfixer Modpack by Telair.
  Values for weapons added by other mods are for those mods by their authors; they are changed only while installed.
  cJSON (MIT, Dave Gamble) parses the values files; its licence is in cJSON-LICENSE.txt.
