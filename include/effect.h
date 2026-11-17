#ifndef EFFECT_H
#define EFFECT_H

// The particle effects and the player's water / hurt effect state. Evidence: docs/engine.md.

// A particle's position; the byte after z is its colour fade.
typedef struct EffectPos {
    s16 vx;                 // 0x00
    s16 vy;                 // 0x02
    s16 vz;                 // 0x04
    s8 fade;                // 0x06 subtracted from each colour channel every frame (ops 39/40)
} EffectPos;

// A texture coordinate pair, read as a halfword or as u/v bytes.
typedef union EffectUV {
    u16 w;
    u8 b[2];
} EffectUV;

// The FT4 colour word: r, g, b and the primitive code byte.
typedef union EffectColor {
    u32 w;
    u8 b[4];
} EffectColor;

// One particle: D_800B99C0_effects[100], 0x34 bytes each. Effect_Alloc_800695A8 hands out a
// free slot (round robin from D_800BAE10_effectNext), Effect_SpawnOne_8006968C starts script `type`
// in it, Effects_Update_80069C4C steps the script and Effects_Draw_80069980 draws each one as an FT4
// sprite of w x h. The script is a halfword bytecode (the switch in Effects_Update).
typedef struct EffectParticle {
    u8 type;                // 0x00 script id, 0 = free slot (Effect_Alloc_800695A8); "Type[%d] Illegal command" prints it
    u8 mode;                // 0x01 EFFECT_PARTICLE_*: ops 10/11 write STILL, ops 12-14 and the spawn MOVING
    u8 noEvict;                    // 0x02 script ops 25/26/27 set 0/1/2 (Effects_Update_80069C4C); when no slot is free,
                            //      Effect_Alloc_800695A8 takes the next one with noEvict == 0, so nonzero keeps a live effect
                            //      from being reused (slot 0 is returned if every slot is nonzero). Nothing tells 1 from 2
    s8 sp;                  // 0x03 loop stack depth, -1 = empty ("LoopDepth error" at 2)
    s16 *pc;                // 0x04 script cursor
    s16 *ret[2];            // 0x08 loop start per depth (ops 1/2, op 3 jumps back)
    u8 cnt[2];              // 0x10 loop count per depth
    u8 w;                   // 0x12 sprite width, 0 = not drawn (ops 33-36); op 52 passes it as the strip width
    u8 h;                   // 0x13 sprite height
    EffectPos pos;          // 0x14 world position (ops 8/9), fade at 0x1A
    s16 vx;                 // 0x1C velocity (ops 15-24)
    s16 vy;                 // 0x1E
    s16 vz;                 // 0x20
    s16 wait;               // 0x22 frames left before the script runs again
    EffectUV uv0;           // 0x24 (Effects_Draw reads uv0 + clut as one word, the FT4 u0v0/clut word)
    u16 clut;               // 0x26 CLUT id, row 0x1F0+n at x 704 (ops 48/49)
    EffectUV uv1;           // 0x28 (Effects_Draw reads uv1 + tpage as one word, the FT4 u1v1/tpage word)
    u16 tpage;              // 0x2A tpage word; ops 42-45 pick semi-transparency mode 0-3 (0x1C/0x3C/0x5C/0x7C), 0x7C at spawn
    EffectUV uv2;           // 0x2C
    EffectUV uv3;           // 0x2E
    EffectColor color;      // 0x30 FT4 colour + code (0x2C000000 at spawn; bit 1 of the code = semi-transparent, bit 0 = raw texture)
} EffectParticle;

// EffectParticle.mode. Its one reader, Effects_Update_80069C4C, adds the velocity to the position only in MOVING (from
// the code). Seen in RAM in Fossil Field room 0x01 with three particles spawned by a direct call of
// Effect_SpawnXYZ_80069944 by hand (script ids 0xF, 0x13 and 0x1A; each call took the place of one buffer swap),
// cookies held at 5 by hand, no input. The game updates every second VSync.
#define EFFECT_PARTICLE_MOVING 0 // ids 0xF and 0x13 after their still rows: the position changed by the velocity on
                                 // each game update (seen in RAM; id 0x13's first moving row also moved 7 in x and 3
                                 // in z, which its velocity does not give); Effect_SpawnOne_8006968C starts every
                                 // particle in it
#define EFFECT_PARTICLE_STILL 1  // ids 0xF and 0x13 for 8 and 6 VSyncs from the row after their first, id 0x1A on all
                                 // 30 rows from its second to its free: the position unchanged with a nonzero velocity
                                 // (seen in RAM; each velocity was the slot's earlier particle's, which the spawn does
                                 // not clear)

