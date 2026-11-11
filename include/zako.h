#ifndef ZAKO_H
#define ZAKO_H

// An animation of Zako.animTable: its first and last frame (the .ZED animation block holds count of these
// pairs; Zako_GetAnimTable_800520C8, Zako_UpdateAll_800511C4 wraps animFrame from end back to start).
typedef struct AnimRange {
    u16 start;              // 0x00 first frame of the animation
    u16 end;                // 0x02 last frame of the animation
} AnimRange;

// A .ZED animation block (at ZakoTypeData.animOfs): the count of AnimRange pairs, the pairs, then the frame data
// (Zako_GetAnimTable_800520C8: animTable = ranges, animData = &ranges[count]).
typedef struct ZakoAnimBlock {
    u16 count;              // 0x00
    u16 unk2;               // 0x02 file data: no code reads it, in retail or the 1999 prototype
    AnimRange ranges[1];    // 0x04
} ZakoAnimBlock;

// A ZAKO (regular enemy) slot: D_800E6A20_zako[16], 0xE4 bytes each
// (Game_ResetActors_80010B50 clears 0x39 words per slot; Zako_UpdateAll_800511C4 steps 0xE4).
// Each frame Zako_UpdateAll calls D_800AF430_zakoHandlers[type](slot); the handlers live in
// main (0x80053570..0x80055348) and in every BNS stage overlay. The first 0x60
// bytes are the object header shared with the player and the monkeys
// (include/player.h, include/monkey.h). Evidence: docs/zako.md.
typedef struct Zako {
    s32 model;              // 0x00 model header
    u8 pad04[0xC];          // 0x04 same bytes as the model slots SkinnedModel.bones/colours/prims
                            //      (Model_BindAuto_80015BC0, ZakoAI_Type26_BindShotModel_8013DF78 get this object as
                            //      its model)
    u8 *verts;              // 0x10 vertex array
    MATRIX *boneMats;           // 0x14 MATRIX * per bone
    s32 animData;           // 0x18 animation data (Zako_GetAnimTable_800520C8)
    s16 rootTrans[3];       // 0x1C root-bone translation
    s32 posX;               // 0x24 position
    s32 posY;               // 0x28
    s32 posZ;               // 0x2C
    u8 pad30[0x14];         // 0x30 the shared object layout's CollisionShape slots (moveX .. dir); only
                            //      Game_ResetActors_80010B50's clear of the whole slot touches it; no other access in
                            //      retail or the 1999 prototype
    s16 radius;                 // 0x44 collision radius (body shape at &posX, shape+0x20); hit spheres often use radius + 0x32
    s16 height;                 // 0x46 body height (CollisionShape.height at shape+0x22): the body centre is posY - height/2; forced to 20000 the enemy is culled (runtime: experiments/runtime/evidence/exp-zako-viewradius-*.json)
    s16 attack;                 // 0x48 attack word (shape+0x24, passed to hit spheres): low nibble = Spike damage, bits 8-15 hit reaction (0x200/0x300/0x400 SE+flash, 0x600 stun, 0xA00, 0xB00), 0xC00 also breaks surfaces
    s16 collFlags;              // 0x4A collision flags / knockback given (shape+0x26): 0x8000 solid (pushes Spike out), 0x4000 skipped by type-8 attacks, bits 8-13 knockback kind (0x100 push, 0x200 launch, 0x400 throw), low byte its table index
    s16 collNode;               // 0x4C collision node index (Collision_Set)
    s16 collLife;               // 0x4E collision shape life (shape+0x2A, CollisionShape.life): Collision_Set sets 0 for this type-4 body shape; zako code never touches it
    u32 contact;            // 0x50 bits 28-31 kind of object touching (0xB = hit by an attack shape), low 12 bits collider index
    u8 pad54[8];            // 0x54 the shared object layout's CollisionShape slots (unk30/floorObj); only
                            //      Game_ResetActors_80010B50's clear of the whole slot touches it; no other access in
                            //      retail or the 1999 prototype
    u16 animFrame;          // 0x5C
    s16 status;                 // 0x5E status seen by others through Zako_GetStatusBySpawn: 1 = killed/down (some types also set 1 while reacting to a hit, e.g. type 0x54), 2 = hit by an attack (contact kind 0xB) on the first latched frame (Zako_UpdateAttackLatch_80052BE8)
    SVECTOR dir;            // 0x60 facing (sin/cos of heading)
    u8 pad68[8];            // 0x68 only Game_ResetActors_80010B50's clear of the whole slot touches it; no other access
                            //      in retail or the 1999 prototype
    u16 roomObj;                // 0x70 room object carried by this zako (D_800EC410_game.roomObjs index from the spawn entry, 0xFFFF = none)
    u8 unk72;               // 0x72 only Game_ResetActors_80010B50's clear of the whole slot touches it; no other access
                            //      in retail or the 1999 prototype
    s8 unk73;               // 0x73 only Game_ResetActors_80010B50's clear of the whole slot touches it; no other access
                            //      in retail or the 1999 prototype
    s32 attach0;                // 0x74 attach point 0 (D_800E78C0_zakoAttachPoints record from Zako_AllocAttachPoint_80057160; bone point refreshed by Zako_UpdateAttachPoints when flags bit 13)
    s32 attach1;                // 0x78 attach point 1 (second D_800E78C0_zakoAttachPoints record; see attach0)
    s8 loopSE;                  // 0x7C looping sound slot (Sound_AddLoopEntry; -1 = none)
    u8 weight;              // 0x7D knockback scale
    u8 type;                // 0x7E enemy type, indexes D_800AF430_zakoHandlers
    u8 anim;                // 0x7F animation index into animTable
    u8 state;               // 0x80 AI state (per type)
    u8 life;                // 0x81 hit points, minus hit damage
    u8 kbMode;              // 0x82 knockback mode (0 none, 4 airborne, 5 slide)
    u8 kbIndex;             // 0x83 index into the D_800AF410_knockbackTable knockback table
    u8 hitFlash;            // 0x84 0x14 on a hit
    u8 kbFrames;                // 0x85 frames since the knockback started; never read
    s16 groundY;            // 0x86 ground height cache
    AnimRange *animTable;   // 0x88 {start, end} frames per animation
    u16 pathLen;            // 0x8C patrol point count
    u8 pathIdx;             // 0x8E current patrol point
    u8 unk8F;                   // 0x8F per-type scratch byte: mostly a repeat counter (Type10/13/28 count to 3, Type11 to 5, Type57 2/5), also a hit cooldown (Type0B reload 0xA, Type39/56 0x1E, Type4A/6C 0x3C), an index (Type24 pylon point and Type50 side from zakoGen.live, Type1A segment number), and for Type06/6B a toggle
    void *path;             // 0x90 patrol points
    s16 velX;               // 0x94 added to the position (Obj_ApplyVelocity)
    s16 velY;               // 0x96
    s16 velZ;               // 0x98
    s16 homeX;              // 0x9A spawn position
    s16 homeY;              // 0x9C
    s16 homeZ;              // 0x9E
    s16 shadowSize;             // 0xA0 shadow size (0 = no shadow)
    s16 viewAngle;              // 0xA2 view-cone angle (4096 = 360 deg); only Zako_DebugDrawAreas_80058974 reads it
    s16 searchRadius;           // 0xA4 detection radius around home (player-in-range tests), from the spawn entry
    s16 areaRadius;             // 0xA6 territory radius around home (area limit, orbit radius), from the spawn entry
    s16 unkA8;              // 0xA8 for most types a speed in 1/8 units (Zako_StepSpeedRamp_80056DE4 caps it at maxSpeed*8; callers pass >>3 to the move helpers); mixed use: Type38 a 0/1 hop value, Type1D an unshifted speed. Type 3 reads it only in states 3 (chase), 6 and 12 (knockback slides) (backlog #17)
    s16 orbitAngle;             // 0xAA orbit angle around home (per type also a bob/sway phase)
    s16 heading;            // 0xAC Obj_TurnToward
    s16 turnLeft;           // 0xAE turn steps remaining
    s16 turnSpeed;          // 0xB0 max turn step
    s16 turnStep;           // 0xB2 signed step per frame
    s32 hit[2];             // 0xB4 hit-sphere records (SLOT())
    s16 unkBC;                  // 0xBC per type: a target point X (Type10/13 dive, Type0A patrol, Type6C aim), also Type0D shot position, Type12/07 previous position
    s16 unkBE;                  // 0xBE per type: target point Y (Type10/13: Spike posY - 0xC8), mixed use as unkBC (Type0D shot Y, Type07 previous Y)
    s16 unkC0;                  // 0xC0 per type: target point Z, mixed use as unkBC
    s16 scaleX;             // 0xC2 per-axis scale when size == 0xFF
    s16 scaleY;             // 0xC4
    s16 scaleZ;             // 0xC6
    u8 size;                // 0xC8 scale in tenths (0xFF = use scaleX/Y/Z)
    u8 countdown;           // 0xC9 Obj_Countdown
    s8 parent;                  // 0xCA slot index of the zako that spawned this one
    s8 slot;                // 0xCB own index in D_800E6A20_zako
    u8 spawner;             // 0xCC spawn-point index (0xFF = none)
    u8 hitAnim;                 // 0xCD animation played when hit
    u8 prevAnim;            // 0xCE animation restored after knockback
    u8 monkeySignal;            // 0xCF signal from the monkey code (Zako_SignalBySpawn_80052CC0): 1 EnterNode, 3 InPlace, 4 RestoreStates; handlers clear it
    s32 groundTilt;             // 0xD0 ground slope under the zako (scratch 0x1F8003FC from Ground_GetHeight: x in the low half, z in the high half); tilts the shadow
    s16 rotX;               // 0xD4 Euler x (flags bits 22-23 == 1)
    s16 rotZ;               // 0xD6 Euler z
    s16 kbSlide;                // 0xD8 slide knockback speed <<3 (kbMode 5)
    u8 kbSlideDecel;            // 0xDA slide knockback deceleration per frame
    u8 kbForce;                 // 0xDB forced knockback mode (nonzero overrides the kind from the hit)
    u8 drops;               // 0xDC drop table index (D_800AF3E0_zakoDropTables)
    u8 unkDD;                   // 0xDD per-type scratch byte: Type38 hop flag (Leap clears, Hop sets 1), Type57 random 0/1 mode, Type6A/6B a flag cleared on a hit, Type09 the current model (0xFF at init, compared with anim)
    u8 unkDE;                   // 0xDE per-type scratch byte: Type36/42/6B a body hit-sphere cooldown (counts down, reloads 0xA), Type1E/3C the handle returned by TrickCastle_AddEffect_8013D54C
    u8 orbitStep;               // 0xDF orbit angle step (from speed / areaRadius)
    union {
        u32 w;              // bit 3 initialised, bit 4 active, bits 22-23 rotation mode
        u16 h[2];
        u8 b[4];
        struct {
            u32 b0 : 1;
            u32 collOff : 1;    // bit 1: body collider removed
            u32 offscreen : 1;  // bit 2: not visible this frame
            u32 init : 1;       // bit 3
            u32 active : 1;     // bit 4
            u32 kbWall : 1;     // bit 5: knockback hit a step and reversed
            u32 pathBack : 1;   // bit 6: walking the patrol path backwards
            u32 b7 : 1;
            u32 groundValid : 1; // bit 8: groundY/groundTilt cached this frame
            u32 wideCull : 1;   // bit 9: use the wide off-screen margin (+500, far limit)
            u32 bounced : 1;    // bit 10: knockback/leap already bounced once, next landing ends it
            u32 b11 : 1;
            u32 hittable : 1;   // bit 12: Spike's attacks can hit it
            u32 hasAttach : 1;  // bit 13: attach points (attach0/attach1) are updated
            u32 hasColl : 1;    // bit 14: has a body collider
            u32 b15 : 1;
            u32 b16 : 1;
            u32 attackLatch : 1; // bit 17: contact kind 0xB (hit by an attack shape) was seen last frame; touching Spike
                                //         (kind 6) does not set it (runtime evidence/exp-zako-attacklatch.json.gz)
            u32 noFallKill : 1; // bit 18: exempt from the fell-below-home kill (homeY + 0x800) in Zako_UpdateAll, its only reader;
                                //         set by Zako_InitGenerator for types 0x6F, 0x23, 0x57, 0x2E, 0x40, 0x45, 0x3D, 0x1A. Runtime: held
                                //         0x900 below home, a type-3 enemy died at once without it and survived with it
                                //         (evidence/exp-zako-nofallkill.json.gz)
            u32 orbitRev : 1;   // bit 19: orbit runs backwards
            u32 kbDone : 1;     // bit 20: knockback motion finished
            u32 b21 : 1;
            u32 rotMode : 2;    // bits 22-23 (1 = rotX/rotZ Euler)
            u32 b24 : 2;        // bits 24-25, read as a pair (Zako_Defeat_80051F3C, Zako_PlayHitEffect_80052884)
            u32 rainbow : 1;    // bit 26: draw with the rainbow colour cycle
            u32 lockOn : 1;     // bit 27: registered as a lock-on target with its collider
            u32 b28 : 1;
            u32 b29 : 1;
            u32 b30 : 1;
            u32 b31 : 1;
        } bits;             // some handlers use bitfield stores
    } flags;                // 0xE0
} Zako;

// The ZAKO generator and frame-hook state: D_800E7860_zakoGen, 0x10 bytes, directly after
// D_800E6A20_zako[16] and ending at D_800E7870_zakoSpawnSlots. Zako_InitGenerator_80057FF0 picks the
// mode from the generator zako's type; Zako_UpdateAll_800511C4 then calls
// D_800AF654_zakoGenHandlers[mode]() every frame. Stage overlays also write a "ride point" here
// (types 0x0B and 0x29). Evidence: docs/zako.md.
typedef struct ZakoGen {
    u8 mode;                // 0x00 generator mode, indexes D_800AF654_zakoGenHandlers (0 none, 1-4 = Zako_Generator1..4; set by Zako_InitGenerator)
    u8 live;                // 0x01 live count of generated zako (++ on spawn, -- when one dies); some stage types use it as a running index instead (0x24, 0x50, 0x6B, 0x20 segment count). Alias D_800E7861_zakoGenLive
    u8 slot;                // 0x02 D_800E6A20_zako slot of the generator zako (its home/searchRadius/areaRadius set the spawn area)
    u8 altPlaceBurstLeft;       // 0x03 burstLeft value whose spawn uses the alternative placement (Zako_Generator3: rand % 2 at burst start, so 1 = the 2nd spawn, 0 = none). That placement is areaRadius from home if Spike is inside areaRadius, else 0x64+rand from Spike if inside searchRadius, else searchRadius/2 from home; other spawns go 0x320+rand from home
    u8 burstLeft;           // 0x04 Generator3: spawns left in the current burst (2 when zakoCtl+0x12 triggers, -1 per spawn)
    u8 hookCount;           // 0x05 number of D_800B8DE0_zakoFrameHooks registered (max 2). Alias D_800E7865_zakoFrameHookCount
    u16 timer;              // 0x06 generator frames until the next spawn
    s16 rideX;              // 0x08 ride point (types 0x0B/0x29 carriers write it; Zako_PlaceRoomObjAtRidePoint_80051760 moves the carried room object here)
    s16 rideY;              // 0x0A
    s16 rideZ;              // 0x0C
    u16 pad0E;              // 0x0E no access in retail or the 1999 prototype
} ZakoGen;

