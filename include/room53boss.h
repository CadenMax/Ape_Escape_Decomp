#ifndef ROOM53BOSS_H
#define ROOM53BOSS_H

// Specter Land room 0x53 (AMUSEF6): the targeting-screen boss, stage overlay bns.0AB000
// (boss hook 2, SpecterLand_Room53Boss_Init / _CameraHook / _Update). These types
// are only valid inside that overlay: every global here is overlay-local BSS.
// Evidence: docs/specter-land.md ("Room 0x53: the targeting-screen boss").

// Collision shape from Collision_AllocShape_80072280 (the missiles' and the shockwave's hit shapes).
typedef struct Room53BossShape {
    u8 pad00[0x2C];         // 0x00 CollisionShape x .. node (Collision_AllocShape_80072280's shape; this view only
                            //      reads contact)
    u32 contact;            // 0x2C bits 28-31 kind of object touching (6 = this attack shape itself touched a body or Spike, per Collision_UpdateAttack and Collision_RingVsPlayer: a missile is then destroyed and the ring's shape removed)
} Room53BossShape;

// One body part: D_80140470_bossParts[8], 0x80 bytes each (D_801407F0_bossPart7 = &[7],
// the only part UpdateDormant draws). Part 0 is where the camera hook puts the eye.
// The first 0x60 bytes are the object header shared with the player (include/player.h);
// the names match. Parts whose model entry is 0xD4 are registered as collision type 5.
typedef struct Room53BossPart {
    s32 model;              // 0x00 model header
    u8 pad04[0x10];         // 0x04 same bytes as the model slots SkinnedModel.bones/colours/prims/verts
                            //      (Model_BindAuto_80015BC0, Model_ProjectVerts_80016A80 get this object as its model)
    MATRIX *boneMats;       // 0x14 matrix per bone (DrawPart)
    void *animData;         // 0x18 animation data (BindPartModel)
    u8 pad1C[8];            // 0x1C the shared object layout's SkinnedModel slot (rootTrans); no access in retail or the
                            //      prototype
    s32 posX;               // 0x24 position ((0, -0x3600, 0x12B8) for every part)
    s32 posY;               // 0x28
    s32 posZ;               // 0x2C
    u8 pad30[0x14];         // 0x30 the shared object layout's CollisionShape slots (moveX .. dir); no access in retail
                            //      or the prototype
    s16 radius;             // 0x44 collision radius (0x230)
    s16 height;             // 0x46 collision height (0x384)
    s16 hitWord;            // 0x48 CollisionShape.attack of this body: copied into the contact of whatever hits it (Collision_SphereVsBodies); Init writes 0, nothing here reads it
    s16 collFlags;          // 0x4A collision flags (-0x4000)
    u8 pad4C[4];            // 0x4C same bytes as CollisionShape.life (Collision_Set_80071EA4 gets the shape at posX);
                            //      CollisionOwner.collNode (Collision_Set_80071EA4 gets it as the shape's owner)
    u32 contact;            // 0x50 bits 28-31 kind of object touching (0xB = hit by an attack; Update ignores hit kinds 0xD/0xF and RC Car type 2), low 12 bits collider index
    u8 pad54[8];            // 0x54 the shared object layout's CollisionShape slots (unk30/floorObj); no access in
                            //      retail or the prototype
    u16 animFrame;          // 0x5C
    u16 pad5E;              // 0x5E the shared object layout's SkinnedModel slot (animId); no access in retail or the
                            //      prototype
    SVECTOR dir;            // 0x60 facing ((0, 0, -0x1000) at Init)
    u8 pad68[8];            // 0x68 no access in retail or the prototype
    void *anims;            // 0x70 anim table (BindPartModel)
    s32 unk74;              // 0x74 0 at Init
    u8 pad78[8];            // 0x78 no access in retail or the prototype
} Room53BossPart;