// D_800BAE38_playerEffect: the player's splash and hurt effect state (8 bytes; D_800BAE40_captureEffect follows).
// Player_ResetEffects_8006B83C clears it. Aliases kept as they are: D_800BAE3B_playerInWater = inWater,
// D_800BAE3C_waterEffectSurfaceY = surfaceY, D_800BAE3E_hurtEffectTimer = hurtTimer.
typedef struct WaterEffect {
    u8 splashTimer;         // 0x00 frames of splash particles 0x12/0x15 above Spike: moveY / 2 (max 0x14) on Player_SplashIn_8006B8A8
    u8 dripTimer;           // 0x01 frames of droplets 0x11: 0x34 after Player_SplashOut_8006B9B0, cleared on a splash in
    u8 hurtKind;            // 0x02 Player_StartHurtEffect_8006C348(kind): 1 particles 0x24+3 and colourTarget 0xFF0000, 2 particles 2 + 0x1C/7 + Effect_SpawnPuffSmall_8006D5E8, 3 zigzags
    u8 inWater;             // 0x03 Spike is in a water area (area >> 12 == 1) (alias D_800BAE3B_playerInWater)
    s16 surfaceY;           // 0x04 water surface y at the entry point (also D_800B4E50_waterSurfaceY; alias D_800BAE3C_waterEffectSurfaceY)
    u16 hurtTimer;          // 0x06 50 at the start of a hurt effect, counts down (alias D_800BAE3E_hurtEffectTimer)
} WaterEffect;

extern void Effect_Explosion_8006B450(s16, s16, s16);

// A ring effect (0x54 bytes): an entry of D_800BAFC0_rings[16] (Effect_AllocRing_8006FEDC), or a template that
// Effect_SpawnRingsStep_80070190 copies into one (D_800B1D08_ringTemplate1, D_800B1974_lightColumnRings[], the
// stage overlays' own tables). Effect_UpdateRings_8006FF48 runs it and Effect_DrawRing_8006FA70 draws it.
typedef struct RingEffect {
    SVECTOR pos;            // 0x00 ring centre (Effect_DrawRing_8006FA70's translation); Effect_SpawnRingsStep_80070190 copies the spawn position in
    s16 r1Z;                // 0x08 local z of every r1-radius vertex (the r2 vertices get z 0)
    s16 cx;                 // 0x0A
    s16 cy;                 // 0x0C
    u8 n;                   // 0x0E segment count (0x10 from Effect_AllocRing_8006FEDC)
    s16 r1;                 // 0x10 radius of the cx/cy-offset vertices
    s16 r2;                 // 0x12 second radius
    s16 angle;              // 0x14 rotation passed to RotMatrixZ (* 7 / 8 per frame)
    u16 clut;               // 0x16 the quads' clut (Effect_DrawRing_8006FA70)
    u8 u0;                  // 0x18 texture u of the first quad
    u8 v0;                  // 0x19 texture v
    u8 du;                  // 0x1A u step per quad
    u8 dv;                  // 0x1B v extent
    s32 color;              // 0x1C FT4 colour word; colorStep is subtracted from it every frame
    MATRIX m;               // 0x20 the ring's rotation: Effect_SpawnRingsStep_80070190 copies it in, Effect_DrawRing_8006FA70 applies it
    s32 colorStep;          // 0x40 subtracted from color every frame
    s16 r1ZStep;            // 0x44 added to r1Z every frame, * 7 / 8 per frame
    s16 r1Step;             // 0x46 added to r1 every frame, * 15 / 16 per frame
    s16 r2Step;             // 0x48 added to r2 every frame, * 15 / 16 per frame
    u8 life;                // 0x4A frames left, 0 = free slot
    u8 addShape;            // 0x4B nonzero: register a type-0x10 collision shape each frame; set 0 once the shape's contact >> 28 is 6 (attack node type)
    u16 unk4C;              // 0x4C or-ed with 1 into the shape's attack word
    u8 delay;               // 0x4E frames before the ring starts (counts down, ring not updated meanwhile)
    u8 unk4F;               // 0x4F no access in retail or the prototype
    struct CollisionShape *shape; // 0x50 the type-0x10 collision shape (Collision_AllocShape_80072280)
} RingEffect;

// The chunk parameters Effect_SpawnChunks_80070310 is given (D_80141158_type09HitChunks and the other stage tables).
typedef struct ChunkParams {
    u8 count;               // 0x00 chunks to spawn
    u8 spread;              // 0x01 scale of the random offset of each chunk from pos
    u8 scaleA;              // 0x02 one end of the random size range
    u8 scaleB;              // 0x03 other end of the random size range
    u16 clut;               // 0x04
    u16 tpage;              // 0x06
    s32 uv;                 // 0x08 u, v, du, dv
} ChunkParams;

