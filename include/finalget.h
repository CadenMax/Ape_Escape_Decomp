#ifndef FINALGET_H
#define FINALGET_H

// Final Get, room 0x57 (EXSTG1): the two-phase boss, stage overlay bns.0BC000
// (boss hook 5, FinalGet_BossInit / _CameraFollow / _BossUpdate). These types
// are only valid inside that overlay: every global here is overlay-local BSS.
// Evidence: docs/final-get.md.

// {first, last} frame of one animation; FinalGet_BindModel_8013D000 writes a
// pointer to the model's table of these into the boss's anims.
typedef struct FinalGetAnim {
    u16 start;              // 0x0 first frame (SetBossAnim jumps here, StepBossAnim wraps back here)
    u16 end;                // 0x2 last frame
} FinalGetAnim;

// Three s16 coordinates with no pad: the position inside a shockwave or orb
// (effects are handed its address as a point).
typedef struct FinalGetXYZ {
    s16 vx;                 // 0x0
    s16 vy;                 // 0x2
    s16 vz;                 // 0x4
} FinalGetXYZ;

// Collision shape from Collision_AllocShape_80072280 (FinalGet_AddHitSphere_8013D1FC).
typedef struct FinalGetShape {
    u8 pad00[0x2C];         // 0x00 CollisionShape x .. node (Collision_AllocShape_80072280's shape; this view only
                            //      reads contact)
    u32 contact;            // 0x2C bits 28-31 kind of object touching (6 ends an orb)
} FinalGetShape;

// The boss: D_80142338_boss, 0xA0 bytes. The first 0x60 bytes are the object
// header shared with the player (include/player.h); the names match.
// Phase 1 is model 0 (hp 4), phase 2 (FinalGet_BossPhase2Init_80140E70) model 1 (hp 5).
typedef struct FinalGetBoss {
    s32 model;              // 0x00 model header
    u8 pad04[0x10];         // 0x04 same bytes as the model slots SkinnedModel.bones/colours/prims/verts
                            //      (FinalGet_DrawModelTinted_8013D0A0, Model_BindAuto_80015BC0 get this object as its
                            //      model)
    MATRIX *boneMats;       // 0x14 matrix per bone (BossDraw)
    u16 *animData;          // 0x18 animation data (BindModel)
    u8 pad1C[8];            // 0x1C the shared object layout's SkinnedModel slot (rootTrans); no access in retail or the
                            //      prototype
    s32 posX;               // 0x24 position (also the start of the collision shape)
    s32 posY;               // 0x28
    s32 posZ;               // 0x2C
    u8 pad30[0x14];         // 0x30 the shared object layout's CollisionShape slots (moveX .. dir); no access in retail
                            //      or the prototype
    s16 radius;             // 0x44 collision radius (0xB4; phase 2 0x80, the shield's size while it is up)
    s16 height;             // 0x46 collision height (0x320; phase 2 0x100)
    s16 hitWord;             // 0x48 1 at Init, 0 once caught-able; not read in this overlay
    s16 collFlags;          // 0x4A collision flags (-0x3E00; -0x8000 as a monkey)
    u8 pad4C[4];            // 0x4C same bytes as CollisionShape.life (Collision_Set_80071EA4 gets the shape at posX);
                            //      CollisionOwner.collNode (Collision_Set_80071EA4 gets it as the shape's owner)
    u32 contact;            // 0x50 bits 28-31 kind of object touching (0xB = hit by an attack), low 12 bits collider index
    u8 pad54[8];            // 0x54 the shared object layout's CollisionShape slots (unk30/floorObj); no access in
                            //      retail or the prototype
    u16 animFrame;          // 0x5C
    u16 pad5E;              // 0x5E the shared object layout's SkinnedModel slot (animId); no access in retail or the
                            //      prototype
    SVECTOR dir;            // 0x60 facing ((0, 0, 0x1000) at Init): toward Spike in phase 1, toward (velX, velZ) in phase 2;
                            //      BossDraw spins it during the capture
    u8 pad68[0xC];          // 0x68 no access in retail or the prototype
    FinalGetAnim *anims;    // 0x74 anim table (BindModel)
    u16 anim;               // 0x78 current animation (SetBossAnim)
    u8 animPlaying;         // 0x7A 1 on SetBossAnim, 0 once the frame reaches the anim's end (states wait on it)
    u8 animHold;            // 0x7B 1: stop on the last frame instead of looping
    u8 undefeated;          // 0x7C 1; 0 at phase-2 hp 0: beaten (catchable, still drawn), not dead
    u8 pad7D;               // 0x7D unused in retail. The prototype used it as a hit cooldown (its Final Get
                            //      overlay counts it down each frame, a contact of kind 0xD only counts while it is 0,
                            //      and a hit sets it to 0x5A); retail does this with invuln (0x90)
    u8 hp;                  // 0x7E hits left: 4, then 5 in phase 2
    s16 velX;               // 0x80 velocity (the phase-1 fall, the phase-2 wander)
    s16 velY;               // 0x82
    s16 velZ;               // 0x84
    s16 bob;                // 0x86 phase-1 hover angle (+0x44 per frame in BossDrawScaled)
    u8 point;               // 0x88 current teleport point (index into D_80141CC0_teleportPoints, never the same twice)
    u8 idleMode;            // 0x89 nonzero: count idleTimer down, then teleport (state 4 clears it); 0: roll 1/64 per frame for the attack (state 10). Init 2, after an attack 1; only zero/nonzero matters
    s16 idleTimer;          // 0x8A frames until the next teleport (0x5A, then 0x3C-0x5B)
    u8 pulse;               // 0x8C frame counter in phase-2 state 0x15 only, drives the shield pulse
    s16 timer;              // 0x8E phase-2 timer: orb launches every 0x14, 0x12C after a failed spawn, shield down time
    u16 invuln;             // 0x90 no hit counts while > 0 (0xFFFF after a phase-1 hit)
    s16 shield;             // 0x92 15, -1 per orb launch attempt (even with no free slot), -2 per Spike hit; hp only drops while 0
    s16 targetX;            // 0x94 phase-2 wander target around (-0x100, -0x100)
    s16 targetY;            // 0x96 0; never read
    s16 targetZ;            // 0x98
    s16 pad9A;              // 0x9A no access in retail or the prototype
    s16 knockX;             // 0x9C phase-2 knock-back velocity, * 7 / 8 per frame
    s16 knockZ;             // 0x9E
} FinalGetBoss;