// One spawn entry of the room's .ZED enemy file (0x20 bytes), in the list at
// ZakoCtl.spawns. Zako_Spawn_800508D8 fills a slot from it (type, position, radii,
// room object, path); Zako_RunSpawners_80050B24 treats entries with a spawn count as
// spawn points. Evidence: docs/zako.md.
// The header of a room's .ZED enemy file (Game.zakoData).
typedef struct ZedHeader {
    s32 magic;              // 0x00 ".ZED"
    u16 spawnCount;         // 0x04 spawn entry count
    u16 pathCount;          // 0x06 path table entry count
    s32 spawnsOfs;          // 0x08 file offset of the spawn entries
    s32 pathsOfs;           // 0x0C file offset of the path table
} ZedHeader;

typedef struct ZakoSpawn {
    u16 type;               // 0x00 enemy type (Zako_InitRoom places types below 0xB7 that Zako_IsNotPlacedType_800505A0 allows; Zako_FindEntryByType_80052008)
    s16 x;                  // 0x02 position
    s16 y;                  // 0x04
    s16 z;                  // 0x06
    u16 searchRadius;       // 0x08 -> Zako.searchRadius
    u16 areaRadius;         // 0x0A -> Zako.areaRadius
    u16 roomObj;            // 0x0C -> Zako.roomObj (0xFFFF = none)
    u16 path;               // 0x0E patrol path index for Zako_SetPath_800583DC (0xFFFF = none)
    u16 spawnCount;         // 0x10 spawn point: spawns left (Zako_RunSpawners, -1 per spawn; shown by Zako_DebugDrawAreas)
    u16 spawnRadius;        // 0x12 spawn point: spawns once Spike is farther than this in x/z
    u8 pad14[2];            // 0x14 file data: no code reads it, in retail or the 1999 prototype
    u8 spawned;             // 0x16 1 while it has a live zako: set by Zako_Spawn, cleared by Zako_Kill_80051EB8;
                            //      Zako_SaveRoomKills_800509EC records 0 as killed
    u8 pad17[9];            // 0x17 file data: no code reads it, in retail or the 1999 prototype
} ZakoSpawn;

// The ZAKO room and debug state: D_800E7890_zakoCtl, 0x30 bytes, ending at
// D_800E78C0_zakoAttachPoints. Zako_InitRoom_800505E8 points it at the room's .ZED
// file and resets it. Bytes 0x14-0x21 are the developer menu's ZAKO window
// (Zako_InitDebugMenu_8005880C binds them; the names are its labels). Many fields
// are also reached through absolute aliases, which stay as they are:
// D_800E7894_zakoSpawnPoints = spawns, D_800E7898_zakoPaths = paths, D_800E78A0_zakoCount = count,
// D_800E78A2_zakoGenTrigger = genTrigger, D_800E78A4_zakoMask = mask,
// D_800E78A5_zakoAreaDisp = areaDisp, D_800E78A8_zakoLife = life, D_800E78AB_zakoSearchLen = searchLen,
// D_800E78AC_zakoValue2 = value2, D_800E78AD_zakoValue3 = value3, D_800E78AE_zakoSize = size,
// D_800E78AF_zakoWeight = weight, D_800E78B0_zakoTime = time, D_800E78B1_zakoHoming = homing.
// Evidence: docs/zako.md.
typedef struct ZakoCtl {
    void *file;             // 0x00 the room's .ZED file (D_800EC410_game.zakoData, magic ".ZED")
    ZakoSpawn *spawns;      // 0x04 spawn entries (file + header +8)
    void *paths;            // 0x08 patrol paths (file + header +0xC; Zako_SetPath_800583DC)
    s16 spawnCount;         // 0x0C number of spawn entries (header +4)
    s16 pathCount;              // 0x0E header +6: the number of 8-byte entries in the paths table (measured on all 84 .ZED files of the PAL disc: the table always ends at 8 x this, and every ZakoSpawn.path is below it); no code reads it (runtime: only Zako_InitRoom writes it, evidence/exp-zakoctl-pathcount.json.gz)
    s16 count;              // 0x10 zako slots in use: one per placed entry (Zako_UpdateAll / Zako_DrawAll loop bound)
    u8 genTrigger;          // 0x12 1 arms generator mode 3 (Zako_TriggerGenerator_80052D0C); Zako_Generator3_80057CD0 clears it
    u8 unk13;               // 0x13 set by Unused_SetZakoCtl13_80052D18 (no callers), cleared per room
    u8 mask;                // 0x14 "Mask": nonzero stops Zako_Update_80050C54
    u8 areaDisp;            // 0x15 "AreaDisp": 1 or more draws spawn areas (Zako_DebugDrawAreas), 2 or more body boxes too
    u8 walkSpd;             // 0x16 "Walk  spd"
    u8 chaseSpd;            // 0x17 "Chase spd"
    u8 life;                // 0x18 "Life" (1 per room; Zako_DebugSetLife_800587BC copies it to every slot)
    s8 kbMode;              // 0x19 "dwn,hbk,jmp": knockback override in Zako_ApplyKnockback / Zako_UpdateKnockback
    s8 value1;              // 0x1A "value 1 (+v)": added to speeds (Zako_StepSpeedRamp callers, knockback speed)
    u8 searchLen;           // 0x1B "Search len"
    s8 value2;              // 0x1C "value 2 (-v)": subtracted from speeds (knockback angle)
    s8 value3;              // 0x1D "value 3(act)" (Zako_UpdateKnockback)
    u8 size;                // 0x1E "Size(1/10)"
    s8 weight;              // 0x1F "Weight   5+": subtracted from the knockback scale; 0 per room
    u8 time;                // 0x20 "time"
    u8 homing;              // 0x21 "Homing"
    u8 unk22;               // 0x22 no access in retail or the 1999 prototype
    u8 attachCount;         // 0x23 D_800E78C0_zakoAttachPoints records handed out (Zako_AllocAttachPoint_80057160, max 10)
    u8 pad24[0xC];          // 0x24 no access in retail or the 1999 prototype
} ZakoCtl;

extern Zako D_800E6A20_zako[16];
extern ZakoGen D_800E7860_zakoGen;
extern void Zako_DisableCollision_80051E54(Zako *);
extern void Zako_TakeHit_80052600(Zako *);
extern void Zako_PlayHitEffect_80052884(Zako *);
extern void Zako_Defeat_80051F3C(Zako *);
extern void Zako_PlayCycleSE_80054240(Zako *);
#ifndef DECLARES_Obj_ApplyVelocity_80055510
extern void Obj_ApplyVelocity_80055510(Zako *);
#endif
extern void Zako_InitOrbit_80055F3C(Zako *, s32);
extern void Zako_TurnToPlayer_8005698C(Zako *);
extern s32 Zako_IsSpikeInBoxXYZ_80057014(Zako *, s32);
extern s32 Zako_UpdateLeap_800572EC(Zako *);
extern s32 Obj_Countdown_800558AC(Zako *, s32);

// defined elsewhere; declared here for the prototypes below
struct Actor;
struct AttachPoint;
struct BoundModel;
struct CollisionShape;
struct UnkE78C0;

extern void ZakoAI_SetupOnly_80055348(Zako *z);
extern s32 Zako_IsOutsideArea_80055390(Zako *z, s16 margin);
extern void Zako_ShakeCamera_800553EC(Zako *z, void *shake);
extern void Zako_WalkSnap_80055480(Zako *z);
extern void Zako_SetMoveDir_80055544(Zako *z, s16 *dir, s32 speed, s16 headingOffset);
extern void Zako_MoveTowardHome_80055694(Zako *z, s32 speed, s32 headingOffset);
extern s32 Zako_MoveToPoint_80055738(Zako *z, s16 x, s16 y, s16 zPos, s32 speed);
#ifndef DECLARES_Zako_WalkToXZ_80055AC0
extern s32 Zako_WalkToXZ_80055AC0(Zako *z, s32 targetX, s32 targetZ, s32 step);
#endif
extern void Zako_SetRandomDir_80055D48(Zako *z, s16 speed, s16 headingOffset);
#ifndef DECLARES_Zako_Wander_80055DE0
extern int Zako_Wander_80055DE0(struct Actor *actor, s16 speed, s16 headingOffset);
#endif
extern s16 Zako_AnimPhaseWave_80056030(Zako *z, s16 a, s16 b, s32 offset);
extern void Zako_RunFromPlayer_80056148(Zako *z, s16 speed);
#ifndef DECLARES_Zako_OrbitPoint_80056258
extern void Zako_OrbitPoint_80056258(Zako *z, s16 cx, s16 cz, s16 radius, s16 step);
#endif
extern s16 Zako_MoveAboveGround_80056400(Zako *z, s16 height);
extern s32 Zako_IsPlayerOutOfRange_8005656C(Zako *z, s32 x, s32 y, s32 zPos, s16 radius);
extern s32 Zako_PlayerBehind_80056734(Zako *z, s32 fovDeg, s32 minDot, s16 radius);
extern s32 Zako_SeesPlayer_800567D8(Zako *z, s32 fovDeg, s32 minDot, s16 radius);
extern void Zako_Respawn_80056B04(Zako *z, Vec3i *pos, s16 parent);
extern Zako *Zako_SpawnType_80056BE4(s16 type, s32 pos, s16 parent);
#ifndef DECLARES_Zako_StepSpeedRamp_80056DE4
extern s32 Zako_StepSpeedRamp_80056DE4(Zako *z, s16 maxSpeed, s32 accel, s32 decel);
#endif
#ifndef DECLARES_Zako_SetStateAnim_80056E70
extern void Zako_SetStateAnim_80056E70(Zako *z, u8 state, u8 anim);
#endif
extern s32 Zako_IsSpikeInBoxXZ_80057084(Zako *z, void *box);
extern struct UnkE78C0 *Zako_AllocAttachPoint_80057160(Zako *z, s16 bone, s16 vertex);
extern void Zako_SpawnHitEffect_800573C0(Zako *z, s32 dx, s32 dy, s32 dz);
extern void Zako_SpawnDeflectRing_8005740C(Vec3u *pos);
#ifndef DECLARES_Zako_SpawnDeflectSparks_8005746C
extern void Zako_SpawnDeflectSparks_8005746C(Zako *z, s32 dx, s32 dy, s32 dz);
#endif
extern void Zako_SpawnEffect_80057524(Zako *z, s16 effectId, s32 dx, s32 dy, s32 dz);
extern s32 Zako_AddFrameHook_800575A8(void *hook);
extern void Zako_EmptyStub_80058154(Zako *z, s16 radius);
#ifndef DECLARES_Zako_AddHitSphere_8005815C
extern struct CollisionShape *Zako_AddHitSphere_8005815C(Zako *z, s16 radius, s16 px, s16 py, s16 pz, s16 attack, s16 collFlags);
#endif
extern s32 Zako_AddHitSphereNear_80058240(Zako *z, s16 radius, s16 px, s16 py, s16 pz, s16 attack, s16 collFlags);
#ifndef DECLARES_Zako_AddGrabHitSphere_80058344
extern void Zako_AddGrabHitSphere_80058344(s32 obj, Vec3s *point, s16 radius);
#endif
#ifndef DECLARES_Zako_AddHitSphereAttack800_8005838C
extern void Zako_AddHitSphereAttack800_8005838C(s32 obj, Vec3s *point, s16 radius, s16 collFlags);
#endif
extern s16 Zako_IsNearPathPoint_8005848C(Zako *z, Vec3i *pos, s32 radius, u8 point);
#ifndef DECLARES_Zako_NextPathPoint_800584E8
extern void Zako_NextPathPoint_800584E8(Zako *z, s8 pingPong);
#endif
extern s32 Zako_FollowPath_800585F0(Zako *z, s16 speed, s8 pingPong, s8 use3D);
extern void Zako_WarpToPathPoint_80058658(int z, int point);

// src/game/enemies/enemy_shot.c
extern s32 EnemyShot_Spawn_80059324(SVECTOR *pos, void *owner, s32 type, s32 param);
extern void EnemyShots_Init_80059300(void);
extern void EnemyShots_UpdateAndDraw_80059B28(void);

// src/game/enemies/zako.c
extern s32 Obj_IsOffscreen_80051430(VECTOR *pos, s32 yOffset, s32 wide);
extern void Zako_GetBonePoint_80051640(Zako *z, s32 bone, s32 vert, struct AttachPoint *out);
extern void Zako_DrawModel_80051AC4(s32 *ot, s32 *verts, struct BoundModel *obj, s32 tint);
#ifndef DECLARES_Zako_EnableCollision_80051DEC
extern void Zako_EnableCollision_80051DEC(Zako *z);
#endif
extern void Zako_Kill_80051EB8(Zako *z, s32 countKill);
extern void Zako_SetTypeModel_80052058(Zako *z, s32 type);
extern s32 Zako_GetAnimTable_800520C8(Zako *obj, s32 type);
extern void Zako_DropItems_8005218C(Zako *z);
extern void Zako_ApplyKnockback_8005242C(Zako *z, struct CollisionShape *shape);
extern s32 Zako_TakeDamage_800525C0(Zako *z, struct CollisionShape *hit);
#ifndef DECLARES_Zako_MoveGetGround_800527AC
extern short Zako_MoveGetGround_800527AC(Zako *actor);
#endif
#ifndef DECLARES_Zako_GetStatusBySpawn_80052C6C
extern u16 Zako_GetStatusBySpawn_80052C6C(s16 spawn);
#endif
extern s32 Zako_GetHomeBySpawn_80052D24(s32 spawn, Vec3i *out);
extern void Zako_InitRoom_800505E8(void);
extern void Zako_ClearRoomKills_800509C4(void);
extern void Zako_SaveRoomKills_800509EC(void);
extern void Room_EmptyStub_80050B1C(void);
extern void Zako_Update_80050C54(void);
extern void Zako_SetAnimSet_80052154(Zako *z, s32 type);
extern s32 Zako_KnockbackBounce_800526A8(Zako *obj, s16 ground);
extern void Zako_SignalBySpawn_80052CC0(s16 spawnIdx, s8 signal);
extern void Zako_TriggerGenerator_80052D0C(s8 trigger);

// src/game/enemies/zako_debug.c
extern void Zako_DebugDrawBox_800590EC(VECTOR *pos, s32 w, s32 h);
extern void Zako_InitDebugMenu_8005880C(void);
extern void Zako_DebugDrawAreas_80058974(void);

