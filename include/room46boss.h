#ifndef ROOM46BOSS_H
#define ROOM46BOSS_H

// Specter Land room 0x46 (AMUSEB1): the boss, stage overlay
// bns.092800 (boss hook 4, SpecterLand_Room46Boss_Init / _Camera / _Update).
// It fires missile volleys and homing seekers and charges into the wall.
// These types are only valid inside that overlay: every global here is
// overlay-local BSS. Evidence: docs/specter-land.md ("Room 0x46").

// {first, last} frame of one animation; SpecterLand_BindModel_8013D440 points
// an object's anim table at an array of these.
typedef struct Room46BossAnimRange {
    u16 start;              // 0x0 first frame (SetAnim jumps here, the loop wraps back here)
    u16 end;                // 0x2 last frame
} Room46BossAnimRange;

// The body: D_80142260_bossBody, 0x94 bytes (model 0; Init walks it as a
// one-entry array with a 0x94 stride, the weak point follows at +0x98). The first 0x60 bytes
// are the object header shared with the player (include/player.h); the names
// match include/room56boss.h's Room56BossPart.
typedef struct Room46BossBody {
    s32 model;              // 0x00 model header
    u8 pad04[0x20];         // 0x04 same bytes as the model slots SkinnedModel.anim/boneMats/bones/colours/prims/verts
                            //      (SpecterLand_BindModel_8013D440, SpecterLand_DrawModel_8013D63C get this object as
                            //      its model)
    s32 posX;               // 0x24 position (also the start of the collision shape); x is clamped to 0x80..0xB80
    s32 posY;               // 0x28
    s32 posZ;               // 0x2C -0x1B40 at rest, -0xE80 at the wall
    u8 pad30[0x14];         // 0x30 the shared object layout's CollisionShape slots (moveX .. dir); no access in retail
                            //      or the prototype
    s16 radius;             // 0x44 collision radius (0x1C2)
    s16 height;             // 0x46 collision height (0x168)
    s16 attack;             // 0x48 attack word (1)
    s16 collFlags;          // 0x4A collision flags (-0x3E00)
    u8 pad4C[4];            // 0x4C same bytes as CollisionShape.life (Collision_Set_80071EA4 gets the shape at posX);
                            //      CollisionOwner.collNode (Collision_Set_80071EA4 gets it as the shape's owner)
    u32 contact;            // 0x50 bits 28-31 kind of object touching (0xB = hit by an attack shape, include/collision.h), low 12 bits collider index
    u8 pad54[8];            // 0x54 the shared object layout's CollisionShape slots (unk30/floorObj); no access in
                            //      retail or the prototype
    u16 animFrame;          // 0x5C current frame (StepAnim)
    u16 pad5E;              // 0x5E the shared object layout's SkinnedModel slot (animId); no access in retail or the
                            //      prototype
    SVECTOR dir;            // 0x60 facing ((0, 0, 0x1000) at rest), turned by spin every frame
    u8 pad68[0xC];          // 0x68 no access in retail or the prototype
    Room46BossAnimRange *anims; // 0x74 anim table written by BindModel
    u16 animIdx;            // 0x78 current animation (SetAnim)
    u8 animPlaying;         // 0x7A 1 on SetAnim, 0 once the frame reaches the anim's end (states wait on it)
    u8 animHold;            // 0x7B 1: stop on the last frame instead of looping (0 on SetAnim)
    s32 spin;               // 0x7C turn per frame applied to dir (+-0x2D backing off, 0x44 on the way back)
    s32 savedSpin;          // 0x80 spin of the first back-off turn, reused by the second
    u8 active;              // 0x84 1 from Init; 0 at the end of the explosion (Update returns, the camera lets go)
    u8 pad85;               // 0x85 no access in retail or the prototype
    u8 hp;                  // 0x86 5 at Init, -1 per weak-point hit in state 0xE/0x10, 0 = death (state 0x19); effect-7 puffs at 1-3, Effect_SpawnPuff below 3; BossDraw pulses the tint at 2/1, flickers at 0
    u8 unk87;               // 0x87 5 at Init, never read here
    s16 velX;               // 0x88 charge / knock-back x step (the camera shakes by it in state 0x18)
    s16 velY;               // 0x8A (normalised with velX / velZ into dir while charging)
    s16 velZ;               // 0x8C charge z step
    s16 speed;              // 0x8E back-off speed along dir (0x10, +4 per frame up to 0x40)
    s8 recoil;              // 0x90 one-frame z kick of 0x20 per missile launch (BossDraw: z -= recoil, recoil += recoilStep, clamped to <= 0)
    u8 recoilStep;          // 0x91 added to recoil, +8 per draw; with the only values used (0x20/0x20) recoil clears after one frame
    u8 bodyHitCooldown;     // 0x92 body-hit response suppressed while this or weakHitCooldown > 0 (0x10)
    u8 weakHitCooldown;     // 0x93 no weak-point hits while > 0 (0x10); also blocks body hits
} Room46BossBody;

