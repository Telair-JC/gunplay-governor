/* The LAS-22 Shear's overheat shot (the Helldrivers Warbond mod): the game fires it 0.838 degrees below the gun, on every shot, aimed or
 * from the hip (measured 2026-12-27; no gravity, no drag, straight flight from the muzzle), so it lands under the beam and further under
 * the further it goes. This raises the shot by that much in the update it leaves in: its velocity in the projectile pool is written, as
 * HellForge's own homing does (native/mod-loader/actions.c, ActSteer), and nothing else. No hook.
 *
 * In a lobby every machine flies its own copy of every player's shots (HellForge docs/multiplayer-in-game.md, "Shots in co-op"), so every
 * machine raises every Shear's shot, whoever fired it, and nothing asks whose it is. HellForge has every player run the same gameplay mods.
 *
 * Only shots of the LAS-22 Shear, only with the Helldrivers Warbond mod in the session. A shot that is not low (less than half the tilt),
 * or that does not read as measured, is left alone. Offsets for game build 25480438. */
#include <math.h>
#include <stddef.h>
#include <stdint.h>
#include <string.h>
#include "hellforge_mod.h"

#define SHEAR_ENTITY 0x7E3145A5BAA4B948ull
#define WARBOND_MOD "giblett.helldrivers-warbond"
#define POOL_RUNNING 0x28u
#define POOL_COUNTER 0x30u
#define POOL_FLAGS 0x203Cu    /* u16 a slot: bit 1 in flight */
#define POOL_FLIGHT 0x3040u   /* 0x70 a slot: +0 position, +0xC velocity, +0x30 metres flown, +0x50 0 for a shot of its own */
#define POOL_SOURCE 0x3B040u  /* 0x24 a slot: +0xC the weapon */
#define POOL_HIT 0x4D040u     /* 0xC8 a slot: +0 the peer that fired, +0xB9 1 for a shot another machine asked for */
#define POOL_SLOTS 2048u
#define SHEAR_TILT 0.838      /* degrees below the gun, as the game fires it */
#define SHEAR_NEAR 0.15       /* within this of the tilt the gun itself is the line: another player's gun can point a little elsewhere here */
#define SHEAR_MOST 3.0
#define SHEAR_LINES 24        /* shots logged one by one */
#define DEG 57.29577951308232

static const HfApi* g_hf;
static HfMod* g_mod;
static uint32_t g_muzzle;
static uintptr_t g_pool;
static uint32_t g_counter, g_lines;
static int g_held, g_warbond = -1;

/* The Helldrivers Warbond mod in this session, loaded: asked at the first mission, when every mod has. */
static int WarbondOn(void)
{
    if (g_warbond >= 0) return g_warbond;
    g_warbond = 0;
    for (uint32_t i = 0; i < 512; i++)
    {
        HfModInfo m;
        memset(&m, 0, sizeof m);
        m.size = sizeof m;
        if (!g_hf->mods(g_mod, i, &m)) break;
        if (m.id && strcmp(m.id, WARBOND_MOD) == 0 && m.loaded) { g_warbond = 1; break; }
    }
    g_hf->log(g_mod, g_warbond ? "LAS-22 Shear: the Helldrivers Warbond mod is on: its overheat shot is raised to the gun's line, every player's"
        : "LAS-22 Shear: the Helldrivers Warbond mod is not on: nothing to do");
    return g_warbond;
}

static double Length(const float* v) { return sqrt((double)v[0] * v[0] + (double)v[1] * v[1] + (double)v[2] * v[2]); }