// src/game/enemies/zako_util.c
extern void Zako_MoveTowardPlayer_800555F8(Zako *z, s32 speed);
extern void Zako_StepOrbitAngle_80055A08(Zako *z, s16 speed);
extern s32 Zako_ReturnToHomeY_80055BBC(Zako *z, s16 speed);
extern void Zako_ChasePlayer_80055C20(Zako *z, s16 speed);
extern s32 Zako_FleePlayer_80055C9C(Zako *z, s16 speed);
extern void Zako_OrbitHome_80055E8C(Zako *z, s16 speed);
extern void Zako_SetForwardVel_80056220(Zako *z, s16 speed);
extern s16 Zako_WalkOnGround_80056364(Zako *z, s16 maxDrop);
extern s32 Zako_FallToGround_800564AC(Zako *z);
extern s32 Zako_IsPlayerOutOfRangeY_8005650C(Zako *z, s32 y);
extern s32 Zako_IsInViewCone_800565E4(Zako *z, s32 fovDeg, s32 minDot, s32 dx, s32 dz);
extern s32 Zako_SeesPlayerFromHome_80056694(Zako *z, s32 fovDeg, s32 minDot);
extern void Obj_TurnToward_8005687C(Zako *z, s16 dx, s16 dz, s16 offset, s16 maxStep);
extern s32 Zako_FindSlotByType_800569E4(s16 type, s16 active);
extern s16 Zako_GetGroundY_80056C78(Zako *z, s16 dx, s16 dy, s16 dz);
extern void Zako_PlaceRandomAroundHome_80056D00(Zako *z, s16 radius);
extern s32 Math_InSquareXZ_80056E9C(s32 x, s32 z, s32 half);
extern void Zako_ClampAnimFrame_800570F4(Zako *z, s32 n);
extern void Zako_LeapAtPlayer_800571E4(Zako *z);
extern void Zako_ClearFrameHooks_80057578(void);
extern void Zako_RunFrameHooks_8005762C(void);
extern void Zako_InitGenerator_80057FF0(Zako *z, s32 type, s32 param);
extern u32 Zako_PopHitResult_8005830C(Zako *z, s32 slot);
extern void Zako_SetPath_800583DC(Zako *z, s32 pathId);
extern s16 Zako_MoveToPathPoint_80058420(Zako *z, u8 point, s8 use3D, s16 speed);
extern void Zako_FacePathPoint_8005868C(Zako *z, s16 idx);

// src/game/enemies/zako_ai.c
extern void Zako_UnmarkParentKills_80054A28(s32 *killMask);

// Globals other files use too. One defined in C is defined in the file that owns it; the rest live in the image's disassembly.
#ifndef DECLARES_D_800E6A7E_zako0Status
extern u16 D_800E6A7E_zako0Status;
#endif
extern u8 D_800E7861_zakoGenLive;
extern ZakoCtl D_800E7890_zakoCtl;
extern s16 D_800E78A0_zakoCount;
extern u8 D_800E78A2_zakoGenTrigger;
#ifndef DECLARES_D_800E78A4_zakoMask
extern u8 D_800E78A4_zakoMask;
#endif
extern u8 D_800E78A5_zakoAreaDisp;
extern s8 D_800E78AC_zakoValue2;

// Zako.flags.w bits, named after the members of the flags bitfield above (each member's comment gives its evidence).
// ATTACK_LATCH and NO_FALL_KILL were checked in the game; the others are code-proof (each bit's setters and readers in
// zako.c / zako_util.c, docs/zako.md). Bits 21 and 24-25 are named just below; bits 0, 7, 11, 15, 16 and 28-31 have
// no name and stay numbers, as does any mask that holds one of them.
#define ZAKO_FLAG_COLL_OFF 0x2
#define ZAKO_FLAG_OFFSCREEN 0x4
#define ZAKO_FLAG_INIT 0x8
#define ZAKO_FLAG_ACTIVE 0x10
#define ZAKO_FLAG_KB_WALL 0x20
#define ZAKO_FLAG_PATH_BACK 0x40
#define ZAKO_FLAG_GROUND_VALID 0x100
#define ZAKO_FLAG_WIDE_CULL 0x200
#define ZAKO_FLAG_BOUNCED 0x400
#define ZAKO_FLAG_HITTABLE 0x1000
#define ZAKO_FLAG_HAS_ATTACH 0x2000
#define ZAKO_FLAG_HAS_COLL 0x4000
#define ZAKO_FLAG_ATTACK_LATCH 0x20000
#define ZAKO_FLAG_NO_FALL_KILL 0x40000
#define ZAKO_FLAG_ORBIT_REV 0x80000
#define ZAKO_FLAG_KB_DONE 0x100000
// Bit 21 (seen: experiments/runtime/verify/2026-11-08-constants-round17/F0-zako-bits.json, forced on a type-3 slot): the
// handler keeps running while kbMode is nonzero (Zako_UpdateAll_800511C4); Zako_EndKnockback_80052900 at life 0 calls
// Zako_EnableCollision_80051DEC instead of Zako_Defeat_80051F3C (code-proof).
#define ZAKO_FLAG_HANDLER_IN_KNOCKBACK 0x200000
// Bits 24-25 (`b24`), read as a pair: Zako_Defeat_80051F3C and Zako_PlayHitEffect_80052884. Seen (same record): pair = 2
// -> the defeat spawns EFFECT_EXPLOSION (0x102) instead of EFFECT_FLASH_WHITE (0x106). From the code: pair = 1 only
// changes the hit SE (Zako_PlayHitEffect_80052884); the record saw the defeat effect unchanged.
#define ZAKO_FLAG_DEFEAT_EXPLOSION 0x2000000
#define ZAKO_FLAG_HIT_KIND_MASK 0x3000000
#define ZAKO_FLAG_ROT_MODE 0xC00000     // the 2-bit rotMode field, read as one value by Zako_CalcMatrix_800518CC
#define ZAKO_FLAG_RAINBOW 0x4000000
#define ZAKO_FLAG_LOCK_ON 0x8000000

// Zako.state per enemy type (the numbers mean something else for every other type). Each value here was seen with that
// behaviour in the running game unless its set says code-proof or not seen (records experiments/runtime/evidence/exp-r17-z03-*, exp-r17-z05-full, exp-r17-z49-leap; docs/zako.md); a type's own code
// uses its own set only.
// Types 0x03 / 0x0E / 0x49 (ZakoAI_Type03_0E_49_80053570), Fossil Field: r17-z03-approach (Spike walked at it with the
// left stick: 1 -> 2 -> 3 -> 6 -> 7 -> 1) and r17-z03-contact (no input: 3 -> 6 -> 7 -> 1; 5 in another slot). 4 lasts
// one frame only (the area edge, code-proof, not seen); 10-12 are type 0x49 only, forced in the running game by writing
// state 10, with Spike placed 3,000 from it (r17-z49-leap: 10 -> 11 -> 12 -> 5).
#define ZAKO_T03_STATE_WANDER 1
#define ZAKO_T03_STATE_HOP 2        // the hop on spotting Spike
#define ZAKO_T03_STATE_CHASE 3
#define ZAKO_T03_STATE_LEFT_AREA 4
#define ZAKO_T03_STATE_GO_HOME 5
#define ZAKO_T03_STATE_SLIDE_BACK 6 // after its hit sphere touched Spike
#define ZAKO_T03_STATE_RUN_AWAY 7   // then runs from Spike, then ZAKO_T03_STATE_WANDER
#define ZAKO_T49_STATE_HOPS 10
#define ZAKO_T49_STATE_LEAP 11
#define ZAKO_T49_STATE_LEAP_END 12
// Types 0x05 / 0x21 / 0x31 (ZakoAI_Type05_21_31_80053EB8), seen in room 0x12 (r17-z05-full, Spike placed 500 from it at
// load) as 2 -> 3 -> 8 -> 6 -> 1 -> 9; the record starts in 2, so 9 -> 2 (spotting Spike) is from the code.
#define ZAKO_T05_STATE_WALK_HOME 1
#define ZAKO_T05_STATE_WIND_UP 2
#define ZAKO_T05_STATE_CHARGE 3
#define ZAKO_T05_STATE_UNWIND 6     // the charge's animation (2) played backwards (from the code), then ZAKO_T05_STATE_WALK_HOME
#define ZAKO_T05_STATE_SPIN_DOWN 8
#define ZAKO_T05_STATE_IDLE 9       // at home, watching the area

// Type 0x3F (ZakoAI_Type3F_Update_8013FB34, the walker with jets, bns.07D000). Seen in room 0x3E, revived (records
// experiments/runtime/evidence/exp-r18-z-t3f-chase, Spike placed 1,000 from it at load, cookies held at 5: 1 -> 2 -> 3 -> 4 -> 19 -> 17 -> 18 -> 12 -> 14 -> 13 -> 8; and
// verify/2026-10-09-ingame-tests-round4/S3-verdicts.tsv for 5, 9-11, 15, 22; S3 set those up by RAM pokes: state 5 with
// life 0, state 4 before the grab, posY below the kill line for 15, state 22). Round 22 (revived the same way, Spike
// placed by RAM writes, cookies held at 5, no state poked): exp-r22-z3f-windup-e (12 with the camera held on the robot) and
// exp-r22-z3f-shells (22 reached on its own and firing). 3 stays a number (anim-only, not told apart; round 21's records
// have the camera off it), and so does 0x14 (hit from behind, not landed).
#define ZAKO_T3F_STATE_WAIT 1           // waits until Spike is in the territory
#define ZAKO_T3F_STATE_DASH 2           // dashes across the room, away from Spike (moved about 2,900 units in the record)
#define ZAKO_T3F_STATE_CHASE 4          // walks toward Spike
#define ZAKO_T3F_STATE_DEATH 5
#define ZAKO_T3F_STATE_STOMP_LAND 8     // after state 13: lands from the air (SE 0x95 and the camera shake from the code)
#define ZAKO_T3F_STATE_GRAB 9           // the grab sphere; 10 carried, 11 thrown (S3)
#define ZAKO_T3F_STATE_CARRY 10
#define ZAKO_T3F_STATE_THROW 11
#define ZAKO_T3F_STATE_JUMP_WINDUP 12   // crouches before the jet jump: its body sank lower on its legs than when standing,
                                        // then in the last 8 of its 40 VSyncs the legs straightened and it lifted off (y -2560 to
                                        // -2748; exp-r22-z3f-windup-e, camera held on it)
#define ZAKO_T3F_STATE_JET_HOVER 13     // at the top of the jump; fires the shell pair (FirePair ran once, 71 VSyncs in;
                                        // exp-r22-z3f-windup)
#define ZAKO_T3F_STATE_JET_RISE 14      // rising on its jets (y -2790 to -3208 in the record)
#define ZAKO_T3F_STATE_FELL_RISE 15     // ZakoAI_Type3F_FellOff_8013F660: jets back up after falling off (S3)
#define ZAKO_T3F_STATE_CHARGE 17        // charges at Spike (distance 1044 -> 439 in the record)
#define ZAKO_T3F_STATE_CHARGE_END 18    // stops after the charge, then the jet jump if Spike is in the territory, else
                                        // ZAKO_T3F_STATE_FIRE_SHELLS (code)
#define ZAKO_T3F_STATE_CHARGE_WINDUP 19 // turns toward Spike and prepares the charge
#define ZAKO_T3F_STATE_FIRE_SHELLS 22   // from outside the territory: FirePair ran every 120 VSyncs (60 game frames); reached on
                                        // its own after ZAKO_T3F_STATE_LEFT_AREA (exp-r22-z3f-shells: Spike placed once outside
                                        // the territory); S3 (round 4) saw the same rate with the state poked
#define ZAKO_T3F_STATE_LEFT_AREA 23     // round 21 (revived as round 18, exp-r21-z3f-behind): chasing, it ended about 2,860 from home
                                        // with Spike placed beside it (placed 150 from it once, then every 20 frames 250
                                        // behind it facing its way, a Stun Club swing each time): 14 VSyncs turning to him, then ZAKO_T3F_STATE_FIRE_SHELLS (14 times)

// Type 0x09 (ZakoAI_Type09_Update, Monkey Hot Springs), seen in room 0x23 (exp-r18-z-t09-near, t09-box; Spike
// placed 700 / 1,300 from it at load, cookies held at 5): 1 -> 2 -> 3, then
// either 5 -> 14 -> 3 or, within 0x600 of Spike, 18 -> 4. The knockback 6 is named from round 19 and 7, 8, 11, 19, 20 by
// round 30 (below); 9, 10, 12, 13, 17 and the death states stay numbers.
#define ZAKO_T09_STATE_WAIT 1           // until Spike enters its box
#define ZAKO_T09_STATE_WAKE 2           // anim 5 (SE 0xB4 from the code), then ZAKO_T09_STATE_WALK
#define ZAKO_T09_STATE_WALK 3
#define ZAKO_T09_STATE_RUN 4
#define ZAKO_T09_STATE_ATTACK 5         // its two blows (SE 0x6D and the hit sphere from the code); Spike seen knocked back
                                        // (states 0x1D-0x20)
#define ZAKO_T09_STATE_ATTACK_END 14
#define ZAKO_T09_STATE_RUN_WINDUP 18
#define ZAKO_T09_STATE_KNOCKED_BACK 6  // round 19: a Stun Club hit (contact 0xB) sent it out of view (exp-r19-z-t09-club: Spike re-placed
                                       // 130 from it before each swing, every 30 frames, cookies held at 5); 7, 8 follow off screen
// Round 30 (exp-r30-z09mhs-club): room 0x23 slot 0 (a white bear in the screenshots), at (-512, -2560, -5120) on the
// first row, its home (exp-r30-probe-homes: the scene loaded, read after 2 VSyncs). Spike placed at it + (130, 0, 0)
// at load (on the rows he read 348 from it in x/z from the first row to 152, not 130); from VSync 150 every 30 VSyncs
// he was to be re-placed at it + (130, 0, 0), turned to face it, and the Stun Club (put in his hand by a RAM write)
// swung with the right stick up for 4 VSyncs, but no swing was made once it had entered 6, so only the swing at VSync
// 150 ran (Spike 130 from it on row 153 only, 348 again from 154; its contact read kind 0xB on rows 162-164 and 166,
// and it entered 6 on row 163); Spike placed at (-5632, -2560, -6656) when it first entered 10 (first on row
// 460, 5,345 from its home in x/z); cookies held at 5; camera held at it + (1200, -800, 0) for the whole run. One
// record row per VSync, 3-2102 (the run stopped there on a controller timeout). Its y read -2560 on every row outside
// 6. 9 (363-458, anim 10) and 10 (459-484, anim 9) stay numbers: both unmoved, and the screenshots show it head down in
// both.
#define ZAKO_T09_STATE_SLIDE 7          // 201-254 (54 VSyncs), anim 7: 986 in x/z, from 550 to 1,536 from its home; the
                                        // screenshots at 203, 231 and 251 show it sitting up
#define ZAKO_T09_STATE_CRASHED 8        // 255-362 (108), anim 8, from where the slide stopped: 466 in x/z, from 1,536 to
                                        // 1,070 from its home; pieces of ice beside it in the screenshot at 279 (the hit
                                        // sphere, camera shake and SEs at the change from 7 are from the code)
#define ZAKO_T09_STATE_RETURN_HOME 11   // 643-1006 (364), anim 0: entered with Spike 5,345 from its home (from the code when
                                        // he is beyond its searchRadius + 200 from its home); from 843 to 201 from its home, 874
                                        // in x/z along the way
#define ZAKO_T09_STATE_AT_HOME 20       // 1007-1120 (114), anim 0: walking on 280 in x across its home, from 196 short of it
                                        // to 84 past it (from the code entered within 200 of its home in x and z)
#define ZAKO_T09_STATE_WAKE_REVERSED 19 // 1121-1406 (286), unmoved at 89 from its home: anim 5 with its frame from 381 down
                                        // to 239 (in ZAKO_T09_STATE_WAKE, 6-150, anim 5 went from 238 up to 380); then
                                        // ZAKO_T09_STATE_WAIT from 1407 to the end