// The weak point: D_801422F8_weakPoint, 0x70 bytes (collision type 5), placed at
// the body + (0, -0x80, -0x200) every frame. D_8014231C_weakPointShape is its posX.
typedef struct Room46BossWeakPoint {
    u8 pad00[0x24];         // 0x00 the shared object layout's SkinnedModel slots (model .. rootTrans); no access in
                            //      retail or the prototype
    s32 posX;               // 0x24 position (collision shape)
    s32 posY;               // 0x28
    s32 posZ;               // 0x2C
    u8 pad30[0x14];         // 0x30 the shared object layout's CollisionShape slots (moveX .. dir); no access in retail
                            //      or the prototype
    s16 radius;             // 0x44 0x50
    s16 height;             // 0x46 0x80
    s16 attack;             // 0x48 0
    s16 collFlags;          // 0x4A 0x4000
    u8 pad4C[4];            // 0x4C same bytes as CollisionShape.life (Collision_Set_80071EA4 gets the shape at posX);
                            //      CollisionOwner.collNode (Collision_Set_80071EA4 gets it as the shape's owner)
    u32 contact;            // 0x50 bits 28-31 kind touching (0xB = hit by an attack shape, include/collision.h)
    u8 pad54[0x1C];         // 0x54 the shared object layout's CollisionShape slots (unk30/floorObj); no access in
                            //      retail or the prototype
} Room46BossWeakPoint;

// The boss controller: D_80141880_bossCtl, 0x20 bytes. Absolute aliases of its
// fields: D_80141881_bossState (state), D_8014188C_stateTimer (stateTimer),
// D_80141890_farTimer (farTimer).
typedef struct Room46BossCtl {
    u8 dormant;             // 0x00 1 from Init until the room mechanism calls StartFight; the camera hook is off meanwhile
    u8 state;               // 0x01 docs/specter-land.md "States" (SetState)
    u16 pushTime;           // 0x02 frames of Spike's push-back left (0x14, PushSpike)
    s16 pushX;              // 0x04 push-back step written to Spike's moveX, * 7 / 8 per frame
    s16 pushY;              // 0x06 0
    s16 pushZ;              // 0x08 push-back step written to Spike's moveZ
    s32 stateTimer;         // 0x0C state timer
    s32 farTimer;           // 0x10 frames Spike has stood at z >= -0x11F7 (the far end, away from the boss) inside the arena while state is 1/0xC; the charge starts at 0x32, ranged attacks pause from 0x19
    s32 idleTimer;          // 0x14 idle frames before the next attack (0x1E, 0x5A at StartFight)
    s32 attacks;            // 0x18 attacks since the fight started or since the last charge; 0 forces a seeker launch and rules out the charge
    u8 itemDropped;         // 0x1C set once a seeker has dropped an item this attack
    u8 bodyGone;            // 0x1D death: the body is no longer drawn (set at the screen flash)
    u8 flash;               // 0x1E death screen flash level, 0xDC down by 4
    u8 camReleased;         // 0x1F set when Spike walks back out after the fight (x < -0x180): the camera hook returns 0
} Room46BossCtl;