/* The gun's muzzle: where it is, where it points and its up (its joint attach_muzzle, +Y ahead, +Z up). */
static int Muzzle(uint32_t unit, float* at, float* ahead, float* up)
{
    HfFn_UnitAlive alive = hf_fn_UnitAlive(g_mod);
    HfFn_UnitHasNode has = hf_fn_UnitHasNode(g_mod);
    HfFn_UnitNode node = hf_fn_UnitNode(g_mod);
    HfFn_UnitWorldPose pose = hf_fn_UnitWorldPose(g_mod);
    float p[16];
    if (!unit || !alive || !has || !node || !pose || !alive(unit) || !has(unit, g_muzzle)) return 0;
    const float* now = pose(unit, (int32_t)node(unit, g_muzzle));
    if (!now || g_hf->read((uintptr_t)now, p, sizeof p)) return 0;
    double l = Length(p + 4), u = Length(p + 8);
    if (!(l > 0.5 && l < 2.0) || !(u > 0.5 && u < 2.0)) return 0;
    for (int i = 0; i < 3; i++) { ahead[i] = (float)(p[4 + i] / l); up[i] = (float)(p[8 + i] / u); at[i] = p[12 + i]; }
    return 1;
}

/* A shot of a Shear, anybody's; its unit. */
static int OfShear(uint32_t slot, uint32_t* unit)
{
    HfFn_EntityDescriptor descriptor = hf_fn_EntityDescriptor(g_mod);
    uint32_t weapon = 0, named = 0;
    uint64_t resource = 0;
    if (!descriptor || g_hf->read(g_pool + POOL_SOURCE + slot * 0x24u + 0xC, &weapon, 4) || weapon == 0) return 0;
    const uint8_t* d = descriptor(weapon);
    return d && !g_hf->read((uintptr_t)d, &resource, 8) && resource == SHEAR_ENTITY && !g_hf->read((uintptr_t)d + 8, &named, 4) && named == weapon &&
        !g_hf->read((uintptr_t)d + 0xC, unit, 4);
}

/* What HellForge's modify_shots and homing ask of a shot before they take it as this player's own, for the log. */
static void Marks(uint32_t slot)
{
    HfLocalUser* user = hf_global_LocalUser(g_mod);
    uint64_t peer = 0, fired = 0;
    uint32_t special = 0;
    uint16_t flags = 0;
    uint8_t asked = 0;
    int bad = !user || g_hf->read((uintptr_t)user + offsetof(HfLocalUser, peer), &peer, 8) | g_hf->read(g_pool + POOL_HIT + slot * 0xC8u, &fired, 8) |
        g_hf->read(g_pool + POOL_HIT + slot * 0xC8u + 0xB9, &asked, 1) | g_hf->read(g_pool + POOL_FLAGS + slot * 2u, &flags, 2) |
        g_hf->read(g_pool + POOL_FLIGHT + slot * 0x70u + 0x50, &special, 4);
    HfPlayerManager* players = hf_global_PlayerManager(g_mod);
    uint32_t count = 0;
    if (players) g_hf->read((uintptr_t)players + offsetof(HfPlayerManager, count), &count, 4);
    g_hf->log(g_mod, "LAS-22 Shear: the shot's marks: %u player(s), fired by %s, flags %04x, asked %u, special %u%s", count, fired == 0 ? "nobody" : fired == peer ? "this player" : "another peer",
        flags, asked, special, bad ? " (not all readable)" : "");
}

/* v turned by `degrees` towards the gun's up, in the upright plane of the shot itself. */
static void Raise(const float* v, const float* up, double degrees, float* out)
{
    double speed = Length(v), d[3], u[3], along = 0, l;
    for (int i = 0; i < 3; i++) { d[i] = v[i] / speed; along += d[i] * up[i]; }
    for (int i = 0; i < 3; i++) u[i] = up[i] - along * d[i];
    l = sqrt(u[0] * u[0] + u[1] * u[1] + u[2] * u[2]);
    for (int i = 0; i < 3; i++) out[i] = (float)(speed * (cos(degrees / DEG) * d[i] + sin(degrees / DEG) * u[i] / l));
}