// Type 0x6B (ZakoAI_Type6B_Update_8013FD38, Specter Land room 0x52), seen falling in and attacking (exp-r18-z-t6b-near, Spike
// placed 800 from it at load, cookies held at 5): 1 -> 2 -> 3 -> 5 -> 4, then 9 -> 11 -> 6 -> 7 -> 11 -> 9 ...
// Death states (12, 13) and 8, 10 stay numbers.
#define ZAKO_T6B_STATE_WAIT 1           // until Spike is near its home
#define ZAKO_T6B_STATE_WAIT_ALL_READY 2 // until every enemy of its generator has counted itself in (D_80144650_type6BDropCount == D_800E7861_zakoGenLive, code)
#define ZAKO_T6B_STATE_DROP 3           // falls from y -13240 to the floor
#define ZAKO_T6B_STATE_CHOOSE_ATTACK 4  // one frame, then the next attack
#define ZAKO_T6B_STATE_LAND 5           // the landing clip (SE 0x4B, 0x8D and the ring effect from the code)
#define ZAKO_T6B_STATE_MISSILE_WINDUP 6
#define ZAKO_T6B_STATE_FIRE_MISSILES 7  // ZakoAI_Type6B_FireMissile_8013F390
#define ZAKO_T6B_STATE_FIRE_SHOTS 9     // ZakoAI_Type6B_FireShots_8013F4C8
#define ZAKO_T6B_STATE_ATTACK_END 11    // the recover clip, then ZakoAI_Type6B_ChooseAttack
// Type 0x3C (ZakoAI_Type3C_Update_8013EA4C, Trick Castle room 0x32), seen in exp-r18-z-t3c-near / t3c-close (Spike
// placed 800 / 300 from it at load, cookies held at 5). Its sequence is walk the path out (10), approach (3), attack (4), recover (12) and back (7, 8, 9, 1).
#define ZAKO_T3C_STATE_AT_HOME 1
#define ZAKO_T3C_STATE_APPROACH 3       // seen only as a 2-VSync pass (Spike close: ZAKO_T3C_STATE_ATTACK; outside its area:
                                        // ZAKO_T3C_STATE_WALK_BACK); the walk toward Spike is code (ZakoAI_Type3C_Approach_8013E814)
#define ZAKO_T3C_STATE_ATTACK 4
#define ZAKO_T3C_STATE_WALK_BACK 7
#define ZAKO_T3C_STATE_TURN_AT_HOME 8
#define ZAKO_T3C_STATE_RETURN_END 9     // anim 4 played backwards, then ZAKO_T3C_STATE_AT_HOME
#define ZAKO_T3C_STATE_WALK_OUT 10
#define ZAKO_T3C_STATE_ATTACK_END 12
// Round 19, clubbed (exp-r19-z-t3c-club: Spike re-placed 130 from it before each swing, every 30 frames, cookies held
// at 5): facing Spike it takes the club on its guard and swings its sword back (life
// unchanged, Spike staggered, player state 0x1C), and that state is the contact kind 0xB itself (ZakoAI_Type3C_CheckHit);
// otherwise the hit lands: life -4, knocked back, then ZAKO_T3C_STATE_APPROACH.
#define ZAKO_T3C_STATE_HIT 5
#define ZAKO_T3C_STATE_COUNTER 0xB
// Type 0x11 (ZakoAI_Type11_Update, Jungle River room 9), seen in exp-r18-z-t11-touch (Spike placed 100 from it
// at load, cookies held at 5): 1 -> 2 (grabs Spike, player state 0x2E)
// -> 3 (holds, 60 frames) -> 6 (gives up) -> 5 (release clip) -> 8 -> 1. 7, 9, 10 (death) stay numbers.
#define ZAKO_T11_STATE_NEAR_HOME 1
#define ZAKO_T11_STATE_GRAB 2
#define ZAKO_T11_STATE_HOLD 3
#define ZAKO_T11_STATE_RELEASE 5
#define ZAKO_T11_STATE_GIVE_UP 6
#define ZAKO_T11_STATE_AFTER_RELEASE 8
#define ZAKO_T11_STATE_STRUGGLE 4       // round 19: while it holds Spike, each right-stick push turned 3 into 4 and back (SE_ZAKO_TYPE11_SHAKE; exp-r19-z-t11-club,
                                        // Spike re-placed 130 from it before each swing, every 30 frames, cookies held at 5)

// Type 0x10 in Primitive Ocean (ZakoAI_Type10_Update_80140984) and, from round 26, Dark Ruins and Dexter's Island (below;
// the type-0x10 handlers of Specter's Factory, Urban City and Specter Land rooms 0x4E-0x55 are other code and stay numbers),
// seen in room 0x16 (exp-r18-z-t10-near, Spike placed 700 from it at load, cookies held at 5): 1 -> 2 -> 3 -> 4 -> 1.
// Round 26: ZakoAI_Type10_Update_8013F408 (Dark Ruins, bns.03E000) and the Dexter's Island handler (bns.06B800), whose
// state code reads the same as Primitive Ocean's. exp-r26-z10dr-under (room 0x0B slot 1, Spike placed at it + (0, 200,
// 0) at load, 200 below it; y grows downward) and exp-r26-z10di-near (room 0x18 slot 7, Spike placed at it + (700, 0, 0)
// at load); no pad input, cookies held at 5, camera held at it + (700, -300, 0) in 2-4 (from the chunk after each
// began). Dark Ruins 1 -> 2 -> 3 -> 4 -> 1 -> 2 -> 3 -> 4 (to the end, 706), Dexter's Island 1 -> 2 -> 3 -> 4 ->
// 1 -> 2 (to the end, 702): in 3 it came down at Spike (Dark Ruins 136-155, y -3080 to -2954; Dexter's
// Island 52-81, y -1992 to -1590), and 3 ended the VSync its hit landed (its contact kind 6, Spike knocked back, player
// state 0x1B); 4 took it back up (156-277, y -2954 to -3080; 82-265, y -1590 to -1992), then 1.
#define ZAKO_T10_STATE_ORBIT 1          // circles its home
#define ZAKO_T10_STATE_WINDUP 2         // turns to Spike
#define ZAKO_T10_STATE_CHARGE 3         // flies at Spike (at the position locked in the windup, and SE 0xA6, from the code)
#define ZAKO_T10_STATE_RETURN 4         // back to its orbit

// Type 0x0F in Cryptic Relics only (ZakoAI_Type0F_Update_8013D714; the type-0x0F handlers of Primitive Beach, Primitive
// Ocean, Trick Castle and Specter Land rooms 0x48-0x4C are other code), round 20 in room 0x0F with Spike placed below it
// (experiments/runtime/evidence/exp-r20-z-t0f-under: 600 below it at the start, then re-placed 300 from it before each
// Stun Club swing, every 30 frames, cookies held at 5): 2 -> 3 -> 4 -> 3; it held 1 in round 18's exp-r18-z-t0f-near
// (Spike placed 800 from it at load, cookies held at 5).
#define ZAKO_T0F_STATE_WAIT 1           // hangs above its home until Spike is under it
#define ZAKO_T0F_STATE_DROP 2           // falls to the floor (y -3328 -> -2560 in the record)
#define ZAKO_T0F_STATE_CIRCLE 3         // circles its home on the floor (the angle about the centre grew steadily)
#define ZAKO_T0F_STATE_ATTACK_LANDED 4  // after its hit sphere struck Spike (Spike knocked back, state 0x1D / 0x1F), then 3
// Round 27 ran the other three copies (the same state code as Cryptic Relics', from the code), each with Spike placed
// at it + (0, 600, 0) at load (under it), no pad input, cookies held at 5, camera held on it in 2-4, screenshots every
// 6 VSyncs there (records experiments/runtime/evidence/exp-r27-z0fpb-under, -z0fpo-under, -z0ftc-under; one row per
// VSync, each to its end at 907). All three: 2 -> 3 -> 4 -> 3, 4 entered the VSync after its contact read kind 6 with
// Spike knocked down (player state 0x1D), then 3 to the end; in the last 3 it went round its home about 3 times (the
// angle about the centre of its recorded positions turned 3.2, 3.4 and 3.3 turns), y unchanged.
//  - Primitive Beach (bns.044800), room 0x15 slot 7: 2 3-52 (y -4320 to -2568; a yellow round creature with two large
//    eyes at 25), 3 53-56, 4 57-99 (Spike's red hair beside it at 61), 3 100-907 (on the floor with its shadow at 133).
//  - Primitive Ocean (bns.046800), room 0x17 slot 9: 2 3-44 (y -5376 to -4156), 3 45-48, 4 49-86, 3 87-907.
//  - Trick Castle (bns.062800), room 0x32 slot 1: 1 at 3, 2 4-45 (y -4352 to -3132), 3 46-49, 4 50-87, 3 88-907.
// In Primitive Beach and Primitive Ocean 1 is not in the record (2 from the first row), so it stays a number there.

// Type 0x56 (ZakoAI_Type56_Update_8013EE4C, the clown on a ball in Specter Land room 0x47), round 21 in
// room-47-fight-pb3 (experiments/runtime/evidence/exp-r21-z56-near, -z56-club, -z56-cycle; Spike placed 1,500 from it at
// load in -near, 300 in -club and -cycle, and re-placed there before each Stun Club swing every 30 frames in -club;
// cookies held at 5 in all three): with no input 8 -> 9 -> 6 <-> 7; a Stun Club hit outside 4-7 starts
// 2 -> 3 -> 4 -> 5 -> 3 ... State 2's juggling was seen in round 7 (ledger
// ZakoAI_Type56_StartJuggle). 9 (anims 12, 13, 2, 3; the clown was off screen in every record) and 1 stay numbers.
#define ZAKO_T56_STATE_JUGGLE 2             // stands on its ball and juggles, then ZAKO_T56_STATE_SUMMON
#define ZAKO_T56_STATE_SUMMON 3             // jumps up out of view off the ball and comes back down with the balloons (satellites)
#define ZAKO_T56_STATE_SUMMON_END 4         // back on the ball, the balloons circling it (18-21 VSyncs in the records)
#define ZAKO_T56_STATE_LAUNCH_SATELLITES 5  // the balloons fly at Spike one by one and burst on him; the clown can be hit
#define ZAKO_T56_STATE_CHASE 6              // rolls on its ball after Spike
#define ZAKO_T56_STATE_GO_HOME 7            // rolls back to its home, then ZAKO_T56_STATE_CHASE again (life 24 in the record;
                                            // below 13 life ZAKO_T56_STATE_JUGGLE instead, from the code). Entered right after
                                            // its body hit Spike (player state 0x1D, exp-r21-z56-near tick 628) and, Spike
                                            // untouched, on rolling about 1,520 from its home (ticks 1136, 1674; the area
                                            // radius is 0x600 in the code); Spike was placed 1,500 from it at load
#define ZAKO_T56_STATE_WAIT 8               // until Spike is near its home (stayed 8 for 1,500 VSyncs with Spike 6,160 away)

// Type 0x6C (ZakoAI_Type6C_Update_8013EDBC, the red jet robot of Specter Land room 0x51), round 21 in room-51 with Spike
// held in the air beside its first path point, above it (experiments/runtime/evidence/exp-r21-z6c-held, -z6c-club,
// -z6c-death; Spike's position held, re-placed before each Stun Club swing every 30 frames in -club / -death, cookies
// held at 5): 1 -> 2 -> 3 -> 4 -> 5 -> 6 -> 7 -> 8 -> 4 ... 3 (before the first shots) and 5 (two VSyncs) stay numbers.
#define ZAKO_T6C_STATE_WAIT 1               // until Spike is within 0x800 and above it (stayed 1 with Spike 6,337 away)
#define ZAKO_T6C_STATE_RISE 2               // rises (y -4424 -> -5376 in 32 VSyncs)
#define ZAKO_T6C_STATE_SHOOT 4              // fires its pair of beams at Spike
#define ZAKO_T6C_STATE_MOVE_START 6         // flies off toward another path point on its jets
#define ZAKO_T6C_STATE_MOVE 7               // still flying, until it reaches the point
#define ZAKO_T6C_STATE_BRAKE 8              // stops there, then ZAKO_T6C_STATE_SHOOT
#define ZAKO_T6C_STATE_HIT 9                // a Stun Club hit landed (life 20 -> 16), then it flies off flashing red
#define ZAKO_T6C_STATE_DEFEATED 10          // the hit that took its last life (life poked to 4 -> 0)

// Type 0x6A (ZakoAI_Type6A_Update_8013F4F4, the olive walker with two hammers and a cannon, Urban City room 0x35),
// round 21 (experiments/runtime/evidence/exp-r21-z6a-near with Spike placed 900 from it, -z6a-club and -z6a-death with
// Spike placed 300 from it and re-placed there before each Stun Club swing every 30 frames, -z6a-death with life poked to
// 4; cookies held at 5 in all three; round 22's exp-r22-z6a-beam-cam with Spike placed 900 from it and, once it landed, 1,400, cookies held at 5): 8 -> 9 -> 10 -> 1, then 4 (Spike
// within 0x400) or 5 -> 6 -> 7 (farther), back to 1. 2, 3 (after a beam hit), 10 (also entered on reaching home from
// 11, code) and 11 stay numbers.
#define ZAKO_T6A_STATE_IDLE 1               // at home, turning to Spike; 2 VSyncs in the record before the next attack
#define ZAKO_T6A_STATE_SWING 4              // spins its two hammers round (Spike knocked back, player state 0x1D, then 0x1E-0x21)
#define ZAKO_T6A_STATE_BEAM_WINDUP 5        // raises its cannon
#define ZAKO_T6A_STATE_BEAM_CHARGE 6        // 12 VSyncs, cannon raised; a small white glow at its tip in the last of them
                                            // (exp-r22-z6a-beam-cam, screenshots every 2 VSyncs, camera held on it)
#define ZAKO_T6A_STATE_FIRE_BEAM 7          // fires the lightning bolt: the glow grows into a white ball, the cannon swings
                                            // down, the ball drops to the ground and a bolt runs from it along the ground
                                            // toward Spike (70 VSyncs; same record)
#define ZAKO_T6A_STATE_WAIT 8               // above the room until Spike is near its home and within 200 of its home's height,
                                            // the floor (it dropped when Spike fell to y -2154, not while he was at its own height)
#define ZAKO_T6A_STATE_DROP 9               // falls to the floor (y -5048 -> -2048)
#define ZAKO_T6A_STATE_DYING 12             // after the hit that took its last life: burns and sparks
#define ZAKO_T6A_STATE_EXPLODED 13          // blows apart into its parts, then the slot is freed

