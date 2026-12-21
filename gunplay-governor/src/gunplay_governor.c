/* Gunplay Governor (local.gunplay-governor): a HellForge code mod for game build 25480438.
 *
 * The handling of the base game's weapons (ergonomics, sway, recoil, spread, third-person crosshairs) is in
 * hellforge-stats.json, which HellForge applies by itself. This file adds the same kind of values for weapons that other mods add
 * (Giblett's weapons, Scope of Authority's R-40 Sightliner and P-44 Mist, the AR-23L Liberator Legacy): they are in
 * mod-content-stats.json and are applied in game by mod_content.c, which Meta Mender builds from too. The copy of mod_content.c here has
 * its AR-23L description text sweep and its status copy switched off (those belong to Meta Mender); it applies the stat rows. One of them is
 * the R-40 Sightliner's third-person reticle: Scope of Authority 2.27.26-unofficial reads it from this mod's mod-content-stats.json and
 * keeps it when this mod is running (the stock Scope of Authority sets its own after login, and this mod no longer sets it again).
 *
 * Nothing here needs the other mods: a weapon that is not installed has its values skipped with one log line. The values are
 * written for game build 25480438, so the mod does nothing on any other build. Its log is mod-local.gunplay-governor.log. */
#include <stddef.h>
#include <string.h>
#include "hellforge_mod.h"

#define GAME_BUILD "25480438"

void ModContentInit(const HfApi* hf, HfMod* mod); /* mod_content.c */
void ModContentTick(float dt);

static void Tick(HfMod* mod, float dt, void* user)
{
    ModContentTick(dt);
}

HF_MOD_EXPORT int hellforge_mod_init(const HfApi* hf, HfMod* mod)
{
    if (hf->version < 13 || hf->size < offsetof(HfApi, build_id) + sizeof hf->build_id)
    { hf->log(mod, "needs HellForge's mod SDK 13 or later"); return 1; }
    if (strncmp(hf->build_id(), GAME_BUILD, strlen(GAME_BUILD)) != 0)
    { hf->log(mod, "made for game build %s, not %s: its values would land on the wrong fields, so it does nothing", GAME_BUILD, hf->build_id()); return 1; }
    if (!hf->on_game_thread(mod, Tick, NULL)) { hf->log(mod, "no game-thread callback: the mod weapons' values are not applied"); return 1; }
    ModContentInit(hf, mod);
    hf->log(mod, "Gunplay Governor %s: ready", "0.9.0");
    return 0;
}