typedef struct Room46BossVec3 {
    s16 vx;                 // 0x0
    s16 vy;                 // 0x2
    s16 vz;                 // 0x4
} Room46BossVec3;

// A seeker's velocity (8 bytes; normalised into dir as an SVECTOR).
typedef struct Room46BossSeekerVel {
    s16 vx;                 // 0x0
    s16 vy;                 // 0x2
    s16 vz;                 // 0x4
    u8 dash;                // 0x6 mode 4: frames of the sideways dash left
    u8 dashWait;            // 0x7 mode 4: frames until the next dash
} Room46BossSeekerVel;

// A homing seeker: D_80141D20_seekers[8], 0x94 bytes (model 2, SeekerSpawn).
// Same object header as Room46BossBody.
typedef struct Room46BossSeeker {
    s32 model;              // 0x00 model header
    u8 pad04[0x20];         // 0x04 same bytes as the model slots SkinnedModel.anim/boneMats/bones/colours/prims/verts
                            //      (SpecterLand_BindModel_8013D440, SpecterLand_DrawModel_8013D63C get this object as
                            //      its model)
    VECTOR pos;             // 0x24 position (ZAKO collider, type 4)
    u8 pad34[0x10];         // 0x34 the shared object layout's CollisionShape slots (moveY/moveZ/dir); no access in
                            //      retail or the prototype
    s16 radius;             // 0x44 0x60
    s16 height;             // 0x46 0x40
    s16 attack;             // 0x48 1
    s16 collFlags;          // 0x4A 0x200
    u8 pad4C[4];            // 0x4C same bytes as CollisionShape.life (Collision_Set_80071EA4 gets the shape at posX)
    u32 contact;            // 0x50 bits 28-31 kind touching (0xB = hit by an attack shape, include/collision.h)
    u8 pad54[8];            // 0x54 the shared object layout's CollisionShape slots (unk30/floorObj); no access in
                            //      retail or the prototype
    u16 animFrame;          // 0x5C
    u16 pad5E;              // 0x5E the shared object layout's SkinnedModel slot (animId); no access in retail or the
                            //      prototype
    SVECTOR dir;            // 0x60 facing (follows vel)
    u8 pad68[8];            // 0x68 no access in retail or the prototype
    void *shape;            // 0x70 type-7 hit shape (AddHitSphere), 0 when Spike is out of range
    Room46BossVec3 cur;         // 0x74 its centre (copy of pos as shorts); seekers also register it with Target_Add
    u8 knockTimer;          // 0x7A knock-away frames left (0x20 after the first hit)
    u8 modeTimer;           // 0x7B modes 1-3 counter
    Room46BossAnimRange *anims; // 0x7C written by BindModel
    u8 pad80[2];                // 0x80 no access in retail or the prototype
    u8 delay;               // 0x82 frames before it appears (slot * 0x20)
    u8 mode;                // 0x83 ROOM46_SEEKER_MODE_* (SeekerSpawn's type, then SeekersUpdate's)
    u8 state;               // 0x84 ROOM46_SEEKER_*
    u8 timer;               // 0x85 frames alive
    u16 limit;              // 0x86 explodes after this many frames (0xFFFF, 0xF0 once near Spike)
    Room46BossSeekerVel vel;    // 0x88 velocity
    u8 hp;                  // 0x90 2 hits
} Room46BossSeeker;