// The boss controller: D_801408C0_bossCtl, 0x40 bytes. Absolute aliases of its fields:
// D_801408C4_lockOnWait (lockOnWait), D_801408CC_hitTimer (hitTimer), D_801408E4_muzzlePoint (muzzle),
// D_801408EC_zapPoint (zapPoint).
typedef struct Room53BossCtl {
    s32 frame;              // 0x00 +1 per frame (HUD dot scroll and blinks)
    s32 lockOnWait;         // 0x04 no new lock-on while > 0: 0xF after one, 0x1E at Activate, 0x3C when the shockwave ring appears; the HUD sprite blinks meanwhile
    u8 unk8;                // 0x08 1 at Init
    s32 hitTimer;           // 0x0C 0x20 after a hit, no hits count meanwhile; tints the HUD gradient
    s32 roll;               // 0x10 camera roll in degrees (+-, while hitTimer > 0x10); also shakes the muzzle sprite
    s16 spikeSX;            // 0x14 Spike's screen position (the lock-on box is 0xA0-0xE0, 0x68-0x98)
    s16 spikeSY;            // 0x16
    s16 recoil;             // 0x18 0x10 when a missile fires, * 7 / 8 per frame: lowers the muzzle sprite
    s16 knockTimer;         // 0x1A frames of Spike's knockback left (0x14)
    s16 knockX;             // 0x1C knockback step, * 7 / 8 per frame
    s16 knockY;             // 0x1E
    s16 knockZ;             // 0x20
    s16 pad22;              // 0x22 no access in retail or the prototype
    SVECTOR muzzle;         // 0x24 part 0 + (toward Spike) / 22, y part 0 + eyeOfs: the missiles start here
    SVECTOR zapPoint;       // 0x2C Spike's position - 0x80 in y, the zaps' end point
    s32 dist;               // 0x34 Spike's distance from part 0 (knockback inside 0x300, HUD panel inside 0x47C)
    s16 eyeOfs;             // 0x38 camera eye y + 0x3690 (CameraHook)
    u8 dormant;             // 0x3A 1 from Init until Activate, and again at hp 0 (UpdateDormant)
    u8 hp;                  // 0x3B hits left (6)
    u8 lockOnCount;         // 0x3C lock-ons completed since the last shockwave; the shockwave starts when it exceeds 0x11 + rand(0..7)
} Room53BossCtl;

// The floor shockwave: D_80140900_shockwave, 0x48 bytes. The first 0x40 bytes are the
// ring that Effect_DrawRing_8006FA70 draws (the names follow its local Ring type).
// D_80140944_shockwaveActive is an absolute alias of state.
typedef struct Room53BossShockwave {
    SVECTOR pos;            // 0x00 centre (StartShockwave copies 8 bytes from T_80140280)
    s16 outerZ;             // 0x08 -0x200 (UpdateShockwave state 3); Effect_DrawRing_8006FA70 uses it as the local z of
                            //      every r1-radius vertex (the r2 vertices get z 0); r1 is the outer radius here
    s16 cx;                 // 0x0A 0
    s16 cy;                 // 0x0C 0
    u8 n;                   // 0x0E ring segments (0x20)
    s16 r1;                 // 0x10 outer radius (timer * 96 + 0x100, plus a random -0x40..0x3F)
    s16 r2;                 // 0x12 inner radius (timer * 96)
    s16 angle;              // 0x14 0x38E
    u16 clut;               // 0x16 0x7C2C
    u32 uv;                 // 0x18 0x3F2F0008 (u0, v0, du, dv)
    u32 color;              // 0x1C 0x909090, darkening
    MATRIX m;               // 0x20 identity each frame
    Room53BossShape *shape;      // 0x40 type-0x10 collision shape (the ring's band)
    u8 state;               // 0x44 ROOM53_SHOCKWAVE_* (1 for 0x32 frames, 2 for 0x1F, 3 for 0x29)
    u8 addShape;            // 0x45 1: register the collision shape each frame; 0 once the shape itself touched a body or Spike (contact kind 6 on its own shape)
    s16 timer;              // 0x46
} Room53BossShockwave;

// A homing missile: D_80140948_missiles[4], 0x5C bytes. Starts with the emitter layout
// SpecterLand_Room53Boss_AddHitSphere_8013D708 takes (shape pointer, then an s16 position).
typedef struct Room53BossMissile {
    Room53BossShape *shape;      // 0x00 hit sphere (AddHitSphere, radius 0x80)
    SVECTOR trail[8];       // 0x04 [0] head, the rest the previous positions (drawn as a strip)
    SVECTOR target;         // 0x44 the lock-on spot (+0xC0 in y)
    s16 vx;                 // 0x4C velocity (clamped to +-0xC4)
    s16 vy;                 // 0x4E
    s16 vz;                 // 0x50
    s16 pad52;              // 0x52 the pad of vx/vy/vz seen as an SVECTOR: &vx goes to Effect_SpawnRings_800702E4 as
                            //      one
    u8 state;               // 0x54 ROOM53_MISSILE_* (1 the launch flash, from the code; 3 for timer frames)
    u8 pad55;               // 0x55 no access in retail or the prototype
    s8 size;                // 0x56 strip width (grows by 2 to 0x14)
    u16 timer;              // 0x58 state 1: 1 at spawn, flash size; state 3: frames left
    u16 count;              // 0x5A frames homing (explodes at 0x40)
} Room53BossMissile;