// defined elsewhere; declared here for the prototypes below
struct CapturePosArg;
struct PuffBytes;
struct TexInfo;
struct TransMatrixHalves;

// src/game/effects/effect.c
// Effect ids for Effect_Spawn_80069918 / Effect_SpawnXYZ_80069944 / Zako_SpawnEffect_80057524, named after what each
// id looks like. The id selects a fixed script or composite (D_800B183C_effectScripts, D_800B1908_effectComposites), so
// it is the same effect at every call site; Effect_SpawnFrom_8006974C with a stage's own tables is a different table
// and stays numbers. Seen in the running game: each id was spawned alone 260 above Spike by a direct call of
// Effect_SpawnXYZ in Fossil Field and Specter Land room 0x4B. The looks are the Fossil Field pictures; room 0x4B showed
// the same except that the puffs 0x04-0x07 were barely visible against its background and 0x119's flash was pink-white
// there but white in Fossil Field. A numbered name (_2) is a near-identical look told apart only by the id. Colours
// are the picture's. Other ids stay numbers (docs/engine.md "Effects"). 0x119 is not pink like 0x114 (compared frame
// by frame): its dots were pale yellow-green over the grass in Fossil Field (a few pink) and pink and blue in room
// 0x4B; in the code its composite D_800B1808 spawns the parts of 0x105, 0x112 and 0x114 (the yellow, blue and pink
// looks of those ids).
#define EFFECT_PUFF_SMALL 0x04      // small white puff
#define EFFECT_PUFF 0x05            // white puff, wider
#define EFFECT_PUFF_LARGE 0x06      // very large soft white cloud
#define EFFECT_SMOKE_DARK 0x07      // dark smoke puff
#define EFFECT_SPLASH 0x100         // white spray that rises in a column with a ring round its foot
#define EFFECT_SPLASH_2 0x101
#define EFFECT_EXPLOSION 0x102      // orange fire flash with dark debris and a flat ground ring
#define EFFECT_STAR_BURST 0x103     // white flash, then rising stars
#define EFFECT_STAR_BURST_2 0x104
#define EFFECT_FLASH_YELLOW 0x105   // yellow-white flash breaking into glowing dots
#define EFFECT_FLASH_WHITE 0x106    // screen-filling soft white flash
#define EFFECT_RAYS 0x108           // thin rays spreading from the point
#define EFFECT_RAYS_2 0x109
#define EFFECT_EXPLOSION_2 0x10D    // orange fire flash with dark debris, no ground ring
#define EFFECT_FLASH_BLUE 0x112     // blue flash breaking into glowing dots
#define EFFECT_FLASH_YELLOW_2 0x113
#define EFFECT_FLASH_PINK 0x114     // pink flash breaking into glowing dots
#define EFFECT_FLASH_MULTICOLOUR 0x119 // a flash (white in Fossil Field, pink-white in room 0x4B) breaking into dots: seen
                                       // pale yellow-green in Fossil Field, pink and blue in room 0x4B; its composite
                                       // spawns the yellow, blue and pink parts 0x105 / 0x112 / 0x114 (from the code)
extern void Effect_SpawnFrom_8006974C(s32 id, Vec3s *pos, void *scripts, s16 **table);
extern void Effect_Spawn_80069918(s32 id, void *pos);
extern void Effects_Init_80069560(void);
extern void Effect_SpawnXYZ_80069944(int id, s16 x, s16 y, s16 z);
extern void Effects_Update_80069C4C(void);
extern void Effects_ClearPools_8006AA10(void);
extern void Effects_UpdatePools_8006AA58(void);
extern void Effect_Break_8006AAC0(void *pos, s32 model, s32 variant);
extern void Effect_SpawnAtPlayer_8006AB70(void);

// src/game/effects/effect_particle.c
extern void Effect_SpawnPuff_8006D5A8(struct PuffBytes *pos);
extern void Effect_SpawnPuffStill_8006D5C8(struct PuffBytes *pos);
extern void Effect_SpawnPuffSmall_8006D5E8(struct PuffBytes *pos);
extern void Effect_UpdatePuffs_8006D608(void);
extern void DashHoop_ClearRingGlow_8006DB28(void);
extern void DashHoop_UpdateRingGlow_8006DB58(void);
extern void Effect_ClearStreaks_8006E08C(void);
extern void Effect_SpawnStreak_8006E13C(Vec3s *pos, s16 *vel, s32 pattern);
extern void Effect_UpdateStreaks_8006E220(void);
extern void Effect_DrawTexturedSphere_8006E614(SVECTOR *pos, u32 scale, s32 kind, u32 color);
extern void Effect_ClearGlows_8006EDAC(void);
extern void Effect_SpawnGlow_8006EDD8(Bytes8 *pos, s32 shape, s32 radius, s32 delay);
extern void Effect_UpdateGlows_8006EE9C(void);
extern void Effect_SpawnWaterGlow_8006EF68(Vec3s *pos);
extern void Effect_DrawWaterGlows_8006EFE8(void);
extern void Effect_DrawBolt_8006F2D4(SVECTOR *from, SVECTOR *to, u16 seed);
extern void Effect_DrawStrip_8006F430(SVECTOR *v, s32 n, struct TexInfo *tex, s32 k);