// A missile: D_801418A0_missiles[8], 0x90 bytes (model 1, MissileFire from x -/+ 0xDC, side picked by stateTimer & 8).
typedef struct Room46BossMissile {
    s32 model;              // 0x00 model header
    u8 pad04[0x20];         // 0x04 same bytes as the model slots SkinnedModel.anim/boneMats/bones/colours/prims/verts
                            //      (SpecterLand_BindModel_8013D440, SpecterLand_DrawModel_8013D63C get this object as
                            //      its model)
    s32 posX;               // 0x24 position
    s32 posY;               // 0x28 lands at -0xA20
    s32 posZ;               // 0x2C
    u8 pad30[0x2C];         // 0x30 the shared object layout's CollisionShape slots (moveX .. floorObj); no access in
                            //      retail or the prototype
    s16 animFrame;          // 0x5C 0 while drawn
    u16 pad5E;              // 0x5E the shared object layout's SkinnedModel slot (animId); no access in retail or the
                            //      prototype
    SVECTOR dir;            // 0x60 facing (normalised vel)
    u8 pad68[8];            // 0x68 no access in retail or the prototype
    void *shape;            // 0x70 type-7 hit shape (AddHitSphere), 0 when Spike is out of range
    Room46BossVec3 cur;         // 0x74 its centre (copy of pos as shorts)
    Room46BossAnimRange *anims; // 0x7C written by BindModel
    u8 pad80[4];                // 0x80 no access in retail or the prototype
    u8 active;              // 0x84 0 free
    u8 pad85[3];            // 0x85 no access in retail or the prototype
    s16 velX;               // 0x88 velocity (x also drifts toward Spike)
    s16 velY;               // 0x8A -0x10 at the throw, +1 per frame
    s16 velZ;               // 0x8C 30-45 at the throw, +3 per frame
} Room46BossMissile;

// A flung driver: D_801421C0_flungDriver, 0x80 bytes (D_80142240_actorModels follows at +0x80; model 3, FlungDriverLaunch at the death from the body's
// position - 0x100 in y). In the running game it is a person in dark trousers and brown shoes thrown up out of the
// wrecked car at the death (seen in game, with the death forced by hand; who it is was not shown).
typedef struct Room46BossFlungDriver {
    s32 model;              // 0x00 model header
    u8 pad04[0x20];         // 0x04 same bytes as the model slots SkinnedModel.anim/boneMats/bones/colours/prims/verts
                            //      (SpecterLand_BindModel_8013D440, SpecterLand_DrawModel_8013D63C get this object as
                            //      its model)
    VECTOR pos;             // 0x24 position
    u8 pad34[0x28];         // 0x34 the shared object layout's CollisionShape slots (moveY .. floorObj); no access in
                            //      retail or the prototype
    u16 animFrame;          // 0x5C
    u16 pad5E;              // 0x5E the shared object layout's SkinnedModel slot (animId); no access in retail or the
                            //      prototype
    SVECTOR dir;            // 0x60 spun by timer
    u8 pad68[8];            // 0x68 no access in retail or the prototype
    Room46BossAnimRange *anims; // 0x70 written by BindModel (a single looping range)
    u8 pad74[4];                // 0x74 no access in retail or the prototype
    u8 timer;               // 0x78 flight frames left (0x14)
    s16 velY;               // 0x7A -0x5A at launch, +2 per frame
    u8 pad7C[4];            // 0x7C no access in retail or the prototype; the object ends at 0x80, where
                            //      D_80142240_actorModels starts
} Room46BossFlungDriver;

// A debris triangle: D_80142368_debris[80], 0xC bytes (DebrisBurst fills all 80).
typedef struct Room46BossDebris {
    s16 x;                  // 0x0
    s16 y;                  // 0x2
    s16 z;                  // 0x4
    s16 vy;                 // 0x6
    s8 vx;                  // 0x8
    s8 vz;                  // 0x9
    u8 life;                // 0xA 0x28-0x47 at spawn, 0 = free
} Room46BossDebris;

// src/overlays/specter_land_room46/specter_land_room46_boss.c
extern void SpecterLand_Room46Boss_StartFight_8013EEB8(void);