// The state block: D_80142320_bossCtl, 0x10 bytes. Absolute aliases:
// D_80142321_bossState (state), D_80142322_orbLaunchSE (orbLaunchSE), D_80142323_drawDefeated (drawDefeated).
typedef struct FinalGetCtl {
    u8 inactive;            // 0x0 1 from Init until FinalGet_BossStartFight_8013F370; BossUpdate returns and the camera runs the intro orbit
    u8 state;               // 0x1 boss state (FinalGet_SetBossState_8013F398): 1-19 phase 1, 0x14-0x1A phase 2
    u8 orbLaunchSE;         // 0x2 play SE 0xB2 on the next orb launch
    u8 drawDefeated;        // 0x3 1 at Init; while set, the beaten boss (undefeated 0) is still drawn; the capture countdown clears it at 0xFFDF
    s32 timer;              // 0x4 state timer
    u8 capture;             // 0x8 capture active (CaptureStart)
    u8 captureRounds;       // 0x9 capture rounds left (2)
    u16 captureFrames;      // 0xA frames left in the round (16), then counts down from 0xFFFF to the transition
    u16 captureCount;       // 0xC frames since the last round
    u16 introTimer;         // 0xE intro orbit frames (100)
} FinalGetCtl;

// A chunk: D_801423D8_chunks[80], 0xC bytes (ChunksBurst fills all 80).
typedef struct FinalGetChunk {
    s16 x;                  // 0x0
    s16 y;                  // 0x2
    s16 z;                  // 0x4
    s16 vy;                 // 0x6 +3 per frame
    s8 vx;                  // 0x8
    s8 vz;                  // 0x9
    u8 life;                // 0xA 0x28-0x47 at spawn, 0 = free
} FinalGetChunk;