// src/game/effects/effect_ring.c
extern void Effect_DrawRing_8006FA70(RingEffect *t);
extern void Effect_ClearRings_8006FEB4(void);
extern void Effect_UpdateRings_8006FF48(void);
extern void Effect_SpawnRingsStep_80070190(SVECTOR *pos, RingEffect *tmpl, s32 n, s32 base, s32 step, SVECTOR *dir);
extern void Effect_SpawnRings_800702E4(SVECTOR *pos, RingEffect *tmpl, s32 n, s32 base, SVECTOR *dir);
extern void Effect_SpawnChunks_80070310(SVECTOR *pos, ChunkParams *prm);
extern void Effect_UpdateChunks_800705C0(void);
extern void Effect_ClearZigzags_80070BA8(void);
extern void Effect_SpawnZigzag_80070BD0(void *pos, u8 posIsVector, s32 tmplFlags, s32 scale);
extern void Effect_UpdateZigzags_80070DF4(void);
extern void Effect_ClearDebris_80071158(void);
extern void Effect_UpdateDebris_800713D0(void);
extern void Effect_SpawnDebris_80071180(Vec3s *pos, s32 model);

// src/game/effects/player_effect.c
extern void Effect_DrawGlow_8006AC50(SVECTOR *pos, s32 mode, s32 flag);
extern void Effect_StartLightColumn_8006B37C(Bytes8 *pos);
#ifndef DECLARES_Effect_Hit_8006B42C
extern void Effect_Hit_8006B42C(s32 pos);
#endif
extern void Player_UpdateEffects_8006B860(void);
extern void Capture_StartEffects_8006C704(struct CapturePosArg *pos);
extern void Capture_UpdateEffects_8006C734(void);
extern void RCCar_SetSignalOrigin_8006D01C(struct TransMatrixHalves *mat);
extern void Effect_GroundImpact_8006B5D0(s16 x, s16 y, s16 z);
extern void Player_SpawnPuff_8006B76C(void);
extern void Player_ResetEffects_8006B83C(void);
extern void Player_SplashIn_8006B8A8(void);
extern void Player_SplashOut_8006B9B0(void);
extern s32 Player_IsUnderwater_8006BA58(void);
extern void Player_SwimBoostWake_8006BF70(void);
extern void Player_GroundImpact_8006BFE4(void);
extern void Boat_UpdateSplashes_8006C018(void);
extern void Player_SpawnSwimKnockbackEffect_8006C264(void);
extern void Player_HitFlash_8006C320(void);
extern void Player_StartHurtEffect_8006C348(int kind);
extern void Player_TwoStepJumpBurst_8006C5EC(void);
extern void Player_WarpInEffects_8006C98C(void);
extern void Player_WarpOutEffects_8006CC88(void);
extern void Player_GadgetSwitchGlow_8006CE40(void);
extern void Player_PushEffect_8006CEFC(s32 unused0, s32 unused1, s32 unused2);
extern void Propeller_FlightParticles_8006CF50(void);
extern void RCCar_ResetSignal_8006D004(void);
extern void RCCar_DrawSignal_8006D0A4(void);

// Globals other files use too. One defined in C is defined in the file that owns it; the rest live in the image's disassembly.
#ifndef DECLARES_D_800B1C58_stripTextures
extern u8 D_800B1C58_stripTextures[];
#endif
#ifndef DECLARES_D_800B1C70_boltStripTex
extern u8 D_800B1C70_boltStripTex[];
#endif
extern RingEffect D_800B1CB4_ringTemplates[];
#ifndef DECLARES_D_800B1D08_ringTemplate1
extern u8 D_800B1D08_ringTemplate1[];
#endif
extern RingEffect D_800B1D5C_ringTemplate2[];
extern u8 D_800B1DB0_ringTemplate3[];
extern u8 D_800B1E04_waterRing[];
extern u8 D_800B1FFC_explosionDisc[];
extern s16 D_800B4E50_waterSurfaceY;

#endif