// Room46BossCtl.state (D_80141881_bossState, SpecterLand_Room46Boss_SetState_8013EF00). Seen in game and tied to the
// one function each state runs. 0 and the volley and seeker steps 2, 3, 5-7 and 9 stay numbers.
#define ROOM46_BOSS_STATE_IDLE 0x01     // SpecterLand_Room46Boss_ToIdle_8013EE74's only value
#define ROOM46_BOSS_STATE_MISSILES 0x04 // the only caller of SpecterLand_Room46Boss_MissileFire_8013F5A8 (the pods fire)
#define ROOM46_BOSS_STATE_SEEKERS 0x08  // the only caller of SpecterLand_Room46Boss_SeekerSpawn_8013E1D0 (the seekers:
                                        // small purple shapes low over the arena near Spike, seen in game)
#define ROOM46_BOSS_STATE_DEFEATED 0x19 // hp 0: it blows up and the outro follows
// The charge and what follows it, seen in RAM in two runs of the fight set up by hand: story byte 8 written 2, Spike
// placed into room 0x45's door zone, then his position held at the arena's far end 140 above the floor (z -4200, z >=
// -0x11F7) and the boss's attacks-since-the-last-charge word written 1 each time the charge test read it (from the
// code; it read 0 until the windup's first row); cookies held at 5, no input. The weak point's contact word was written
// 0xB0000000 by hand at the start of CRASHED's update code for 4 VSyncs: in the first run from the VSync after
// AT_WALL's first row (that code did not run then; no hit), in the second from the VSync after CRASHED's first row (a
// hit by hand). Spike, held in the air, read PLAYER_STATE_FALL soon after the arrival, then was hurt during the charge
// (PLAYER_STATE_HURT, then 0x1E to the end of both runs; what hit him not told apart); no defeat. Positions are the
// boss's x / z; each is the same in both runs unless given twice.
#define ROOM46_BOSS_STATE_CHARGE_WINDUP 0x0C // 120 VSyncs in place once the far-end count reached 50 with the attacks
                                             // word above 0 (from the code); a pale blue glow at the car's rear in the
                                             // shot (seen in game)
#define ROOM46_BOSS_STATE_CHARGE 0x0D   // z -6976 to -3812 and x 1536 to 213 in 70 VSyncs, toward the far end
#define ROOM46_BOSS_STATE_CRASHED 0x0E  // at z -3712, the tyre wall, for 80 VSyncs (2 in the hit run); the weak point
                                        // takes hits in it and in AT_WALL only (from the code)
#define ROOM46_BOSS_STATE_AT_WALL 0x10  // still at the wall: 60 VSyncs after CRASHED, 40 after HIT
#define ROOM46_BOSS_STATE_REVERSE 0x11  // backs off the wall, turning: x +762 and z -588 in 44 VSyncs
#define ROOM46_BOSS_STATE_PAUSE 0x12    // stands for 30 VSyncs
#define ROOM46_BOSS_STATE_DRIVE_OFF 0x13 // drives on, turning: x -593 and z -779 in 44 VSyncs
#define ROOM46_BOSS_STATE_RETURN 0x14   // z -5146 to -7335 in 76 VSyncs
#define ROOM46_BOSS_STATE_SETTLE 0x15   // z -7347 to -6971 in 34 VSyncs, then ROOM46_BOSS_STATE_IDLE
#define ROOM46_BOSS_STATE_HIT 0x18      // the hit by hand: hp 5 -> 4 on its first row, x -30 to the arena's x limit
                                        // 0x80, 40 VSyncs, then AT_WALL; an orange blast and a pale glow at the car in
                                        // the shot (seen in game)