// The phase-1 shot: D_801427A0_shockwave[1], 0x1C bytes. Starts with the
// emitter layout FinalGet_AddHitSphere_8013D1FC takes (shape pointer, then an s16 position).
typedef struct FinalGetShockwave {
    FinalGetShape *shape;   // 0x00 hit sphere from AddHitSphere (state 2)
    FinalGetXYZ pos;        // 0x04
    u8 state;               // 0x0A 0 free, 1 flying to the floor, 2 on the floor: ring + hit sphere (radius 400, shrinking over the last 20 frames)
    u8 timer;               // 0x0B state 1: frames in flight (counts up); state 2: 0x41 counting down to 0; the ring shrinks below 20
    SVECTOR start;          // 0x0C the fire point; never read
    s16 vx;                 // 0x14 direction to (-0x100, -0xA00, -0x100), normalised
    s16 vy;                 // 0x16
    s16 vz;                 // 0x18
    u8 ring;                // 0x1A ring set (D_80142004_shockwaveRings[ring]): 0, then 1
} FinalGetShockwave;

// A charge line: D_801427C0_chargeLines[32], 0xC bytes, easing into the boss.
typedef struct FinalGetChargeLine {
    s16 x;                  // 0x0
    s16 y;                  // 0x2
    s16 z;                  // 0x4
    u8 life;                // 0x6 0x20 at spawn, 0 = free
    u8 effect;              // 0x7 1: drawn as effect 0xCF, 0: a line to the boss
    u8 delay;               // 0x8 0-15 frames before it moves
    s16 dy;                 // 0xA y offset of the point it eases to (-0x24E or -0x40)
} FinalGetChargeLine;

// A phase-2 orb: D_80142940_orbs[4], 0x20 bytes. Same emitter start as FinalGetShockwave.
typedef struct FinalGetOrb {
    FinalGetShape *shape;   // 0x00 hit sphere (OrbHitSphere while homing)
    FinalGetXYZ pos;        // 0x04
    u8 timer;               // 0x0A frames alive (stops at 0xFF): circles while <= 0x80
    u8 state;               // 0x0B 0 free, 1 circling the boss, 2 homing on Spike
    s16 vx;                 // 0x0C
    s16 vy;                 // 0x0E
    s16 vz;                 // 0x10
    s16 size;               // 0x12 drawn size
    s32 angA;               // 0x14 vertical bob angle (+0xAA per frame)
    s32 angB;               // 0x18 orbit angle
    s16 dAngB;              // 0x1C orbit speed (+-0x20..0x60)
    u8 bright;              // 0x1E colour level (at most 0x60)
} FinalGetOrb;

// A floor debris piece: D_801429C0_floorDebris[32], 0xC bytes (the same code as 0B9000's Mechanism_Debris*).
typedef struct FinalGetDebris {
    s16 x;                  // 0x0
    s16 y;                  // 0x2
    s16 z;                  // 0x4
    s16 floor;              // 0x6 ground height under the spawn point (it bounces there)
    s8 vx;                  // 0x8
    s8 vy;                  // 0x9
    s8 vz;                  // 0xA
    u8 life;                // 0xB 0x28-0x47 at spawn, 0 = free
} FinalGetDebris;

// src/overlays/final_get/final_get.c
extern void FinalGet_BossStartFight_8013F370(void);

