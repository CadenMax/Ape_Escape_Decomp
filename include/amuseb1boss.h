#ifndef AMUSEB1BOSS_H
#define AMUSEB1BOSS_H

// Specter Land room 0x46 (AMUSEB1): the stage-actor boss, stage module
// bns.092800 (stage actor 4, SpecterLand_BossInit / _BossCamera / _BossUpdate).
// It fires bomb volleys and homing seekers and charges into the wall.
// These types are only valid inside that module: every global here is
// module-local BSS. Evidence: docs/specter-land.md ("Room 0x46").

// {first, last} frame of one animation; SpecterLand_BindModel_8013D440 points
// an object's anim table at an array of these.
typedef struct B1BossAnimRange {
    u16 start;              // 0x0 first frame (SetAnim jumps here, the loop wraps back here)
    u16 end;                // 0x2 last frame
} B1BossAnimRange;

// The body: D_80142260_bossBody, 0x94 bytes (model 0; Init walks it as a
// one-entry array with a 0x94 stride, the weak point follows at +0x98). The first 0x60 bytes
// are the object header shared with the player (include/player.h); the names
// match include/specterboss2.h's Boss2Part.
typedef struct B1BossBody {
    s32 model;              // 0x00 model header
    u8 pad04[0x20];
    s32 posX;               // 0x24 position (also the start of the collision shape); x is clamped to 0x80..0xB80
    s32 posY;               // 0x28
    s32 posZ;               // 0x2C -0x1B40 at rest, -0xE80 at the wall
    u8 pad30[0x14];
    s16 radius;             // 0x44 collision radius (0x1C2)
    s16 height;             // 0x46 collision height (0x168)
    s16 attack;             // 0x48 attack word (1)
    s16 collFlags;          // 0x4A collision flags (-0x3E00)
    u8 pad4C[4];
    u32 contact;            // 0x50 bits 28-31 kind of object touching (0xB = hit by Spike), low 12 bits collider index
    u8 pad54[8];
    u16 animFrame;          // 0x5C current frame (StepAnim)
    u16 pad5E;
    SVECTOR dir;            // 0x60 facing ((0, 0, 0x1000) at rest), turned by spin every frame
    u8 pad68[0xC];
    B1BossAnimRange *anims; // 0x74 anim table written by BindModel
    u16 animIdx;            // 0x78 current animation (SetAnim)
    u8 animPlaying;         // 0x7A 1 on SetAnim, 0 once the frame reaches the anim's end (states wait on it)
    u8 animHold;            // 0x7B 1: stop on the last frame instead of looping (0 on SetAnim)
    s32 spin;               // 0x7C turn per frame applied to dir (+-0x2D backing off, 0x44 on the way back)
    s32 savedSpin;          // 0x80 spin of the first back-off turn, reused by the second
    u8 active;              // 0x84 1 from Init; 0 at the end of the explosion (Update returns, the camera lets go)
    u8 pad85;
    u8 hp;                  // 0x86 5 at Init; smokes at 3 and below, BossDraw blinks it by hp
    u8 maxHp;               // 0x87 5
    s16 velX;               // 0x88 charge / knock-back x step (the camera shakes by it in state 0x18)
    s16 velY;               // 0x8A (normalised with velX / velZ into dir while charging)
    s16 velZ;               // 0x8C charge z step
    s16 speed;              // 0x8E back-off speed along dir (0x10, +4 per frame up to 0x40)
    s8 recoil;              // 0x90 BossDraw: while nonzero, z -= recoil (0x20 when a bomb is thrown), then recoil += recoilStep, clamped to <= 0
    u8 recoilStep;          // 0x91 +8 per frame (0x20 when a bomb is thrown)
    u8 bodyHitCooldown;     // 0x92 no push-back from body hits while > 0 (0x10)
    u8 weakHitCooldown;     // 0x93 no weak-point hits while > 0 (0x10)
} B1BossBody;

// The weak point: D_801422F8_weakPoint, 0x70 bytes (collision type 5), placed at
// the body + (0, -0x80, -0x200) every frame. D_8014231C_weakPointShape is its posX.
typedef struct B1BossWeakPoint {
    u8 pad00[0x24];
    s32 posX;               // 0x24 position (collision shape)
    s32 posY;               // 0x28
    s32 posZ;               // 0x2C
    u8 pad30[0x14];
    s16 radius;             // 0x44 0x50
    s16 height;             // 0x46 0x80
    s16 attack;             // 0x48 0
    s16 collFlags;          // 0x4A 0x4000
    u8 pad4C[4];
    u32 contact;            // 0x50 bits 28-31 kind touching (0xB = hit by Spike)
    u8 pad54[0x1C];
} B1BossWeakPoint;

// The boss controller: D_80141880_bossCtl, 0x20 bytes. Absolute aliases of its
// fields: D_80141881_bossState (state), D_8014188C_stateTimer (stateTimer),
// D_80141890_nearTimer (nearTimer).
typedef struct B1BossCtl {
    u8 dormant;             // 0x00 1 from Init until the room gimmick calls StartFight; the camera hook is off meanwhile
    u8 state;               // 0x01 docs/specter-land.md "States" (SetState)
    u16 pushTime;           // 0x02 frames of Spike's push-back left (0x14, PushSpike)
    s16 pushX;              // 0x04 push-back step written to Spike's moveX, * 7 / 8 per frame
    s16 pushY;              // 0x06 0
    s16 pushZ;              // 0x08 push-back step written to Spike's moveZ
    s16 padA;
    s32 stateTimer;         // 0x0C state timer
    s32 nearTimer;          // 0x10 frames Spike has stayed near while idle (the charge starts at 0x32)
    s32 idleTimer;          // 0x14 idle frames before the next attack (0x1E, 0x5A at StartFight)
    s32 attacks;            // 0x18 attacks since the fight started or since the last charge; 0 forces a seeker launch and rules out the charge
    u8 itemDropped;         // 0x1C set once a seeker has dropped an item this attack
    u8 bodyGone;            // 0x1D death: the body is no longer drawn (set at the screen flash)
    u8 flash;               // 0x1E death screen flash level, 0xDC down by 4
    u8 camReleased;         // 0x1F set when Spike walks back out after the fight (x < -0x180): the camera hook returns 0
} B1BossCtl;