// A lightning zap: D_80140AB8_zaps[16], 0x24 bytes; D_80140CF8_nextZap is the ring index.
typedef struct Room53BossZap {
    SVECTOR from;           // 0x00 start point
    SVECTOR *to;            // 0x08 end point (D_801408EC_zapPoint)
    SVECTOR unkC;           // 0x0C random offset (+-0x10, +-7, +-0x10) or 0 when SpawnZap's randomOffset == 0; never read here
    SVECTOR unk14;          // 0x14 copy of unkC; never read here
    u8 count;               // 0x1C strip points left: 8 at spawn, -1 per frame
    u8 unk1D;               // 0x1D 1 at spawn
    u16 seed;               // 0x1E jitter seed
    s8 unk20;               // 0x20 SpawnZap's fourth argument (8 or 0x10)
    s8 unk21;               // 0x21 SpawnZap's fifth argument (0x20 or 0x80)
} Room53BossZap;

// A lock-on marker: D_80140D00_lockOns[4], 0xC bytes, shrinking on Spike's position.
typedef struct Room53BossLockOn {
    s16 x;                  // 0x0 Spike's position at the lock-on (y - 0x40)
    s16 y;                  // 0x2
    s16 z;                  // 0x4
    u8 active;              // 0x6
    u8 timer;               // 0x7 0x1B at start; a missile fires at 0
    u8 size;                // 0x8 0x40, * 3 / 4 per frame
    u8 pad9[3];             // 0x09 no access in retail or the prototype
} Room53BossLockOn;

// The typed-out readout: D_80140D30_readout, 0x2C bytes, 18 rows of random glyphs.
typedef struct Room53BossReadout {
    s32 cur;                // 0x00 row being typed
    s32 timer;              // 0x04 pause before the next row
    u8 seed[0x12];          // 0x08 per-row glyph seed
    u8 len[0x12];           // 0x1A per-row glyph count (a new row at 0x1E)
} Room53BossReadout;

// A debris shard: D_80141880_debris[16], 0xC bytes (mechanism 2, spawned by ZakoAI_Type3A_43_BreakBurst_80141418).
typedef struct Room53BossDebris {
    s16 x;                  // 0x0
    s16 y;                  // 0x2
    s16 z;                  // 0x4
    s16 floor;              // 0x6 ground height under the spawn point
    s8 vx;                  // 0x8
    s8 vy;                  // 0x9
    s8 vz;                  // 0xA
    u8 life;                // 0xB 0x28-0x47 at spawn, 0 = free
} Room53BossDebris;

// src/overlays/specter_land_room53/specter_land_room53_boss.c
extern void SpecterLand_Room53Boss_Activate_8013FC74(void);

// Room53BossMissile.state and Room53BossShockwave.state, seen in Specter Land room 0x53's fight from a saved scene (the
// fight's start the scene's own). Spike placed 100 above the arena floor by hand (no fall state recorded), cookies held
// at 5 by hand, no input; the record ends with the fight running, no defeat. Spike was knocked down (PLAYER_STATE_HURT)
// ten times; what hit him was not told apart. In the shots white streaks flew toward a pink mark on Spike; which streak
// was which slot or value was not told apart.
#define ROOM53_MISSILE_FREE 0   // a free slot (seen in RAM)
#define ROOM53_MISSILE_FLYING 2 // 46-54 VSyncs (46 flights over the four slots; seen in RAM); from the code it steers
                                // to the spot locked on
#define ROOM53_MISSILE_ENDED 3  // as many VSyncs as its flight, in every run, then ROOM53_MISSILE_FREE (seen in RAM);
                                // from the code it ended at the spot, after 0x40 updates or on a contact
// 1 (the launch) is set and left on the same update (from the code) and was on no row: it stays a number.
#define ROOM53_SHOCKWAVE_OFF 0    // (seen in RAM)
#define ROOM53_SHOCKWAVE_WAIT 1   // 98 VSyncs (both times), from the row the lock-on count went back to 0 (after 18 and
                                  // 21 lock-ons; seen in RAM)
#define ROOM53_SHOCKWAVE_CHARGE 2 // 60 VSyncs (both times): the view tinted purple, pink sparks (seen in game)
#define ROOM53_SHOCKWAVE_RING 3   // 80 VSyncs (both times), then ROOM53_SHOCKWAVE_OFF: a pink-white band across the
                                  // arena (seen in game)

#endif