// Room46BossSeeker.state, seen in Specter Land room 0x46's fight. Forced setups: story byte 8 written 2 by hand before
// the door (the fight starts with no intro), Spike placed into room 0x45's door zone, then 140 above the arena floor
// (PLAYER_STATE_FALL, then 0x25), the Stun Club put in his hand by a RAM write, and every 30 VSyncs Spike placed 150
// from the first seeker reading 2 in x and turned toward it by hand (20 placements, 8 swings started, 2 hits); cookies
// held at 5 by hand; the record ends with the fight running, no defeat. Spike was knocked down (PLAYER_STATE_HURT) five
// times; what hit him was not told apart. Four seekers came out; slots 4-7 stayed 0.
#define ROOM46_SEEKER_FREE 0         // (seen in RAM)
#define ROOM46_SEEKER_APPEARING 1    // slots 1-3 for 64 / 128 / 192 VSyncs (seen in RAM; their delays, from the code);
                                     // slot 0 was on no row in it (from the code it leaves 1 on the update that sets
                                     // it)
#define ROOM46_SEEKER_FLYING 2       // small purple shapes low over the arena near Spike (seen in game)
#define ROOM46_SEEKER_EXPLODING 3    // 2 VSyncs (one update, four times), then ROOM46_SEEKER_FREE (seen in RAM); none
                                     // of the four after a second hit (their hp stayed above 0), so from the code a
                                     // timeout or the z limit, not told apart
#define ROOM46_SEEKER_KNOCKED_AWAY 4 // 62 VSyncs from the row a club hit took its hp from 2 to 1 (twice), then
                                     // ROOM46_SEEKER_FLYING (seen in RAM)

// Room46BossSeeker.mode, how a flying seeker steers, seen in RAM in the same fight set up the same way (story byte 8
// written 2 by hand, Spike placed into the door zone and then 140 above the arena floor, the Stun Club put in his
// hand by a RAM write, Spike placed by hand 150 from the first flying seeker in x with his facing written and a swing
// pressed, 21 times (9 swings started, 3 hits), cookies held at 5 by hand; no defeat; Spike knocked down four times,
// what hit him not told apart).
// Speeds are the x / z length of vel; "toward Spike" = vel within 45 degrees of the direction to him, while he was
// moved by hand. The value stays in a slot while it is ROOM46_SEEKER_FREE. A mode's first row can still show the
// speed the previous mode's last update left.
#define ROOM46_SEEKER_MODE_HOMING 0  // up to 32-37, toward Spike on 256 of 368 and 139 of 256 rows: one seeker from
                                     // its launch (370 VSyncs), two after a club hit (from the code mode 0 or 1 is
                                     // picked there)
#define ROOM46_SEEKER_MODE_CREEP 1   // slow: at most 8 from its first update (up to 22 on the first rows, left by
                                     // ROOM46_SEEKER_MODE_BRAKE), 5-6 at its end, toward Spike on 31-32 of 32-34 rows;
                                     // 32-34 VSyncs, then ROOM46_SEEKER_MODE_DASH (four times)
#define ROOM46_SEEKER_MODE_DASH 2    // 49, toward Spike, for 2 VSyncs (one update, four times; Spike, placed by hand,
                                     // 156-159 from it each time), then ROOM46_SEEKER_MODE_BRAKE (from the code when
                                     // within 200 of Spike or after 31 updates)
#define ROOM46_SEEKER_MODE_BRAKE 3   // from 49 down to 22 (the last step on ROOM46_SEEKER_MODE_CREEP's first row): 20
                                     // VSyncs (twice, then ROOM46_SEEKER_MODE_CREEP); two more cut at 16, by a club
                                     // hit and by ROOM46_SEEKER_EXPLODING
#define ROOM46_SEEKER_MODE_DRIFT 4   // up to 64, never toward Spike: two seekers from their launch moved 3,045 and
                                     // 2,568 in +z and 1,236 and 1,920 in -x (361 and 422 VSyncs), each in four
                                     // sideways dashes (x speed up to 32 and back to 0; from the code to a random
                                     // side)

#endif