typedef struct B1BossVec3 {
    s16 vx;                 // 0x0
    s16 vy;                 // 0x2
    s16 vz;                 // 0x4
} B1BossVec3;

// A seeker's velocity (8 bytes; normalised into dir as an SVECTOR).
typedef struct B1BossSeekerVel {
    s16 vx;                 // 0x0
    s16 vy;                 // 0x2
    s16 vz;                 // 0x4
    u8 dash;                // 0x6 mode 4: frames of the sideways dash left
    u8 dashWait;            // 0x7 mode 4: frames until the next dash
} B1BossSeekerVel;

// A homing seeker: D_80141D20_seekers[8], 0x94 bytes (model 2, SeekerSpawn).
// Same object header as B1BossBody.
typedef struct B1BossSeeker {
    s32 model;              // 0x00 model header
    u8 pad04[0x20];
    VECTOR pos;             // 0x24 position (ZAKO collider, type 4)
    u8 pad34[0x10];
    s16 radius;             // 0x44 0x60
    s16 height;             // 0x46 0x40
    s16 attack;             // 0x48 1
    s16 collFlags;          // 0x4A 0x200
    u8 pad4C[4];
    u32 contact;            // 0x50 bits 28-31 kind touching (0xB = hit by Spike)
    u8 pad54[8];
    u16 animFrame;          // 0x5C
    u16 pad5E;
    SVECTOR dir;            // 0x60 facing (follows vel)
    u8 pad68[8];
    void *shape;            // 0x70 hit sphere from AddHitSphere (emitter at +0x70)
    B1BossVec3 cur;         // 0x74 position as shorts (emitter position, lock-on target)
    u8 knockTimer;          // 0x7A knock-away frames left (0x20 after the first hit)
    u8 modeTimer;           // 0x7B modes 1-3 counter
    B1BossAnimRange *anims; // 0x7C written by BindModel
    u8 pad80[2];
    u8 delay;               // 0x82 frames before it appears (slot * 0x20)
    u8 mode;                // 0x83 0 homes, 1 aims, 2 dashes, 3 slows down (back to 1), 4 weaves (SeekerSpawn type)
    u8 state;               // 0x84 0 free, 1 appearing, 2 flying, 3 exploding, 4 knocked away
    u8 timer;               // 0x85 frames alive
    u16 limit;              // 0x86 explodes after this many frames (0xFFFF, 0xF0 once near Spike)
    B1BossSeekerVel vel;    // 0x88 velocity
    u8 hp;                  // 0x90 2 hits
    u8 pad91[3];
} B1BossSeeker;

// A bomb: D_801418A0_bombs[8], 0x90 bytes (model 1, BombFire from alternate hands).
typedef struct B1BossBomb {
    s32 model;              // 0x00 model header
    u8 pad04[0x20];
    s32 posX;               // 0x24 position
    s32 posY;               // 0x28 lands at -0xA20
    s32 posZ;               // 0x2C
    u8 pad30[0x2C];
    s16 animFrame;          // 0x5C 0 while drawn
    u16 pad5E;
    SVECTOR dir;            // 0x60 facing (normalised vel)
    u8 pad68[8];
    void *shape;            // 0x70 hit sphere from AddHitSphere (emitter at +0x70)
    B1BossVec3 cur;         // 0x74 position as shorts (emitter position)
    u8 pad7A[2];
    B1BossAnimRange *anims; // 0x7C written by BindModel
    u8 pad80[4];
    u8 active;              // 0x84 0 free
    u8 pad85[3];
    s16 velX;               // 0x88 velocity (x also drifts toward Spike)
    s16 velY;               // 0x8A -0x10 at the throw, +1 per frame
    s16 velZ;               // 0x8C 30-45 at the throw, +3 per frame
    u8 pad8E[2];
} B1BossBomb;

// The flung wreck: D_801421C0_wreck, 0xA0 bytes (model 3, WreckLaunch at the death).
typedef struct B1BossWreck {
    s32 model;              // 0x00 model header
    u8 pad04[0x20];
    VECTOR pos;             // 0x24 position
    u8 pad34[0x28];
    u16 animFrame;          // 0x5C
    u16 pad5E;
    SVECTOR dir;            // 0x60 spun by timer
    u8 pad68[8];
    B1BossAnimRange *anims; // 0x70 written by BindModel (a single looping range)
    u8 pad74[4];
    u8 timer;               // 0x78 flight frames left (0x14)
    u8 pad79;
    s16 velY;               // 0x7A -0x5A at launch, +2 per frame
    u8 pad7C[0x24];
} B1BossWreck;

// A debris triangle: D_80142368_debris[80], 0xC bytes (DebrisBurst fills all 80).
typedef struct B1BossDebris {
    s16 x;                  // 0x0
    s16 y;                  // 0x2
    s16 z;                  // 0x4
    s16 vy;                 // 0x6
    s8 vx;                  // 0x8
    s8 vz;                  // 0x9
    u8 life;                // 0xA 0x28-0x47 at spawn, 0 = free
    u8 padB;
} B1BossDebris;

#endif