// Type 0x16 (ZakoAI_Type16_Update_8013E134, the blue shot thrower of Tranquil Temple), round 21 in room 0x26 with Spike
// placed 600 from its home at load, cookies held at 5 and no input (experiments/runtime/evidence/exp-r21-z16-near): 2 -> 7 -> 3 -> 4 -> 3 -> 5 -> 9 -> 5 -> 6 ...
// 3 (both its wind-up, anims 4-5, and the clip after the throw, anim 7) and 8 stay numbers (1, 6, 7, 11: round 28,
// below).
#define ZAKO_T16_STATE_DROP 2               // appears above the floor near Spike and falls (y -3584 -> -2560)
#define ZAKO_T16_STATE_THROW 4              // throws its shots at Spike (he was knocked down, player state 0x1D, then 0x1E-0x21)
#define ZAKO_T16_STATE_FLEE 5               // runs from Spike (1,030 -> 1,813 away)
#define ZAKO_T16_STATE_JUMP_HOME 9          // when it cannot run farther: one leap back toward its home, then ZAKO_T16_STATE_FLEE
// Round 28, room 0x26, slot 0, cookies held at 5, no camera hold. exp-r28-z16-away: Spike placed at it + (600, 0, 0) at
// load and, by RAM writes at VSync 300, at (256, -2048, -4352) (where the scene starts him, 5,133 from it); no pad
// input; screenshots every 6 VSyncs in 1 and 6-8 (those at 300-308, in 6, show it, blue, at the left with Spike in the
// middle; 314 only its edge at the left; the later ones show Spike, not it). Up to 296 as round 21, then 6 297-308 (anim
// 9), 7 309-370 (anim 10), 6 371-396 (anims 11, 12), 7 397-458 (anim 13), 6 459-472 (anim 14), 8 473-524 (anim 4), 1
// from 525 to the end (902); its x/z unchanged from 297. exp-r28-z16-club: Spike placed at it + (180, 0, 0) at load and
// re-placed there, turned to face it, before each Stun Club swing every 30 VSyncs from VSync 40 (the club put in his
// hand by a RAM write). 8 (anim 4 for 52 VSyncs after anim 14, then 1; from the code collision off and a burst) stays
// a number: nothing on screen shows it.
#define ZAKO_T16_STATE_WAIT 1               // -away from 525 to the end with Spike 5,133 from it; -club 173-294 and 477-598
                                            // with Spike 180 from it, then ZAKO_T16_STATE_DROP (from the code size 0, a
                                            // 60-update count, then Spike inside its search radius of its home)
#define ZAKO_T16_STATE_IDLE_ANIM 6          // plays its anims on, one after another: 9 (297-308), 11 and 12 (371-396), 14
                                            // (459-472) in -away
#define ZAKO_T16_STATE_IDLE_PAUSE 7         // its anim frame alternating 173/174 (309-370, anim 10) and 190/191 (397-458, anim
                                            // 13), 62 VSyncs each, with Spike 5,133 away. Also 27-44 in -away, -club and
                                            // round 21's record, right after the drop (anim 1 running on, frames 39-47 in
                                            // -away), each left for 3 (the throw) at 45 with Spike 1,030 / 180 / 1,030 from
                                            // it; round 21's left it for 3 at 311 too, Spike 575 from it
#define ZAKO_T16_STATE_HURT 11              // -club 53-172 and 357-476: entered on the row its life went 12 -> 8 and 8 -> 4,
                                            // after contact kind 0xB (CONTACT_HIT_BY_ATTACK) on the row before; y from -3060
                                            // to -2710; 120 VSyncs each, then ZAKO_T16_STATE_WAIT. The screenshots in it do
                                            // not show it clearly

// Type 0x26 in Icicle Cave (ZakoAI_Type26_Update_8013E778, bns.050800) and, from round 23, Monkey Hot Springs (below),
// round 22 in room 0x1E, slot 3, with Spike placed 700 from it at load, cookies held at 5 and no input
// (experiments/runtime/evidence/exp-r22-z26-near; exp-r22-z26-cam has the camera held on it): 1 -> 3 -> 2 -> 7 -> 4 -> 6
// -> 1, three times in full. 2 (2 VSyncs each time, not told apart on screen), 5 and 8 (not reached) stay numbers.
// Round 23: the same names also in Monkey Hot Springs' handler (ZakoAI_Type26_Update_8013FAEC / _Emerge_8013F958,
// bns.056000, a separate copy whose state code reads the same). Seen in room 0x21, slot 0, Spike placed 700 from it at
// load, cookies held at 5, no input, camera held on it (experiments/runtime/evidence/exp-r23-z26m-near): 2 -> 7 -> 4 -> 6 -> 1 -> 3 -> 2 ...
// through the whole 1200-VSync record, with the same pictures on a stone floor: under the floor in 1 (92 VSyncs), rising out of it
// in a puff of dust in 3 (58), the cannon pointed in 7 (18), a shot flying toward Spike in 4 (it knocked him down,
// player state 0x1D, at ticks 480, 734 and 1190), a flash as it sank in 6 (22). Three times 4 lasted only 2 VSyncs
// (ticks 28, 222, 926) and Spike was not knocked down.
#define ZAKO_T26_STATE_UNDERGROUND 1        // nothing of it in view (19-92 VSyncs); it moves away from Spike under the snow (code; under
                                            // the stone floor in Monkey Hot Springs)
#define ZAKO_T26_STATE_EMERGE 3             // a burst of snow at its spot, then it rises out of the snow and turns (58-59 VSyncs);
                                            // in Monkey Hot Springs a puff of dust from the stone floor
#define ZAKO_T26_STATE_FIRE_WINDUP 7        // points its cannon (18 VSyncs; SE 0x61 from the code)
#define ZAKO_T26_STATE_SHOOT 4              // fires a dark shot toward Spike (one seen in flight); Spike was knocked down
                                            // (player state 0x1D) as each ended (58-80 VSyncs)
#define ZAKO_T26_STATE_BURROW 6             // rears up with snow spraying at its base and sinks out of view (22 VSyncs);
                                            // in Monkey Hot Springs a flash as it sank

// Types 0x2C / 0x70 (ZakoAI_Type2C_Update_8013F2CC, Dexter's Island bns.06B800, one handler for both), round 22 with
// the type-0x2C column in room 0x1C, slot 2, Spike placed 600 from it at load, cookies held at 5 and no input
// (experiments/runtime/evidence/exp-r22-z2c-near): 2 -> 1 -> 2 -> 1. A 0x70 enters 1 when it lands (code). The other
// states stay numbers: a Stun Club (put in Spike's hand by a RAM write), swung every 30 VSyncs with Spike re-placed each
// time at the column + (250, 650, 0) facing it (exp-r22-z2c-club), never hit it, so 3 and 8-10
// were not reached, and 4-7 are the type-0x70 drop cycle, not run. Round 27 (below) reached 3, 4, 5 and 8-10.
#define ZAKO_T2C_STATE_WAIT 1               // anim 0 for 122 VSyncs; it attacks again only with Spike within 0x400 of its home (code)
#define ZAKO_T2C_STATE_ATTACK 2             // anim 0, then anim 1 with its hit sphere (code); the second attack struck Spike
                                            // (its contact kind 6, player state 0x1D at tick 409)
// Round 23, a type-0x70 child in room 0x1B (Time Attack scene, so its type-0x71 parent is not yet beaten), slot 0, Spike
// placed 1,200 from it at load, 1,536 above the floor (he dropped onto it by tick 51), cookies held at 5, no input; the
// scene reached through the level select with its cursor written and Spike placed in each door zone on the way
// (experiments/runtime/evidence/exp-r23-z70-drop): 6 (y -7866) -> 5
// at tick 95 (y unchanged) -> 7 at 195 -> 1 at 275. The screenshots show nothing of it (dark, far off), so only 7 is named,
// from the recorded height; 5 and 6 (both held high, code: 6 waits for the parent, 5 is a random delay) stayed numbers
// (5 is named by round 27, below).
#define ZAKO_T2C_STATE_DROP 7               // falls from y -7866 to its home height -4746 (195-274; y grows downward), then
                                            // ZAKO_T2C_STATE_WAIT
// Round 27 (one record row per VSync), with the Stun Club put in Spike's hand by a RAM write and swung (right stick up
// for 4 VSyncs) every 30 VSyncs, Spike re-placed before each swing at the zako's attach point 0 (the body box's point,
// from the code) + (180, 100, 0) and turned to face it; Spike placed at the zako + (180, 100, 0) at load; cookies held
// at 5. exp-r27-z2c-att: the type-0x2C column, room 0x1C slot 2, swings from VSync 20, camera held at it + (900, -600,
// 0) in 3 and 8-10, which put the camera inside the rock: the screenshots from 560 to the end show only the cave wall;
// 552 and 556 (in 8, before the hold took effect) show the column, drawn red at 552, with Spike beside it. 2 -> 3 -> 1 ->
// 2 -> 1 -> 3 -> 1 -> 8 -> 9 -> 10, to the record's end (1204). exp-r27-z2c-att2 and -att3 (the same setup without the
// camera hold, ending at 1002 and 2002) went differently: hits at 903 and 1563 only, 3 each time, no 8. exp-r27-z70-att:
// a type-0x70 child, room 0x1B (the Time Attack scene of round 23), slot 0, swings from VSync 280, no camera hold:
// 6 3-98 -> 5 99-196 -> 7 197-276 -> 1 -> 2 -> 1 -> 4 535-616 -> 5 617 to the end (1504). 6 (held high at y -7866 at
// load) stays a number.
#define ZAKO_T2C_STATE_HIT 3                // -z2c-att 188-211 and 488-511: entered the VSync a club hit took its life 12 -> 8
                                            // and 8 -> 4, anim 3 for 24 VSyncs, then ZAKO_T2C_STATE_WAIT; -att2 903-926
                                            // (12 -> 8). Spike beside a brown segmented column at 192 (taken before
                                            // the camera hold began)
#define ZAKO_T2C_STATE_KNOCKED_UP 4         // -z70-att 535-616: entered 12 rows after the swing at VSync 520 of the run (record
                                            // row 523; rows start at 3); rose from y -4746
                                            // to -7866; its life read 4 before and after (the code resets it to 4
                                            // when the hit takes it)
#define ZAKO_T2C_STATE_DROP_WAIT 5          // -z70-att 99-196 at y -7866, then ZAKO_T2C_STATE_DROP (round 23: 95-194, then
                                            // DROP); after ZAKO_T2C_STATE_KNOCKED_UP held at -7866 from 617 to the end
                                            // (1504). From the code a count (random after 6, 600 game updates after 4)
#define ZAKO_T2C_STATE_DEFEATED 8           // -z2c-att 548-629: entered the VSync the third hit took its life 4 -> 0; anim 0,
                                            // its frame from 18 to 58
#define ZAKO_T2C_STATE_DEFEATED_HOLD 9      // -z2c-att 630-711: anim frame held at 58 (from the code its model swapped to 0xA6,
                                            // SE 0x3B, debris effects)
#define ZAKO_T2C_STATE_RISE_AWAY 10         // -z2c-att from 712: rose from y -4746 to -7938 (712-824), then unchanged to the end
                                            // (1204). From the code it is killed 3120 above home and sends
                                            // Mechanism_Signal(12, 2); the signal was not recorded

// Type 0x04, the T-Rex of Dinosaur Valley (ZakoAI_Type04_* of bns.033000), round 27 in room 0x04, slot 0
// (exp-r27-z04-front): Spike placed at it + (1000, 0, 0) at load (in front of it: its facing vector read (4095, 0)), no
// pad input, cookies held at 5, no camera hold, screenshots every 6 VSyncs in 2-6 and 8. Its life read 0 throughout
// (the scene's own value). 1 -> 2 -> 3 -> 4 -> 5 -> 1, then 1 to the record's end (1505). 6 (turn about, from
// the code) and 8 (its attack landed, from the code) were not reached there (6: round 28, below; 8 stays a number).
#define ZAKO_T04_STATE_WALK 1           // 3-65: x from 1084 to 1703 toward Spike, anim 0; from 320 it walked a rectangular
                                        // route, 368 from Spike at 320, 5,684 at 1100, 3,073 at the end (Spike moved 16
                                        // in x and in z after 320)
#define ZAKO_T04_STATE_ALERT 2          // 66-153: x unchanged, anim 2; the green T-Rex standing upright, head raised (103),
                                        // then leaning forward (145)
#define ZAKO_T04_STATE_CHARGE 3         // 154-165: x from 1723 to 2033, velX 20 then 62 from 156; lunging at Spike (157)
#define ZAKO_T04_STATE_BRAKE 4          // 166-181: velX halved to 31 at 166, x to 2312; its head lowered at Spike (169, 181)
#define ZAKO_T04_STATE_CHARGE_END 5     // 182-319: velX 0, anim 6; head down with rock chunks and dust about a hole in the
                                        // ground (199), the chunks and the hole beside Spike (247); then
                                        // ZAKO_T04_STATE_WALK. From the code also entered after a brake runs out (anim 9)
// Round 28 (exp-r28-z04-near: room 0x04, slot 0, Spike placed at it + (500, 0, 0) at load, in front of it; no pad
// input, cookies held at 5, no camera hold; screenshots every 6 VSyncs in 2-6 and 8). It walked on past him (by 120
// Spike, given no input, had been moved from (1584, 4608) to (1948, 4972)), and both times it entered 6 he was behind
// it (his offset from it dotted with its facing vector: -375 at 127, -672 at 367). 8 (its attack landed, from the code)
// was still not reached (exp-r28-z04-close, Spike placed 1,300 in front of it at load, no input, cookies held at 5: its
// charge ended in 5 with anim 6); exp-r28-z04-behind (Spike placed 1,000 behind it at load, no input, cookies held at
// 5) stayed in 1 to its end (902).
#define ZAKO_T04_STATE_TURN_ABOUT 6     // 127-184 and 367-424, x unchanged, anim 4; its facing vector read (4102, 0) through
                                        // the first and (-4102, 0) through the second, and was reversed on the first row
                                        // of the ZAKO_T04_STATE_ALERT that followed each (185, 425); the T-Rex with its
                                        // head on the right at 127 and toward the camera at 181

// Type 0x00, the pterodactyl of Dinosaur Valley (ZakoAI_Type00_* of bns.033000), round 28 in room 0x03, slot 6 (home
// (-3840, -6880, 5376), area radius 1408, read from RAM at load), no pad input, cookies held at 5, no camera hold, screenshots every 6 VSyncs
// in 2-8. exp-r28-z00-grab: Spike placed at it + (732, 208, -969) at load (at its home's x/z, 680 below its home's y, y growing downward; he dropped to y -5888):
// 2 -> 3 -> 4 -> 5 -> 7 -> 8 -> 1, then 1 to the record's end (1506). exp-r28-z00-home: Spike placed at it + (732,
// 3408, -969) at load; he stayed at y -3000 (2,438 or more below it at the bottom of each swoop) and his state at 0 throughout, and it ran
// 2 -> 3 -> 4 -> 5 -> 6 -> 1 three times (1 for 2 VSyncs each time), then 2 -> 3 -> 4 to its end (1206). Its record's zflags column reads a wrong address
// (not this zako's flags) and is not used.
#define ZAKO_T00_STATE_CIRCLE 1         // -grab 419-1506: its y from -7197 to -6393 at 899, then -6393 or -6394 to the end; and
                                        // from 900 to the end stayed 1,170-1,384 from its home in x/z while going 4.78
                                        // radians round it
#define ZAKO_T00_STATE_SWOOP_WINDUP 2   // -grab 3-58, -home 3-59, 312-367, 680-735, 1050-1105: unmoved, anim 2; then
                                        // ZAKO_T00_STATE_SWOOP. From the code entered when Spike is inside its area,
                                        // with his position stored as the target