static void Shot(uint32_t slot)
{
    uintptr_t flight = g_pool + POOL_FLIGHT + slot * 0x70u;
    uint32_t unit = 0;
    float f[13], at[3], ahead[3], up[3], v[3], off[3];
    if (!OfShear(slot, &unit)) return;
    if (g_lines < SHEAR_LINES) Marks(slot);
    const char* why = NULL;
    double speed = 0, down = 0, right = 0;
    int asMeasured = 0;
    memset(f, 0, sizeof f);
    if (g_hf->read(flight, f, sizeof f)) why = "its flight could not be read";
    for (int i = 0; i < 13; i++) if (!isfinite(f[i])) why = "its flight is not a number";
    if (!why) speed = Length(f + 3);
    if (why) (void)0;
    else if (!Muzzle(unit, at, ahead, up)) why = "the gun's muzzle could not be read";
    else if (!(speed > 100 && speed < 10000)) why = "its speed is not one of a shot";
    else
    {
        double side[3] = {(double)ahead[1] * up[2] - (double)ahead[2] * up[1], (double)ahead[2] * up[0] - (double)ahead[0] * up[2],
            (double)ahead[0] * up[1] - (double)ahead[1] * up[0]}, x = 0, y = 0, z = 0;
        for (int i = 0; i < 3; i++)
        {
            x += f[3 + i] * side[i]; y += (double)f[3 + i] * ahead[i]; z += (double)f[3 + i] * up[i];
            off[i] = (float)(f[i] - f[3 + i] / speed * f[12] - at[i]); /* where it started */
        }
        down = -atan2(z, y) * DEG;
        right = atan2(x, y) * DEG;
        asMeasured = fabs(down - SHEAR_TILT) <= SHEAR_NEAR && fabs(right) <= SHEAR_NEAR;
        if (Length(off) > 1.0) why = "it did not start at the muzzle";
        else if (fabs(down) > SHEAR_MOST || fabs(right) > SHEAR_MOST) why = "it is further off the gun than measured";
        else if (down < SHEAR_TILT / 2) why = "it is not low";
    }
    if (why)
    {
        if (g_lines++ < SHEAR_LINES) g_hf->log(g_mod, "LAS-22 Shear: an overheat shot left alone: %s (%.3f down, %.3f right of the gun, %.1f m/s, flown %.2f m)", why, down, right, speed, f[12]);
        return;
    }
    if (asMeasured) for (int i = 0; i < 3; i++) v[i] = (float)(ahead[i] * speed);
    else Raise(f + 3, up, SHEAR_TILT, v);
    memcpy((void*)(flight + 0xC), v, sizeof v);
    if (g_lines++ < SHEAR_LINES) g_hf->log(g_mod, "LAS-22 Shear: an overheat shot raised, %s (it was %.3f down, %.3f right of the gun, flown %.2f m)", asMeasured ? "along the gun" : "by the usual tilt", down, right, f[12]);
}

void ShearAimInit(const HfApi* hf, HfMod* mod)
{
    g_hf = hf;
    g_mod = mod;
    if (hf->size < offsetof(HfApi, function) + sizeof(void*) || !hf->mods || !hf->resource_hash) { g_warbond = 0; return; }
    g_muzzle = (uint32_t)(hf->resource_hash("attach_muzzle") >> 32);
}

/* Every game update, on the game thread, before the shots of this update move. */
void ShearAimTick(void)
{
    uint8_t running = 0;
    uint32_t counter = 0;
    if (g_warbond == 0) return;
    uintptr_t pool = (uintptr_t)hf_global_ProjectileSystem(g_mod);
    if (!pool || g_hf->read(pool + POOL_RUNNING, &running, 1) || running != 1 || g_hf->read(pool + POOL_COUNTER, &counter, 4)) { g_held = 0; return; }
    if (!WarbondOn()) return;
    if (!g_held || pool != g_pool) { g_pool = pool; g_counter = counter; g_held = 1; return; }
    uint32_t n = counter - g_counter, from = g_counter;
    g_counter = counter;
    if (n > POOL_SLOTS) return;
    if (n > 256) { from += n - 256; n = 256; }
    for (uint32_t i = 0; i < n; i++) Shot((from + i) & (POOL_SLOTS - 1));
}