// FinalGetCtl.state (FinalGet_SetBossState_8013F398) values, seen in game (the fight set up by hand): 1 hovers at its tower point (the only state
// in which a phase-1 hit counts); 2 a glow closes round it; 3 it is gone (flash and rings, 30 frames) and moves to
// another point; 4 it glows in at the new point; 12 the camera closes in and the shot leaves the boss in a flare; 13
// the shot falls to the floor, the camera following it; 0x12 a hit (seen with the contact test forced, hp 4 -> 3):
// explosion, then back to 1; 0x15 phase 2 on the floor, moving about, its shield worn down while Spike stays near (the
// shield comes back at 15 and wears down to 0 on its own); 0x16 a Stun Club hit with the shield down (hp 4 -> 3):
// explosion, then it stands still through 0x17-0x19 until the shield comes back. 0xA and 0xE (before the charge, after
// the shot) and 0x17-0x19 were seen but not told apart on screen: they stay numbers.
#define FINALGET_BOSS_STATE_HOVER 0x01        // hovering at a tower point; phase-1 hits count only here
#define FINALGET_BOSS_STATE_TELEPORT_OUT 0x02 // a glow closes round the boss
#define FINALGET_BOSS_STATE_VANISHED 0x03     // gone (flash and rings), then moved to another point
#define FINALGET_BOSS_STATE_TELEPORT_IN 0x04  // glows in at the new point
#define FINALGET_BOSS_STATE_FIRE 0x0C         // camera close-up, the shot leaves the boss
#define FINALGET_BOSS_STATE_SHOT_FALL 0x0D    // the fired shot falls to the floor
#define FINALGET_BOSS_STATE_HIT 0x12          // hit in phase 1: explosion, hp - 1
#define FINALGET_BOSS_STATE_P2_ROAM 0x15      // phase 2: moves about the floor, shield up or worn down
#define FINALGET_BOSS_STATE_P2_HIT 0x16       // phase 2: hit with the shield down, explosion, hp - 1
#define FINALGET_BOSS_STATE_CHARGE 0x0B       // the charge lines pulled into the boss (FinalGet_ChargeLinesSpawn)
#define FINALGET_BOSS_STATE_FALL 0x13         // the hit boss falls and crashes
#define FINALGET_BOSS_STATE_PHASE2_START 0x14 // phase 2 begins; `state >= 0x14` is the phase-2 test

// FinalGetShockwave.state (the phase-1 shot), seen in a run of the fight set up by hand with no hit forced: room 0x57
// re-entered through code written by hand to call Game_Transition 0xB on R1 (R1 pressed once, which also made Spike
// jump), the boss's init patched past its beaten check and its inactive byte written 0 each time the init ran (code and
// RAM writes by hand), cookies held at 5 by hand, the camera not held, no other input. 1 from the row
// FINALGET_BOSS_STATE_SHOT_FALL began, for 56 VSyncs: 1,161 down and 2,295 along each of x and z toward the floor's
// centre, a blue-white glow coming down in the shots (from the code it starts at the boss); 2 for 130 VSyncs (timer 65
// down to 1) on the floor at y -2688, a white sphere over the floor's centre round Spike, smaller in the last shots,
// cyan rings spreading out; then 0 (seen in game). Spike, standing at the floor's centre, was hurt 4 VSyncs after it
// landed (player state 0x1D, then 0x1E-0x21 to 96 VSyncs); what hit him was not told apart.
#define FINALGET_SHOCKWAVE_FREE 0
#define FINALGET_SHOCKWAVE_FALLING 1
#define FINALGET_SHOCKWAVE_LANDED 2

// FinalGetOrb.state, seen in a run with phase 2 reached by hand: the same writes, holds and R1 press (Spike jumped)
// plus, each time the boss's init ran, code written by hand forcing the phase-1 contact test true, the boss's invuln
// word 0xFFFF and its hp 1: no hit counted in its first hover (the invuln word counting down), and the first that did,
// as it glowed in at its next point, started phase 2. On the first row of FINALGET_BOSS_STATE_P2_ROAM Spike was placed
// by hand 800 from the boss in x, then no input. Four orbs came out 40-41 VSyncs apart. 1 for 276-291 VSyncs (from the
// code until its timer, one step per game update, passes 0x80: 130 updates; some of those updates took 3 VSyncs instead
// of 2), circling 238-404 from the boss in x / z (from the code 256-376 round the boss's position of that update),
// small pink and white glow shapes close round a blue-white shape on the far side of the floor in the shots; 2 for
// 53-75 VSyncs, coming from 1,317-1,948 away from Spike in x / z to 223-396 from him, green-white glow shapes crossing
// the floor toward his small red figure in the shots; then 0 at about the floor's height (seen in game). Spike was
// never hurt in that run.
#define FINALGET_ORB_FREE 0
#define FINALGET_ORB_CIRCLING 1
#define FINALGET_ORB_HOMING 2

#endif