#define ZAKO_T00_STATE_SWOOP 3          // -grab 59-98: down from y -6408 to -5484 toward where Spike stood (x/z 1,215 -> 243
                                        // from him)
#define ZAKO_T00_STATE_GRAB 4           // -grab 99-118: still at the bottom (y -5460); Spike's state read 0x2E from 101;
                                        // -home (Spike out of reach) 102-119, 442-489, 810-857, 1180 to the end
#define ZAKO_T00_STATE_RISE 5           // -grab 119-188: up from y -5460 to -7160 with Spike's state 0x2E throughout; the
                                        // pterodactyl high in the air with Spike hanging below it (145)
#define ZAKO_T00_STATE_MISSED 6         // -home only (no grab): at the top (y -7242, -7201, -7238), anim 3, 118 VSyncs each
                                        // time (192-309, 560-677, 930-1047), then ZAKO_T00_STATE_CIRCLE
#define ZAKO_T00_STATE_CARRY 7          // -grab 189-358: flew Spike to x -3778, z 1852 (from the code a fixed point), his z
                                        // from 5482 to 1672, his state 0x2E throughout; Spike hanging under it (247)
#define ZAKO_T00_STATE_RELEASE 8        // -grab 359-418: Spike's state 0x2E -> 0 at 361 and 0x24 from 371, his y from -7302
                                        // at 359 to -5177 at 418 (falling; y grows downward)

// Primitive Ocean's copy (bns.046800, room 0x16 slot 5) was run in round 30; see the round-30 note after
// ZAKO_T1D_STATE_SIDE_DASH.
// Type 0x1D in Primitive Beach (ZakoAI_Type1D_* of bns.044800),
// round 23 in room 0x14, slot 0, with Spike placed 200 from it at load, cookies held at 5, the Stun Club put in his hand
// by a RAM write
// and swung (right stick up) after placing him beside it facing it (experiments/runtime/evidence/exp-r23-z1d-club: a swing
// every 30 VSyncs; exp-r23-z1d-flip: one swing, then Spike placed 1,200 away when it first entered 4); camera held on it
// in 3-5. 1 and 2 are named by round 25 (ZAKO_T1D_STATE_SIDE_WALK / _SIDE_DASH, below).
#define ZAKO_T1D_STATE_FLIPPED 3        // the swing struck it with a flash (SE 0x67 from the code) and threw it onto its back
                                        // (46 VSyncs, ticks 49-94 in -z1d-flip)
#define ZAKO_T1D_STATE_ON_BACK 4        // lies on its back: to the end of -z1d-club (93-503) with Spike kept 200 away, 4 VSyncs
                                        // in -z1d-flip once he was 1,200 away (code: it stays while he is within 0x200)
#define ZAKO_T1D_STATE_RIGHT_ITSELF 5   // springs up, turns over in the air and lands on its feet (99-154), then walks again

// Round 24 (experiments/runtime/evidence/exp-r24-z*; one record row per VSync, screenshots every 4 VSyncs with the
// camera held on the enemy; cookies held at 5 and no pad input in every record; tick ranges below are VSyncs).
// Type 0x13 in Icicle Cave (ZakoAI_Type13_* of bns.050800), room 0x1E slot 5, Spike placed at it + (700, 0, 0) at
// load (exp-r24-z13-near): 2 -> 3 -> 4 -> 1. In the game a blue bird. Frozen Ocean's copy (bns.04B800) was run too, room
// 0x1D slot 9, Spike placed at it + (700, 0, 0) at load (exp-r24-z13fo-near): 1 (3-10) -> 2 (11-58, wings spread at
// 43) -> 3 (59-78, pointing down at 63 and 71; y from -1256 to -1033) -> 4 (79-360) -> 1 (from 361 to the end, 503).
// 5 (after a knock-back, code) was not reached in either. Round 26 (below) reached 5 in all three copies and ran
// Monkey Hot Springs' (bns.056000, whose state code reads the same).
#define ZAKO_T13_STATE_CIRCLE 1     // glides about (from 310 to the end, 603)
#define ZAKO_T13_STATE_WIND_UP 2    // hovers facing Spike with its wings spread (4-51)
#define ZAKO_T13_STATE_DIVE 3       // swoops down at him: y from -3528 to -2002 (52-105; y grows downward)
#define ZAKO_T13_STATE_RETURN 4     // flies back up, to y -3108 (106-309)
// Round 26 (one record row per VSync; cookies held at 5): Spike placed at it + (150, 120, 0) at load (beside it, 120
// below it, in the air), then twice, at VSyncs 20 and 30, re-placed at it + (150, 120, 0), turned to face it, with the
// Stun Club put in his hand by a RAM write and swung (right stick up for 4 VSyncs); camera held at it + (700, -300, 0)
// looking at it in 5 (from the chunk after 5 began), screenshots every 4 VSyncs in 5. exp-r26-z13ic-air2 (Icicle Cave,
// room 0x1E slot 5): a swing hit it at tick 36 (life 6 -> 2, in 2), 5 at 62-161, then 1 to the end (902), with Spike on
// the floor 2,200 below it (out of its 0x600 height range, code). exp-r26-z13fo-air (Frozen Ocean, room 0x1D slot 9):
// hit at 33 (life 6 -> 2, in 1), 5 at 59-158, then 2 (159-206) -> 3 (207-222, y -1464 to -1344) -> 4 (223-486) -> 1
// (from 487 to the end, 902). exp-r26-z13mh-air (Monkey Hot Springs, room 0x21 slot 5): hit at 38 (life 6 -> 2, in 2),
// 5 at 71-169, then 2 (170-223) -> 3 (224-255, y -4888 to -4327, ending 13 from Spike in x and 231 above him) -> 4 (256-452, back up to y
// -4680) -> 1 (453-894) -> 2 (from 895 to the end, 902); its names 1-4 come from these rows (no screenshots outside 5).
// exp-r26-z13ic-air (the first Icicle Cave run, swings every 10 VSyncs from 20 to the end): 5 from 62; a second hit at
// 78 took its life to 0 and the state stayed 5 to the end (702).
#define ZAKO_T13_STATE_AFTER_HIT 5  // entered as the knock-back of a hit ended (code: EndKnockback): hovers in place (x, y, z
                                    // unchanged in all three); in -z13ic-air2 its facing changed at 66 (code: it turns
                                    // toward Spike), its wings spread toward the camera (98, 158), drawn pink at 78; 100
                                    // VSyncs in Icicle Cave and Frozen Ocean, 99 in Monkey Hot Springs, then
                                    // ZAKO_T13_STATE_CIRCLE (Icicle Cave) or ZAKO_T13_STATE_WIND_UP (the other two)
// Type 0x12 in Icicle Cave only (ZakoAI_Type12_* of bns.050800), room 0x1F slot 4, Spike placed at it + (400, 0, 0) at
// load, where the screenshots show him on a wire fence (exp-r24-z12-near): 1 -> 3 -> 4 -> 5 -> 1, then 1 and 3 by
// turns every 4 VSyncs to the end. In the game a jellyfish. 2 from exp-r24-z12-far (the same slot, Spike placed at it +
// (3000, 0, 0) at load, screenshots every 2 VSyncs): 1 -> 2 -> 1 -> 2.
#define ZAKO_T12_STATE_HOVER 1      // floats near home (3-9; in -z12-far 3-106 and 139-286)
#define ZAKO_T12_STATE_SPARK 2      // -z12-far: its head drawn white at 121 and 125, thin blue-white zigzag lines about its
                                    // tentacles at 115-135 (107-138 and from 287 to the end, 303)
#define ZAKO_T12_STATE_CHASE 3      // drifts toward Spike (10-42)
#define ZAKO_T12_STATE_ZAP 4        // beside him with thin blue-white zigzag lines around it (43-105; screenshots 71, 103)
#define ZAKO_T12_STATE_REST 5       // floats near him with no lines at screenshot 151 (106-230)
// Type 0x38 in Frozen Ocean (ZakoAI_Type38_* of bns.04B800), room 0x1D slot 6, Spike placed at it + (700, 0, 0) at
// load (exp-r24-z38f-near): 2 -> 3 -> 4 -> 3 -> 5 -> 1. In the game a snowman with a bucket for a hat. Monkey Hot
// Springs' copy (bns.056000) was run too, room 0x21 slot 8, Spike placed at it + (700, 0, 0) at load
// (exp-r24-z38m-near): the same chain (2 3-74, 3 75-214, 4 215-277, 3 278-447, 5 448-495, 1 from 496 to the end, 603),
// a snowman again, Spike lying on the snow at 271 and 303, the bucket alone at 503-591. Icicle Cave's copy is in no
// slot of the room 0x1E-0x20 scenes and was not run. Ticks below are Frozen Ocean's.
#define ZAKO_T38_STATE_BURIED 1     // only the bucket and two blue hands on the snow (from 489 to the end, 603)
#define ZAKO_T38_STATE_RISE 2       // rises out of the snow into a snowman (3-72; bucket only at 23, standing at 63)
#define ZAKO_T38_STATE_HOP 3        // hops at Spike, in the air over its shadow at 111 (73-206, 269-440)
#define ZAKO_T38_STATE_RETREAT 4    // after reaching him: beside him at 231, Spike lying on the snow at 263 (207-268)
#define ZAKO_T38_STATE_SINK 5       // shrinks back into the snow, bucket only at 471 (441-488)
// Type 0x4E in Jungle River (ZakoAI_Type4E_* of bns.037800, the tree with two leaf-ball parts of type 0x50), room 0x07
// slot 0 (exp-r24-z4e-wake): Spike placed at it + (0, -64, 700) at load and its monkeySignal written 1 once at load, as
// round 4's setup, in place of a monkey entering its node; screenshots every 6 VSyncs with the camera held on it, to
// the record's end (tick 907). 1 -> 2 -> 3 -> 4 -> 8 -> 4 -> 8. 5, 6, 7 and 9 (part hits, defeat, code) were not
// reached there; round 26 reached them (below). ZakoAI_Type50_* act on the parent's state (code), so they use the same
// names.
#define ZAKO_T4E_STATE_DORMANT 1    // at load, until the signal (code); left 1 VSync after the write
#define ZAKO_T4E_STATE_WAKE 2       // 4-120: its anim 0 plays, the leaf balls still up by the canopy (43, 103)
#define ZAKO_T4E_STATE_PRE_BLOW 3   // 121-142: a leaf ball lowered in front of the trunk (127)
#define ZAKO_T4E_STATE_BLOW 4       // 143-250 and 627-802: Spike's distance from it grew from 700 to 1360 (pushed away)
#define ZAKO_T4E_STATE_PART_ATTACK 8 // 251-626 and from 803: the leaf balls swing forward (403) and one lies low by the
                                     // roots (565)
// Round 26 (exp-r26-z4e-hits, room 0x07 slot 0, one record row per VSync): Spike placed at it + (0, -64, 400) at load and
// its monkeySignal written 1 once at load (as round 24); from VSync 140 every 10 VSyncs Spike re-placed at it + (0, -64,
// 400), turned to face it, with the Stun Club put in his hand by a RAM write and swung (right stick up for 4 VSyncs); no
// life poke, no write to the part-hit word; cookies held at 5; camera held at it + (0, -1200, 2500) looking at it in 5,
// 6, 7 and 9 (from the chunk after each began), screenshots every 4 VSyncs there. Every part and trunk hit came from the
// swings (D_80143160_type4EPartHits recorded: 1 at 154, 3 at 184, 2 at 496, ...). 1 -> 2 -> 3 -> 4 -> 5 -> 9 -> 7 -> 4
// -> 5 -> 4 -> 5 -> 9 -> 7 -> 4 -> 5 -> 4 -> 5 -> 9 -> 6.
#define ZAKO_T4E_STATE_PART_HIT 5   // entered 2 VSyncs after a leaf ball was hit (part-hit word 1 at 154, state 5 at 156; 2
                                    // at 496, 5 at 498): 156-227, 498-605, 626-697, 968-1075, 1096-1167; one leaf ball
                                    // low in front of the trunk (559); after one part's hit back to ZAKO_T4E_STATE_BLOW,
                                    // after both (part-hit word 3) ZAKO_T4E_STATE_TRUNK_HITTABLE
#define ZAKO_T4E_STATE_TRUNK_HITTABLE 9 // after both leaf balls were hit: 228-349, 698-819, 1168-1275; both leaf balls held
                                        // out at its sides (241), the trunk drawn red (301); its life fell by 4 at each
                                        // trunk hit (36 -> 24 in 228-349), in no other state (code: CheckHit runs only here)
#define ZAKO_T4E_STATE_SWING 7      // when 9's count ran out (code): 350-467 (anim 11) and 820-937 (anim 10); a leaf ball
                                    // raised at its side, the trunk red (373), then both leaf balls low in front of the
                                    // trunk (421); then ZAKO_T4E_STATE_BLOW
#define ZAKO_T4E_STATE_DEFEATED 6   // from 1276, the third trunk hit of the last 9 (life 4 -> 0), to the end (1505): the
                                    // trunk red with dust about it and no leaf balls (1301), then its eyes closed, no leaf
                                    // balls (1501)

// Type 0x1E (the Trick Castle boss, the axe knight of room 0x30; ZakoAI_Type1E_* of bns.062800 only), round 23. Three
// re-runs of round 4's setups (experiments/runtime/evidence/exp-r23-z1e-fight, -z1e-slam, -z1e-defeat; each record's
// spec lists every RAM write and hold): from room 0x2D the room-change request was written to reach room 0x30, progress
// byte 1 written 2 (boss not beaten), Spike held at (0, -1536, 1760) at the boss's Update entry, the search radius
// written 3072 at CheckAppear so the boss wakes at once, the camera held at a wide view from behind Spike, cookies held
// at 5; screenshots every 10 VSyncs. -z1e-slam also zeroed the boss's contact and hit result each frame so its touch on
// Spike never counted; -z1e-defeat held Spike at (0, -1700, 1760) at CheckAppear instead and wrote life 0 and the damage
// bit at StartWindUp's entry (no camera hold there).
// 1 -> 11 -> 10 -> 7 -> 3 -> 2 -> 8 -> 2 -> 7 -> 3 -> 8 ... in -z1e-fight. 9 was not reached there; round 26 below.
#define ZAKO_T1E_STATE_DORMANT 1        // nothing of it in the arena (round 4's exp-l-S1-boss-beaten: progress byte 1 written
                                        // 5, Spike held at (0, -1700, 1760) at CheckAppear with the search radius written
                                        // 3072; 1 from room 0x30's first row, tick 248, to the end, 660); in -z1e-fight it
                                        // was already 11 on room 0x30's first row
#define ZAKO_T1E_STATE_APPEAR 11        // lightning from above strikes the floor ahead of Spike (248-368; screenshots 300-360)
#define ZAKO_T1E_STATE_GROW_IN 10       // a flash on the floor, then a rainbow column that takes the knight's shape (369-432)
#define ZAKO_T1E_STATE_WIND_UP 7        // first inside a blue-white column (screenshots 440-460), then stands with its axe
                                        // raised (470-519); the later ones began with anim 0, the walk
                                        // (1108-1141), then anim 6 (StartWindUp_80140088 is the only setter, code)
#define ZAKO_T1E_STATE_POWER_UP 3       // lightning from the ceiling onto it, its body flickering and sparks on the axe
                                        // (520-731; the power timer 239 from tick 522, code: D_80145D24)
#define ZAKO_T1E_STATE_CHASE 2          // walks at Spike: z 2035 -> 1760 from tick 868 to 916 (Spike held at z 1760)
#define ZAKO_T1E_STATE_TOUCHED_SPIKE 8  // entered at ticks 750, 1234 and 1718, each the VSync Spike was knocked down
                                        // (player state 0x1D); the power timer cut to 30, then 0; 118 VSyncs (750-867)
#define ZAKO_T1E_STATE_AXE_SWING 5      // -z1e-slam: when the power timer ran out (tick 1210) it swung its axe in wide arcs
                                        // around itself, overhead and down to the floor, until tick 1407
#define ZAKO_T1E_STATE_DEFEATED 4       // -z1e-defeat (life written 0): from tick 435 it sank down in clouds of dust and was
                                        // gone; the room's boss event started at tick 563 (roomActState 4)
// Round 26 (exp-r26-z1e-flinch): -z1e-defeat's setup without its life write. Its spec lists every write and hold: from
// room 0x2D progress byte 1 written 2 and the room-change request written (three words at 801542BC-801542D0) to reach
// room 0x30, Spike placed at (576, -8192, 6592) at load, Spike held at (0, -1700, 1760) and the search radius written
// 3072 at each CheckAppear entry, cookies held at 5; the left stick held up for 90 VSyncs (pad input); no camera hold;
// a screenshot at ticks 120, 210, 300 and then every 10 VSyncs. At each StartWindUp entry only flags byte 2 was
// written 0x31 (bit 20, the damage bit OnDamage reads; code), with its life left at 20.
#define ZAKO_T1E_STATE_TOOK_DAMAGE 9    // entered the VSync after each write (OnDamage's life != 0 branch, code): 434-478,
                                        // then ZAKO_T1E_STATE_WIND_UP for 2 VSyncs and 9 again (45 VSyncs the first time,
                                        // 46 each later time; the last, from 865, cut off by the end, 900); it stood in place (x 0, z 2560) with anim 1: inside the blue-white
                                        // column (450, 460), then standing with its axe (470, 490, 500, 520)

// Round 25 (experiments/runtime/evidence/exp-r25-z*; one record row per VSync, the game updates every second VSync;
// cookies held at 5 in every record; tick ranges below are VSyncs).
// Type 0x19 in The Great Wall only (ZakoAI_Type19_* of bns.05D800), room 0x2C slot 4 (exp-r25-z19gw-sig2): Spike where
// the scene has him (13,073 from it), no pad input, its monkeySignal written 1 once at load in place of a monkey
// entering its node, camera held on it in 2-4 (from the chunk after each state began), screenshots every 20 VSyncs
// there and at each state change. 1 -> 2 -> 3 -> 4 -> 1. Its other copies (Icicle Cave, Jungle River, Primitive Beach,
// Specter's Factory, Specter Land) were not run there; round 26 ran them (below the defines).
#define ZAKO_T19_STATE_IDLE 1       // a red patterned top over its ring (screenshot 647; from 642 to the end, 1402); until
                                    // the signal (from the code)
#define ZAKO_T19_STATE_OPENING 2    // 4-21; from the code its anim 1 plays and collision goes on. Not on camera: its one
                                    // screenshot (7) was taken before the hold began
#define ZAKO_T19_STATE_LIGHT 3      // the ring open with nothing above it (27), then white light above it (47-587,
                                    // e.g. 107, 407), none again at 607; 22-623 (a 300-frame count from the code)
#define ZAKO_T19_STATE_CLOSING 4    // the ring open, no light (627); 624-641, then ZAKO_T19_STATE_IDLE
// Round 26: the five other copies (ZakoAI_Type19_Update of Icicle Cave bns.050800, Jungle River bns.037800, Primitive
// Beach bns.044800, Specter's Factory rooms 0x38-0x3A and Specter Land rooms 0x4E-0x55; their state code reads the same
// as The Great Wall's), each with round 25's setup: Spike where the scene has him, no pad input, its monkeySignal written
// 1 once at load, camera held at it + (0, -700, -1600) in 2-4 (from the chunk after each state began; the hold also
// covers the 20-VSync chunk in which it went back to 1), screenshots every 20 VSyncs there. exp-r26-z19jr-sig (room 0x0A
// slot 0), -z19ic-sig (room 0x1F slot 3), -z19sf-sig (room 0x38 slot 1), -z19sl-sig (room 0x4F slot 0): 2 at 4-21, 3 at
// 22-623, 4 at 624-641, 1 from 642 to the end (752); -z19pb-sig (room 0x15 slot 0, already 2 on its first row): 2 at
// 3-20, 3 at 21-622, 4 at 623-640, 1 from 641 to the end (752). In all five the screenshots show the ring open (27; a
// few faint white streaks above it in Primitive Beach's), white light above it (107), the ring open with no light (627)
// and the red patterned top (647).
// Type 0x28 in Raining Lake only (ZakoAI_Type28_* of bns.030000), room 0x02 slot 1 (exp-r25-z28rl-near): Spike placed at
// it + (800, 0, 0) at load, no pad input, camera held on it in 3, 4 and 6, screenshots every 4 VSyncs there. In the game
// a green plant. 1 -> 3 -> 4 -> 6 -> 1. Its copies in Dinosaur Valley, Primitive Ocean and Dexter's Island were not run
// there; round 26 ran Dexter's Island's (below the defines).
#define ZAKO_T28_STATE_HIDDEN 1     // a dark spot with a small sprout (419); 3-263, and from 416 to the end (904) once its
                                    // shot had knocked Spike away
#define ZAKO_T28_STATE_EMERGE 3     // grows out of the ground (291), then a larger plant (323); 264-339
#define ZAKO_T28_STATE_FIRE 4       // a line of green puffs from it toward Spike (391; at 395, after 6
                                    // began, the puffs are still in the air); 340-393
#define ZAKO_T28_STATE_SINK 6       // shrinks into the ground inside a white flash (403, 415); 394-415, entered the VSync its
                                    // shot hit Spike (its contact kind 6 at 393, player state 0x1D at 394)
// Round 26: Dexter's Island's copy (bns.06B800, whose state code reads the same as Raining Lake's; code: 4 ends after
// its third shot or a hit), the Time Attack scene of room 0x18 (the saved scene round 23 captured there) slot 2
// (exp-r26-z28di-near): Spike placed at it + (800, 0, 0) at load, no pad input, cookies held at 5, camera held at it + (0, -600, -1400) in 3, 4 and 6
// (from the chunk after each began), screenshots every 4 VSyncs there. 1 (3-86) -> 3 (87-162) -> 4 (163-322) -> 6
// (323-344) -> 1 (345-466) -> 3 -> 4 -> 6 -> 1 -> 3 (from 847 to the end, 907). In 3 a white flash at its spot (95), a
// green plant (131), facing right (151); in 4 a line of grey puffs from its mouth toward the right (219), Spike never hit
// (player state 0 throughout); in 6 a white flash (331), then a small sprout in the ground (343). Here 6 followed 4
// with no hit. Dinosaur Valley's and Primitive Ocean's copies were not run.
// Type 0x67 in Dark Ruins only (ZakoAI_Type67_* of bns.03E000, the splitting enemy; a 0x67 splits into 0x68s and a 0x68
// into 0x69s, from the code), room 0x0D slot 0. exp-r25-z67dr-touch: Spike placed at it + (500, 0, 0) at load, no pad
// input, camera held on it in 3, screenshots every 4 VSyncs there. exp-r25-z67dr-club: Spike placed at it + (300, 0, 0)
// at load, then 8 times from VSync 60, every 30 VSyncs, re-placed at it + (300, 0, 0) facing it with the Stun Club put
// in his hand by a RAM write and swung (right stick up), camera held on it in 2 and 3. In the game a purple blob. Urban
// City's copy (room 0x36 slot 0): round 26 saw it only in 1, wandering; its contact read kind 1 (Spike's body) at times, but
// Spike's player state stayed 0 (exp-r26-z67uc-touch, -z67uc-near: Spike placed 500 / 150 from it at load, cookies held
// at 5, no pad input, a camera hold set for 3, never entered), so its values stay numbers.
#define ZAKO_T67_STATE_CHASE 1      // -z67dr-touch 3-171: 500 from Spike at load, 220 at 171
#define ZAKO_T67_STATE_SPLIT_HOP 2  // -z67dr-club 126-211: after the third swing its life read 20 (a 0x68's, from the code)
                                    // and it bounced (y -4134 to -4584 and back, several times), a pink blob at 151 and
                                    // 171; then ZAKO_T67_STATE_CHASE
#define ZAKO_T67_STATE_RUN_AWAY 3   // -z67dr-touch 172-293 and 488-609, each entered the VSync Spike was knocked down
                                    // (player state 0x1D); it moved away from him, about 360 in 172-220 (then
                                    // still to 293) and about 890 in 488-609, while he was knocked back too
                                    // (207 -> 1,145 and 204 -> 1,677 apart)
// Type 0x1D in Primitive Beach (bns.044800), room 0x14 slot 0, 3,000 VSyncs (exp-r25-z1d-long: Spike where the scene
// has him, no pad input, no camera hold). Each VSync step in which it moved was compared with its dir (the facing
// vector, from the code): in both states every such step went sideways (build/round13/crab.py).
#define ZAKO_T1D_STATE_SIDE_WALK 1  // 1,686 VSyncs: all 425 moving steps within 10 degrees of 90 to its dir, 35 per game
                                    // update, with stops
#define ZAKO_T1D_STATE_SIDE_DASH 2  // 1,313 VSyncs: 219 of 236 moving steps within 10 degrees of 90 to its dir, 70 per
                                    // update at first (twice the walk), then still while its turnLeft counts down
// Round 30: Primitive Ocean's copy (ZakoAI_Type1D_* of bns.046800, the same code), room 0x16 slot 5, holds the same
// five names. exp-r30-z1dpo-long (Spike where the scene has him, 6,645 or more from it in x/z, no pad input, no camera
// hold, cookies held at 5; rows 3-3002): 1 on 2,047 rows, 2 on 953; every VSync step it moved in 1 (555) and 287 of 315
// in 2 went within 10 degrees of 90 to its dir (build/round13/crab.py); in 1 each moving step was 17-21 (328 steps) or
// 34-43 (227), in 2 up to 71.
// exp-r30-z1dpo-flip (Spike placed at it + (200, 0, 0) at load, the Stun Club put in his hand by a RAM write, swings
// due from VSync 30 every 30 VSyncs but none made, as the run stops swinging once it has entered 3; Spike placed at it + (1200, 0, 0) when it first entered 4 (first on row 61); cookies held at 5; camera held at it
// + (900, -700, 0) for the whole run): its contact read kind 6 on rows 10-11 and Spike's state 0x2F on 11 (0x30 from
// 13), and it entered 3 on row 11 with no swing (from the code ZakoAI_Type1D_EnterHitState_8013E3A0 runs both when its
// own hit sphere lands and when it is hit); 3 at 11-56 (46 VSyncs, lying beside Spike in the screenshots at 12, 36 and
// 56), 4 at 57-60, 5 at 61-116 (56; in the air in the screenshot at 84), 1 from 117. 6 stays a number (only tested,
// never set, from the code).
// Type 0x26 in Icicle Cave (bns.050800), room 0x1E slot 0 (exp-r25-z26ic-far: Spike where the scene has him, 2,991 from
// it, no pad input, camera held on it in 2 and 8, screenshots every 2 VSyncs there). Monkey Hot Springs' copy was not
// run for this value in round 25.
// Round 26: Monkey Hot Springs' copy (bns.056000, ZakoAI_Type26_Update_8013FAEC), room 0x21 slot 0 (exp-r26-z26mh-far):
// Spike placed at it + (3000, 0, 0) at load (he dropped to y -1024, 4,096 below it, by tick 86), no pad input, cookies
// held at 5, camera held at it + (0, -600, -1300) in 2 and 8 (from the chunk after each began), screenshots every 2
// VSyncs there: 2 at 3-157 (already 2 on the first row), 330-487 and 660-817, each followed by ZAKO_T26_STATE_BURROW
// with no shot fired; standing out of the stone floor (380, 420, 460, 739, 815; its recorded facing vector did not change within a run). 8 was not reached
// (and cannot be, from the code: R0).
#define ZAKO_T26_STATE_LOOK_AROUND 2 // standing out of the ground, facing the camera (340), then turned one way (420) and
                                     // the other (460); 3-133, 306-463 and 636-793, each followed by
                                     // ZAKO_T26_STATE_BURROW with no shot fired

// Round 29. Type 0x20 and its type-0x1A segments, the spinning stack of Dark Ruins (ZakoAI_Type20_* / ZakoAI_Type1A_*
// of bns.03E000; the 0x1A handler also fills table slot 0x2B, from the code, and no saved scene has a 0x2B), room 0x0E:
// the 0x20 in slot 0, its four segments in slots 5-8 (segment numbers 0-3, bottom to top). Cookies held at 5, camera
// held at the 0x20 + (1200, -700, 0) looking at it for the whole run in both records (in a run without the hold,
// whose record was not kept, the 0x20 stayed in 1 for 1,500 VSyncs with Spike 200 from it; from the code its offscreen
// flag makes Zako_IsPlayerOutOfRange_8005656C report him out of range), no pad input but the swings. exp-r29-z20dr-near: Spike placed at the
// 0x20 + (220, 0, 0) at load. exp-r29-z20dr-club: the same placement, then from VSync 100 every 30 VSyncs Spike re-placed
// at the lowest segment whose life was not 0 + (220, 170, 0) (on the floor), turned to face it, and the Stun Club (put
// in his hand by a RAM write) swung with the right stick up for 4 VSyncs; every segment took 4 life per hit (12 -> 8
// -> 4 -> 0), the hits at 113, 175, 353 (slot 5), 507, 687, 809 (slot 6), 895, 1045, 1107 (slot 7), 1193, 1343, 1493
// (slot 8). Both records: 1 at 3-4, 2 at 5-66, 3 from 67, the 0x20 and all four segments on the same rows.
#define ZAKO_T20_STATE_WAIT 1           // 3-4; from the code until Spike is within 0x300 of it in x/z and 0x600 in y
#define ZAKO_T20_STATE_STARTING 2       // 5-66 (62 VSyncs); the segments' headings unchanged (3072) in -near
#define ZAKO_T20_STATE_SPIN 3           // from 67; in -near the segments' headings changed from 69 by 34 every second
                                        // VSync, segments 0 and 2 one way and 1 and 3 the other (3072 -> 1422 / 626 at 405)
#define ZAKO_T20_STATE_STACK_HIT 4      // -club 115-154, 177-216, 509-548, 689-728, 897-936, 1047-1086, 1195-1234,
                                        // 1345-1384 (40 VSyncs each): after each hit that left the segment some life
#define ZAKO_T20_STATE_STACK_KNOCKOUT 5 // -club 355-400, 811-856, 1109-1154 (46 VSyncs each), after each hit that took a
                                        // segment's life to 0: the segments above it dropped 280 (seg. 1 y -3650 ->
                                        // -3370 in 355-400; y grows downward); 1495-1654 (160 VSyncs) after the last, then
                                        // ZAKO_T20_STATE_SPIN to the end (2402) with no segment left (the room signals
                                        // are from the code)
#define ZAKO_T1A_STATE_WAIT 1           // 3-4, as the 0x20
#define ZAKO_T1A_STATE_STARTING 2       // 5-66, as the 0x20
#define ZAKO_T1A_STATE_SPIN 3           // from 67, heading turning (above); back to 3 with the 0x20 after each hit
#define ZAKO_T1A_STATE_STACK_HIT 4      // every live segment, not only the one hit: -club 113-154, 175-216 (all four after
                                        // hits on slot 5), then 507-548, 687-728 (slots 6-8), 895-936, 1045-1086 (7-8),
                                        // 1193-1234, 1343-1384 (8), 42 VSyncs each
#define ZAKO_T1A_STATE_STACK_KNOCKOUT 5 // every live segment from the row of a hit that took one to 0 (353, 809, 1107,
                                        // 1493): the segments above it back to ZAKO_T1A_STATE_SPIN after 48 VSyncs
                                        // (353-400, 809-856, 1107-1154), the knocked-out one in 5 to the end

// Type 0x1F of Dark Ruins (ZakoAI_Type1F_* of bns.03E000), room 0x0E slot 1 (at (-1280, -2048, -6400) at load), cookies held
// at 5, camera held at it + (900, -700, 0) for the whole run, no pad input. exp-r29-z1fdr-path: Spike placed at it +
// (0, 0, -400) at load (on its path). exp-r29-z1fdr-near: Spike placed at it + (300, 0, 0) at load; he fell through the
// floor there (his y from -2048 to 16384), so that record shows its run with nobody to hit.
#define ZAKO_T1F_STATE_WAIT 1           // -path 3-4, then from 292 to the end (902) with Spike 695 from it in x/z (its
                                        // searchRadius read 512 at load); -near 3-4, 277-1202
#define ZAKO_T1F_STATE_RUN 2            // anim 1, along z only (x and y unchanged): -near 5-26, z -6400 -> -6906 (its
                                        // path end, from the code); -path 5-16, z -6400 -> -6654, ended by
                                        // ZAKO_T1F_STATE_HIT_SPIKE
#define ZAKO_T1F_STATE_HIT_SPIKE 3      // -path only, 17-75 (59 VSyncs): anim 2, unmoved at z -6704; Spike's state 0x1D on
                                        // its first row (from the code entered when its hit sphere lands)
#define ZAKO_T1F_STATE_RETURN 4         // anim 1, back along z (at -6400 on the next row): -path 76-127, -near 27-112
#define ZAKO_T1F_STATE_PAUSE 5          // at -6400: -path 128-291 (anim 1 to 171, anim 0 from 172), -near 113-276 (anim 1
                                        // to 156, anim 0 from 157), 164 VSyncs each, 120 of them on anim 0

// Type 0x06 of TV Tower (ZakoAI_Type06_* of bns.082800), room 0x41 slot 0 (exp-r29-z06tv-near): Spike where the scene
// has him at load (1,732 from it in 3-D on the first row), placed at it + (300, 420, 0) at VSync 700 (on the floor, 516
// from it in 3-D), cookies held at 5, camera held at it + (1000, -800, 0) for the whole run, no pad input. Its y read
// -4516 on every row. Headings are from its facing vector (dir).
#define ZAKO_T06_STATE_PATROL 1         // moving: 60-95 (655 in x/z), 320-393 (1,037), 612-665 (1,020); after each shot
                                        // 772-889, 960-1141, 1212-1333 (58, 52, 63 in x/z), 1404 to the end (1405)
#define ZAKO_T06_STATE_STOP 2           // x/z and heading unchanged: 96-177 and 394-475 (82 VSyncs each); 666-703 (38),
                                        // 890-891, 1142-1143 and 1334-1335 (2 each) ended by ZAKO_T06_STATE_ALERT
#define ZAKO_T06_STATE_ALERT 3          // 704-765 (Spike's new position first on row 703), 892-953,
                                        // 1144-1205, 1336-1397, 62 VSyncs each, unmoved; its heading turned onto the
                                        // direction to Spike (0 and 4 degrees at 765 and 953, both on it)
#define ZAKO_T06_STATE_TURN 4           // 178-191 and 476-515, unmoved: heading 180 -> -132 and 90 -> -118 degrees, each
                                        // 12 degrees from the direction to Spike at its end
#define ZAKO_T06_STATE_SWEEP 5          // 3-50 (already 5 on the first row), 192-283 and 516-607 (92 each), unmoved; in the
                                        // last two its heading swung 90 degrees each way from where it began and back to it
#define ZAKO_T06_STATE_TURN_ON 6        // 51-59, 284-319, 608-611, unmoved, heading changed by -32, -136 and +8 degrees,
                                        // then ZAKO_T06_STATE_PATROL
#define ZAKO_T06_STATE_SHOT_FIRED 7     // 766-771, 954-959, 1206-1211, 1398-1403 (6 each), 79-80 in x/z; its contact read
                                        // kind 6 on the last row and Spike's state 0x1D from the next, the first row of
                                        // ZAKO_T06_STATE_PATROL (the shot itself is from the code)

// Type 0x6F of Specter Land, placed form only (ZakoAI_Type6F_UpdatePlaced_8013E214 and ZakoAI_Type6F_Die_8013DF40 of
// bns.09C000; room 0x4C's spawned form was not run), room 0x4B slot 8 (at (-1536, -1600, 6784) at load): Spike placed at it +
// (600, 0, 0) at load, cookies held at 5, camera held at it + (1200, -800, 0) for the whole run. exp-r29-z6fsl-near: no
// pad input; 1 at 3-5, 2 at 6-83 and 3 at 84-101 unmoved (2, 3 and 5 stay numbers), then 4, then 1. exp-r29-z6fsl-club:
// the same, then from VSync 110 every 20 VSyncs, Spike left where he was and turned to face it, the Stun Club (put in
// his hand by a RAM write) swung with the right stick up for 4 VSyncs.
#define ZAKO_T6F_STATE_WAIT 1           // -near 3-5, and from 584 to the end (904) back where it was at load, Spike 603 from
                                        // it in 3-D
#define ZAKO_T6F_STATE_CIRCLE 4         // -near 102-583 (482 VSyncs): round Spike 2.58 times (16.21 radians in x/z), 457
                                        // to 747 from him in 3-D, y -1600 to -1832; Spike's state read 0x1D at 220 (the
                                        // record does not show what struck him)
#define ZAKO_T6F_STATE_HIT 6            // -club from 128 to the end (702): its contact read kind 0xB (hit by an attack) at
                                        // 127; anim 1, unmoved, frame 40 to 60 and then unchanged, still in 6 at the
                                        // record's end. From the code also entered when its own hit sphere lands

// Round 30. One record row per VSync; a RAM write or placement made at VSync T is first seen on row T + 3.
// Type 0x52 of Jungle River (ZakoAI_Type52_* of bns.037800; a catfish in the screenshots), room 0x08 slot 0, at
// (2624, -1280, -6208) on the first row, home (320, -1152, -5696) and searchRadius 1920
// (exp-r30-probe-homes: the scene loaded, read after 2 VSyncs). exp-r30-z52jr-ahead:
// Spike placed at (320, -2176, -5696) at VSync 10 (on its home in x/z; he swam: player state 0x46), at it + (-1342,
// -600, 801) at VSync 150 (on its muzzle point, 1,560 ahead of it from the code; 0 from that point in x/z on row 153) and at
// (-1536, -2176, -9728) at VSync 1100 (4,439 from its home in x/z); cookies held at 5; camera held at it + (1500, -1000,
// 0) for the whole run; no pad input. exp-r30-z52jr-near (the same without the VSync-150 placement and with the last
// at VSync 800): it stayed in 3 from 89 to 802 with Spike 289 from it in x/z.
#define ZAKO_T52_STATE_WAIT 1           // 3-12 (Spike far) and 1321 to the end (1602), at (2624, -6208)
#define ZAKO_T52_STATE_CHARGE 2         // 13-88, from the row Spike was on its home: 2,088 in x/z along its facing (dir
                                        // unchanged), to (568, -5844), then unmoved there to 1102
#define ZAKO_T52_STATE_TURN_TO_SPIKE 3  // 89-152 (64), 277-398, 523-644, 769-890 (122 each), 1015-1102 (88, ended by
                                        // ZAKO_T52_STATE_RETURN), unmoved;
                                        // on row 149 its dir pointed at Spike; the first ended on the row he was first on
                                        // its muzzle point (153); its countdown read 60 on row 277
#define ZAKO_T52_STATE_ZAP_WINDUP 4     // 153-184, 399-430, 645-676, 891-922 (32 each), anim 2, no lightning in the
                                        // screenshot at 168
#define ZAKO_T52_STATE_ZAP 5            // 185-248, 431-494, 677-740 (64 each), 923-987 (65), anim 1: blue-white lightning
                                        // at its head in the screenshots at 200 and 228; in each its contact read kind 6
                                        // (its attack reached a body) on two rows (188-189, 434-435, 680-681, 926-927) and
                                        // Spike's state read 0x4C (PLAYER_STATE_SWIM_HURT) from the next row for 28 VSyncs
                                        // (189-216, 435-462, 681-708, 927-954), then 0x47 for 2 and 0x46 again (cookies
                                        // held at 5); in the first his z went from -5043 to -4481 by 276
#define ZAKO_T52_STATE_ZAP_END 6        // 249-276, 495-522, 741-768 (28 each), 988-1014 (27), anim 3, then
                                        // ZAKO_T52_STATE_TURN_TO_SPIKE; lightning still at its head in the screenshot at 260
#define ZAKO_T52_STATE_RETURN 7         // 1103-1320, from the row Spike was 4,439 from its home: from (568, -5844) back to
                                        // (2623, -6208), then ZAKO_T52_STATE_WAIT at (2624, -6208)

// Type 0x71 of Dexter's Island (ZakoAI_Type71_* of bns.06B800; a column with a six-sided top in the screenshots), scene
// r23-ta-room1B slot 1, y -4596 on the first row, x/z (0, 4352) on every row. exp-r30-z71di-club: Spike placed at it
// + (180, 0, 0) at load (in the air; he fell to y -2560); D_80143898_childrenCleared written 1 at VSyncs
// 300, 1100 and 1900; while its state read 4, every 44 VSyncs from VSync 0 Spike re-placed at its attach point 0 + (180,
// 100, 0), turned to face it, the Stun Club (put in his hand by a RAM write) swung with the right stick up for 4
// VSyncs; cookies held at 5; camera held at it + (1500, -1000, 0) for the whole run. 5 on the first row (from the code
// it leaves 1 once Spike is within 0x800 of it; he was placed 180 from it), so 1 is not in the record and stays a
// number. The type-0x70 children were not recorded.
#define ZAKO_T71_STATE_RISE 5           // 3-92 and 767-856 (90 each): y -4596 -> -6576, -6596 on the next row (2000 up;
                                        // y grows downward)
#define ZAKO_T71_STATE_WAIT_RAISED 2    // 93-302 and 857-1102 at y -6596, D_80143898_childrenCleared reading 0 from its
                                        // first row; left on the row the RAM write of 1 was first seen (303, 1103). What
                                        // sets it in play (its four type-0x70 children all knocked away) is from the code
#define ZAKO_T71_STATE_DROP 3           // 303-456 and 1103-1256 (154 each): y -6596 -> -4658, -4596 on the next row
#define ZAKO_T71_STATE_LOWERED 4        // 457-766 (310) and 1257-1424 at y -4596, the only state with swings: life 24 ->
                                        // 20, 16, 12, 8 on rows 501, 589, 721, 765 and 8 -> 4 on 1337, each 10 rows after
                                        // a swing began (the swings at 667, 1283 and 1371 took none); the first ended 310
                                        // VSyncs after it began, two rows after its life read 8 (then ZAKO_T71_STATE_RISE;
                                        // from the code its 150-update countdown ran out), the second on the row its life
                                        // read 0 (4 -> 0 on 1425, 10 rows after the swing at 1415)
#define ZAKO_T71_STATE_DEFEATED 6       // 1425 to the end (2402), life 0: y -4596 -> -6666 (1515-1516), then -6596 from
                                        // 1517 to the end;
                                        // the screenshots show it risen, not broken up. The wreck model and the
                                        // Mechanism_Signal_8005B8A0(13, 0, 0) sent each update are from the code

// Type 0x29 of Dexter's Island (ZakoAI_Type29_* of bns.06B800; a sea turtle in the screenshots), room 0x18 slot 1, at
// (6400, -964, 1280) on the first row; its y read -964 on every row. exp-r30-z29di-ride: D_800E78A2_zakoGenTrigger
// written 1 at VSync 20; Spike placed at it + (0, -400, 0) when it first entered 3 (first on row 732); cookies held at
// 5; camera held at it + (1800, -1200, 0) for the whole run; no pad input. Rows 3-1643 (the run stopped there on an
// emulator error, table overflow).
#define ZAKO_T29_STATE_WAIT_TRIGGER 1   // 3-23, unmoved; left on the row after the RAM write was first seen (the trigger
                                        // read 1 from 23, 2 from 24). What sets the trigger in play is from the code (Zako_TriggerGenerator)
#define ZAKO_T29_STATE_TO_STOP 2        // 24-724: along its path, path index 0 -> 1 (142) -> 2 (302) -> 3 (725), 6,129 in
                                        // x/z, to (256, 1216)
#define ZAKO_T29_STATE_WAIT_RIDER 3     // 725-747 at (256, 1216): Spike, placed 400 above it, fell (player state 0x24 from
                                        // 736) to y -1166 at 747, 188 above its root y (the screenshot at 739 shows him in
                                        // the air above its shell)
#define ZAKO_T29_STATE_BOARDED 4        // 748-815 (68), unmoved, Spike on it (his x/z its own, his y 170-189 above its root
                                        // y; on its shell in the screenshot at 763)
#define ZAKO_T29_STATE_CARRY 5          // 816 to the record's end (1643): along its path, path index 3 -> 4 (1047) -> 5
                                        // (1204) -> 6 (1282) -> 7 (1398), 12,314 in x/z, with Spike within 54 of it in x/z
                                        // throughout (on its shell in the screenshots at 899, 1203 and 1603)

// Zako.monkeySignal values (Zako_SignalBySpawn_80052CC0's second argument), code-proof: each value has one sender, and the name
// says only who sent it (monkey.c; senders in verified.tsv); what the enemy does with it is per type.
#define ZAKO_SIGNAL_MONKEY_ENTER_NODE 1 // Monkey_EnterNode_80040DB0, at a node with flag 0x4000
#define ZAKO_SIGNAL_MONKEY_IN_PLACE 3   // MonkeyAct_InPlace_8003DC9C, at a node with flag 0x10000
#define ZAKO_SIGNAL_MONKEY_RESTORE 4    // Monkeys_RestoreStates_80033318, at a node with flag 0x400

// Zako.drops, code-proof: Zako_DropItems_8005218C drops nothing for 0x63 (verified.tsv codeproof); Zako_InitSlot's default.
// Other values are rows of D_800AF3E0_zakoDropTables and stay numbers.
#define ZAKO_DROPS_NONE 0x63

#endif
