#ifndef ROOM56BOSS_H
#define ROOM56BOSS_H

// Specter Land room 0x56 (AMUSEF9): the two-phase boss, stage overlay bns.0B0000
// (boss hook 3, SpecterLand_Room56Boss_Init / _CameraHook / _Update). These types
// are only valid inside that overlay: every global here is overlay-local BSS.
// Evidence: docs/specter-land.md ("Room 0x56: the two-phase boss").

// {first, last} frame of one animation; the anim tables that
// SpecterLand_Room56Boss_BindPartModel_8013D000 writes out are arrays of these.
typedef struct Room56BossAnimRange {
    u16 start;              // 0x0 first frame (SetAnim jumps here, the loop wraps back here)
    u16 end;                // 0x2 last frame
} Room56BossAnimRange;

// One body part: D_80144460_bossParts[7] (0x98 bytes each; D_801444F8_bossParts1 = &[1])
// and the phase-2 body D_80144978_phase2Body (model 7: the whole armless boss, head, torso and pedestal;
// halving its scale shrinks all of it in the running game). The core's hit box (the chest orb)
// D_80144A10_coreBox (StartPhase2) uses the same layout. The first 0x60 bytes are
// the object header shared with the player (include/player.h); the names match player.h
// except 0x48 (hitWord), which player.h names attack.
// Part 0 is the body, parts 3 and 4 are the arms.
typedef struct Room56BossPart {
    s32 model;              // 0x00 model header
    u8 pad04[0xC];          // 0x04 same bytes as the model slots SkinnedModel.bones/colours/prims
                            //      (SpecterLand_Room56Boss_BindPartModel_8013D000,
                            //      SpecterLand_Room56Boss_DrawPart_8013D1FC get this object as its model)
    u8 *verts;              // 0x10 vertex array (UpdatePart / DrawPhase2Body transform single vertices of it into base / tip)
    MATRIX *boneMats;       // 0x14 matrix per bone
    u8 pad18[0xC];          // 0x18 same bytes as the model slot SkinnedModel.anim
                            //      (SpecterLand_Room56Boss_BindPartModel_8013D000 gets this object as its model)
    s32 posX;               // 0x24 position (also the start of the collision shape)
    s32 posY;               // 0x28
    s32 posZ;               // 0x2C
    u8 pad30[0x14];         // 0x30 the shared object layout's CollisionShape slots (moveX .. dir); no access in retail
                            //      or the prototype
    s16 radius;             // 0x44 collision radius (0x258 body parts, 0x200 core)
    s16 height;             // 0x46 collision height (0x384)
    s16 hitWord;             // 0x48 set to 0 at Init / StartPhase2; not read in this overlay
    s16 collFlags;          // 0x4A collision flags (-0x4000)
    u8 pad4C[4];            // 0x4C same bytes as CollisionShape.life (Collision_Set_80071EA4 gets the shape at posX);
                            //      CollisionOwner.collNode (Collision_Set_80071EA4 gets it as the shape's owner)
    u32 contact;            // 0x50 bits 28-31 kind of object touching (0xB = hit by an attack, see collision.h), low 12 bits collider index
    u8 pad54[8];            // 0x54 the shared object layout's CollisionShape slots (unk30/floorObj); no access in
                            //      retail or the prototype
    u16 animFrame;          // 0x5C D_80144BE8_bossCtl.animFrame every frame; 2 while falling
    u16 pad5E;              // 0x5E the shared object layout's SkinnedModel slot (animId); no access in retail or the
                            //      prototype
    SVECTOR dir;            // 0x60 facing ((0, 0, -0x1000) at Init); spun while the part falls
    u8 pad68[0xC];          // 0x68 no access in retail or the prototype
    SVECTOR base;           // 0x74 arm base / effect point, from a vertex of the posed model
    SVECTOR tip;            // 0x7C arm tip point (the tip hit box D_80144888_armTipBoxes follows it)
    Room56BossAnimRange *animTable; // 0x84 written by BindPartModel; part 0's (D_801444E4_bodyAnimTable) drives the body
    s32 unk88;              // 0x88 0 at Init
    u8 attach;              // 0x8C 1 attached, 2 detached and falling (DetachPart), 0 landed
    u8 unk8D;               // 0x8D 0 at Init
    u8 hp;                  // 0x8E hits left: arms 2, core 3, the only parts that lose hp (the others start at 6, never decremented); the slow blink at hp 2 skips the arms (maxHp 2), so the arms blink only at 1 and the core at 2 and 1
    u8 maxHp;               // 0x8F starting hits
    s16 velX;               // 0x90 fall velocity (DetachPart), velY gains 0xB per frame
    s16 velY;               // 0x92
    s16 velZ;               // 0x94
    u16 fallFrames;         // 0x96 frames since DetachPart
} Room56BossPart;

// Hit box on an arm tip: D_80144888_armTipBoxes[2], 0x78 bytes (one per arm,
// collision type 5). The header matches Room56BossPart's up to contact.
typedef struct Room56BossTipBox {
    u8 pad00[0x24];         // 0x00 the shared object layout's SkinnedModel slots (model .. rootTrans); no access in
                            //      retail or the prototype
    s32 posX;               // 0x24 position = the arm's tip (+0x50 in y), refreshed while the arm has hits left
    s32 posY;               // 0x28
    s32 posZ;               // 0x2C
    u8 pad30[0x14];         // 0x30 the shared object layout's CollisionShape slots (moveX .. dir); no access in retail
                            //      or the prototype
    s16 radius;             // 0x44 0x62
    s16 height;             // 0x46 0xA0
    s16 hitWord;             // 0x48 0
    s16 collFlags;          // 0x4A -0x4000
    u8 pad4C[4];            // 0x4C same bytes as CollisionShape.life (Collision_Set_80071EA4 gets the shape at posX);
                            //      CollisionOwner.collNode (Collision_Set_80071EA4 gets it as the shape's owner)
    u32 contact;            // 0x50 bits 28-31 kind touching (0xB = hit by an attack), low 12 bits collider index
    u8 pad54[0x1C];         // 0x54 the shared object layout's CollisionShape slots (unk30/floorObj); no access in
                            //      retail or the prototype
    SVECTOR stump;          // 0x70 shoulder point ((+-0x180, -0x3334, 0x10B8)): sparks and zaps there once the arm is gone
} Room56BossTipBox;

// The two drones (model 8): D_80144AA8_drones[2], 0xA0 bytes each.
// Same 0x60-byte object header as Room56BossPart.
typedef struct Room56BossDrone {
    s32 model;              // 0x00 model header
    u8 pad04[0xC];          // 0x04 same bytes as the model slots SkinnedModel.bones/colours/prims
                            //      (SpecterLand_Room56Boss_BindPartModel_8013D000,
                            //      SpecterLand_Room56Boss_DrawPart_8013D1FC get this object as its model)
    u8 *verts;              // 0x10
    MATRIX *boneMats;       // 0x14
    u8 pad18[0xC];          // 0x18 same bytes as the model slot SkinnedModel.anim
                            //      (SpecterLand_Room56Boss_BindPartModel_8013D000 gets this object as its model)
    s32 posX;               // 0x24 position
    s32 posY;               // 0x28
    s32 posZ;               // 0x2C
    u8 pad30[0x2C];         // 0x30 the shared object layout's CollisionShape slots (moveX .. floorObj); no access in
                            //      retail or the prototype
    u16 animFrame;          // 0x5C
    u16 pad5E;              // 0x5E the shared object layout's SkinnedModel slot (animId); no access in retail or the
                            //      prototype
    SVECTOR dir;            // 0x60 facing
    u8 pad68[0xC];          // 0x68 no access in retail or the prototype
    SVECTOR base;           // 0x74 position as shorts (beam source for FireBeam, ExplodeDrones effect point)
    SVECTOR tip;            // 0x7C muzzle: position + dir / 64
    SVECTOR cur;            // 0x84 position as shorts at the start of the frame (zap target)
    Room56BossAnimRange *anims;  // 0x8C anim table written by BindPartModel
    u16 animIdx;            // 0x90 current animation (SetDroneAnim)
    u8 state;               // 0x92 0 hidden, 1 appearing (DronesAppear), 2 materialising, 3 hovering near home, 4 attack (DronesAttack), 5 charging, 6 beam fired
    u8 culled;              // 0x93 SpecterLand_Room56Boss_DrawPart_8013D1FC result, nonzero = not drawn; DronesAttack sets 1 and state 4 waits for 0
    SVECTOR vel;            // 0x94 hover drift; .pad (0x9A) is the home x the drone is pulled back to
    u16 timer;              // 0x9C frames in the state
} Room56BossDrone;

// The boss controller: D_80144BE8_bossCtl, 0x30 bytes. Absolute aliases of
// its fields: D_80144BEE_animBusy (animPlaying), D_80144BF4_bossState (state),
// D_80144BF7_bossPhase (phase), D_80144BF8_stateTimer (timer), D_80144BFA_frameCount (frameCount),
// D_80144C0C_paletteFlash (paletteFlash).
typedef struct Room56BossCtl {
    u16 anim;               // 0x00 current body animation (SetAnim)
    u16 unk2;               // 0x02 no access in retail or the prototype
    u16 animFrame;          // 0x04 copied into every part's animFrame
    u8 animPlaying;         // 0x06 1 on SetAnim, 0 once the frame reaches the anim's end (states wait on it)
    u8 animHold;            // 0x07 1: stop on the last frame instead of looping
    Room56BossAnimRange *animTable; // 0x08 the body's, then the phase-2 body's
    u8 state;               // 0x0C phase 1: 0 idle (picks the attack), 1 intro, 2 drone attack, 3 slam, 4 beams, 6 mortar charge, 7 launch, 8 recover, 10/11 arm exposed, 12 arm hit, 13/14 body explodes; phase 2 has its own (5 core open, 7 core hit, 8-10 death)
    u8 hitTimer;            // 0x0D no hits count while > 0 (phase 1: 0xC blocked / 0x1E real; phase 2: 0x1E blocked / 0x3C real)
    u8 dormant;             // 0x0E 1 from Init until SpecterLand_Room56Boss_StartFight clears it (caller: Mechanism_Room56BossEventUpdate_80145684 in bns.0B7000, room 0x56's mechanism overlay); the camera hook is off meanwhile
    u8 phase;               // 0x0F ROOM56_BOSS_PHASE_FIRST seven-part body, _SECOND phase-2 body (StartPhase2)
    s16 timer;              // 0x10 state timer
    u16 frameCount;         // 0x12 +1 per frame, drives the blinks
    s8 recoil;               // 0x14 body recoil offset: subtracted from every part's z (recoilAxis 0) or y (1), eases back to 0
    s8 recoilVel;            // 0x15 added to recoil on each part update (UpdatePart / DrawPhase2Body), then +8
    u8 recoilAxis;           // 0x16 0 z (beam recoil), 1 y (mortar launch)
    u8 arm;                 // 0x17 active arm, 0 or 1 (SelectArm; part 3 + arm)
    Room56BossPart *armPart;     // 0x18 &D_80144460_bossParts[3 + arm]
    u8 flashTimer;          // 0x1C tint flash frames (9-16)
    u8 flashKind;           // 0x1D tint kind: 0 boss beam fired (white-ish on parts, reddish on the phase-2 body), 1 mortar-charge zaps (blue)
    u8 lastAttack;          // 0x1E previous attack k (0 beams, 1 mortars, 2 slam, 3 drones); never picked twice in a row
    u8 itemDropped;         // 0x1F set when a drone beam or a mortar drops an item (DropItem); only the mortar drop checks it, so mortars drop at most one per attack
    u8 phase2BodyGone;            // 0x20 phase-2 death: the phase-2 body is no longer drawn
    u8 beamsLeft;           // 0x21 UpdatePhase2: set to 2 (core hp < 2) or 1 as an attack starts; each state-2 pass
                            //      fires one beam (SpecterLand_Room56Boss_FireBeam_8013E81C) then decrements it: nonzero = charge again, 0 = state 3
    u16 screenFlash;        // 0x22 phase-2 death screen flash, 0xDC down by 4
    u16 paletteFlash;       // 0x24 fast palette cycle frames (SetPaletteFlash)
    u16 knockTimer;         // 0x26 frames of Spike's knockback left (KnockbackPlayer: 0x14, 4 in phase 2)
    s16 knockX;             // 0x28 knockback step added to Spike's x, * 7 / 8 per frame
    s16 knockY;             // 0x2A 0
    s16 knockZ;             // 0x2C knockback step added to Spike's z
} Room56BossCtl;

// A beam: D_801452E0_beams[4], 0x2C bytes (FireBeam takes the first free slot).
// Starts with the hit-sphere emitter layout SpecterLand_Room56Boss_AddHitSphere_8013D33C
// takes (shape pointer, then an s16 position).
typedef struct Room56BossBeam {
    void *shape;            // 0x00 collision shape from AddHitSphere (its contact at +0x2C ends the beam on an attack hit)
    SVECTOR pos;            // 0x04 head, moves by vel
    SVECTOR tail;           // 0x0C tail: the muzzle while charging, then follows the head
    u8 state;               // 0x14 ROOM56_BEAM_* (3: reached the floor, flight 0x20, or shape contact type 6;
                            //      fades out)
    u8 kind;                // 0x15 0 boss (arm or core), 1 drone: picks the rings, effects, sounds and width
    s8 width;               // 0x16 strip width
    u16 timer;              // 0x18 charge time (0x40, * 3 / 4 per frame), then the fade frames
    u16 flight;             // 0x1A frames in flight (at most 0x20)
    SVECTOR *from;          // 0x1C shooter's base (Room56BossPart / Room56BossDrone base): vel points from it to the muzzle
    SVECTOR *muzzle;        // 0x20 shooter's tip
    SVECTOR vel;            // 0x24 (muzzle - from) normalised / 24
} Room56BossBeam;

// A mortar shell: D_80145390_mortars[8], 0x14 bytes (LaunchMortar from the arm tip).
// Same emitter start as Room56BossBeam.
typedef struct Room56BossMortar {
    void *shape;            // 0x00 collision shape from AddHitSphere
    s16 x;                  // 0x04 position
    s16 y;                  // 0x06
    s16 z;                  // 0x08
    u8 state;               // 0x0A ROOM56_MORTAR_* (3: the hit sphere stays for timer 0x28 frames)
    s16 vx;                 // 0x0C velocity
    s16 vy;                 // 0x0E
    s16 vz;                 // 0x10
    u16 timer;              // 0x12
} Room56BossMortar;

// One lightning zap: D_801451D8_zaps[16], 0x10 bytes; D_801452D8_nextZap is the ring index.
typedef struct Room56BossZap {
    SVECTOR from;           // 0x0 start point (SpawnZap copies it as 8 bytes)
    SVECTOR *to;            // 0x8 end point
    u8 count;               // 0xC strip points left: 7 at spawn, -1 per frame
    u8 unkD;                // 0xD 1 at spawn
    u16 seed;               // 0xE jitter seed
} Room56BossZap;

// A charge spark: D_80144FD8_chargeSparks[32], 0x10 bytes, spawned around a
// point and drawn in toward it.
typedef struct Room56BossSpark {
    s16 x;                  // 0x0
    s16 y;                  // 0x2
    s16 z;                  // 0x4
    u8 life;                // 0x6 6 at spawn, 0 = free
    u8 delay;               // 0x7 0-3 frames before it moves
    s16 vx;                 // 0x8 (centre - start) / 6
    s16 vy;                 // 0xA
    s16 vz;                 // 0xC
    s16 padE;               // 0x0E no access in retail or the prototype
} Room56BossSpark;

// A shard: D_80144C18_shards[80], 0xC bytes (SpawnShardBurst fills all 80).
typedef struct Room56BossShard {
    s16 x;                  // 0x0
    s16 y;                  // 0x2
    s16 z;                  // 0x4
    s16 vy;                 // 0x6
    s8 vx;                  // 0x8
    s8 vz;                  // 0x9
    u8 life;                // 0xA 0x28-0x47 at spawn, 0 = free
} Room56BossShard;

// One of the three phase-2 floor sections: D_80145430_floorSections[3], 0xC bytes
// (0 centre, 1 left, 2 right. BreakFloorAt cuts at x < -0x3E8 / x > 0x3E8; FloorSectionAt uses a
// diagonal test: 2 if x > 0 and z - 0x1000 > -x, 1 if x < 0 and x < z - 0x1000).
// Each state change is sent to the room mechanisms with Mechanism_Signal_8005B8A0(9, section + 1, value).
typedef struct Room56BossFloorSection {
    s16 x;                  // 0x0 centre (RestoreFloor)
    s16 y;                  // 0x2
    s16 z;                  // 0x4
    s16 pad6;               // 0x06 no access in retail or the prototype
    u8 state;               // 0x8 ROOM56_FLOOR_* (2 and 3 blink, from the code)
    u8 blink;               // 0x9 frames of state 2 (0x32) or 3 (0x1E)
    u8 brokenTimer;         // 0xA frames of state 0 (0xB4)
} Room56BossFloorSection;

// A falling floor piece: D_80145458_floorPieces[12], 0x2C bytes; pieces 6-11
// belong to section 0, 0-2 to section 1, 3-5 to section 2.
typedef struct Room56BossFloorPiece {
    struct RoomModel *model; // 0x00 &D_800B4E24_roomModels[D_801443A4_floorPieceModels[i]]
    s16 pos[3];             // 0x04
    u8 active;              // 0x0A
    s16 vel[3];             // 0x0C y gains 8 per frame
    s16 pad12;              // 0x12 no access in retail or the prototype
    s16 rot[3];             // 0x14
    s16 pad1A;              // 0x1A no access in retail or the prototype
    s16 rotVel[3];          // 0x1C
    s16 pad22;              // 0x22 no access in retail or the prototype
    s16 home[4];            // 0x24 start position (InitFloorPieces copies 8 bytes from D_801443B0_floorPieceHomes)
} Room56BossFloorPiece;

// Room56BossDrone.state. Seen in game: DronesAppear, then 1 -> 2 -> 3 and the drones hover at the room sides;
// DronesAttack, then 4 -> 5 -> 6 with a beam aimed at Spike. Code-proof: 1 is set only by
// SpecterLand_Room56Boss_DronesAppear_8013F930 and 4 only by DronesAttack_8013F964, 5 spawns zaps for 0x50 frames and
// leaves through FireBeam into 6, which returns to 3. 0 and 2 seen in a fight started by hand (StartFight called
// directly, Spike freed from the scene's leave-stage mode by RAM writes and placed by hand, cookies held at 5 by hand,
// the camera held by hand, no input): both drones 0 for the first 98 rows, nothing drawn at their two places low in
// front of the boss; 1 for 19 VSyncs with blue-white sparks and lines there; 2 for 62 VSyncs, two large white flashes
// and then two dark round shapes forming there (seen in game); then 3. Spike was hurt late in that run (player state
// 0x1D, then 0x1E and 0x1F to the record's end) while the drones were in 6; what hit him was not told apart.
#define ROOM56_DRONE_STATE_HIDDEN 0
#define ROOM56_DRONE_STATE_APPEAR 1
#define ROOM56_DRONE_STATE_MATERIALISE 2
#define ROOM56_DRONE_STATE_HOVER 3
#define ROOM56_DRONE_STATE_ATTACK 4
#define ROOM56_DRONE_STATE_CHARGE 5
#define ROOM56_DRONE_STATE_FIRED 6

// Room56BossCtl.state in phase 1 only (phase 2 reuses the numbers; these names are applied in the phase-1 functions and
// the phase-1 half of the camera hook). Seen in game, with the fight started by hand: 0 the body stands still between
// attacks; 4 an arm fires pink beams down at the floor; 10 that arm then stays lowered with a ring at its tip; 6 an arm
// is raised with blue-green zaps round its tip; 7 white shots fly up off it, and the green-ringed landing marks of the
// mortars follow. 1 and 2 (both a flash ring at the body), 3, 8 and 11: below. Hitting the lowered arm's tip with the
// Stun Club: 12 a blast at the struck arm tip, hp 2 -> 1, then back to 0; with both arms set to hp 1 by hand (the hp
// the first hits leave) the last hit drops the arm, 13 the armless body stands with sparks at both shoulder stumps
// while the arm lands, 14 the body's outer pieces fly off in a blast, then phase 2 starts.
#define ROOM56_BOSS_STATE_IDLE 0
#define ROOM56_BOSS_STATE_BEAMS 4
#define ROOM56_BOSS_STATE_MORTAR_CHARGE 6
#define ROOM56_BOSS_STATE_MORTAR_LAUNCH 7
#define ROOM56_BOSS_STATE_ARM_DOWN 0xA
#define ROOM56_BOSS_STATE_ARM_HIT 0xC
#define ROOM56_BOSS_STATE_ARMS_GONE 0xD
#define ROOM56_BOSS_STATE_BODY_BREAKS 0xE
// The other phase-1 states, seen in RAM in one fight started by hand (StartFight called directly 40 VSyncs after the
// load; Spike freed from the scene's leave-stage mode by RAM writes and placed by hand at (0, -12288, 2560), cookies
// held at 5, the camera held, no input; the game updates every second VSync): START from StartFight for 138 VSyncs, the
// drones' state leaving 0 on the update its timer reached 50 (from the code:
// SpecterLand_Room56Boss_DronesAppear_8013F930 there), then IDLE when its animation ends; DRONE_ATTACK for 138 VSyncs,
// the drones' state moving on on the update its timer reached 30 (from the code: _DronesAttack_8013F964); SLAM for 160
// and 161 VSyncs, both arms raised high, then brought down to the floor and a red ring spreading over it (seen in game;
// from the code the slam lands at timer 45, with a large camera shake); MORTAR_RECOVER for 72 and 87 VSyncs after
// MORTAR_LAUNCH, the raised arm brought back down to the body's side (seen in game); ARM_RAISE for 58 VSyncs after
// ARM_DOWN, the arm low with its tip glowing green at the start and back at the body's side by the end (seen in game),
// then IDLE (from the code its arm still takes the real hit, as in ARM_DOWN). Spike was hurt five times in the run
// (PLAYER_STATE_HURT, then 0x1E-0x21; in SLAM twice) and read 0x80 for 61 VSyncs with no input before the last hurt;
// what hit him or set 0x80 was not told apart; no defeat.
#define ROOM56_BOSS_STATE_START 1
#define ROOM56_BOSS_STATE_DRONE_ATTACK 2
#define ROOM56_BOSS_STATE_SLAM 3
#define ROOM56_BOSS_STATE_MORTAR_RECOVER 8
#define ROOM56_BOSS_STATE_ARM_RAISE 0xB

// Room56BossCtl.state in phase 2 (SpecterLand_Room56Boss_UpdatePhase2_80142C40 and the phase-2 half of the camera hook
// only). Seen in game: 2 the body flashes pink and a beam strikes the floor section Spike stands on; 5 the chest hatch
// is open and the white core shows; 7 a Stun Club hit on the open core: the body flashes red in a ring blast, hp 3 -> 2;
// from hp 1 (set by hand) the last hit gives 8 blasts over the body while the drones explode, 9 a white screen flash and the body
// gone, 10 the empty room, where the update returns at once. 0, 1, 3, 4 and 6: below.
#define ROOM56_BOSS_P2_STATE_BEAM 2
#define ROOM56_BOSS_P2_STATE_CORE_OPEN 5
#define ROOM56_BOSS_P2_STATE_CORE_HIT 7
#define ROOM56_BOSS_P2_STATE_EXPLODING 8
#define ROOM56_BOSS_P2_STATE_BODY_GONE 9
#define ROOM56_BOSS_P2_STATE_DEFEATED 0xA
// The other phase-2 states, seen in RAM in a scene saved in phase 2 of a fight started by hand (Spike freed from the
// leave-stage mode by RAM writes and placed by hand at (0, -12288, 2560), cookies held at 5, the camera held on the
// body, no input; the game updates every second VSync), two attack cycles (the second cut in CORE_OPEN): IDLE while the
// timer counts down (240 VSyncs after CORE_CLOSING), then CHARGE for 98 VSyncs, the timer counting down from 64, with a
// pink glow over the body's head in the shots, then BEAM; PAUSE for 60 VSyncs after the last beam; CORE_OPENING for 38
// VSyncs, the round port in the chest dark on its first rows and the white core in it on its last (seen in game), then
// CORE_OPEN (300 VSyncs); CORE_CLOSING for 78 VSyncs, the white core in the port on its first rows and a dark disc over
// it by its end (seen in game), then IDLE. From the code: CHARGE draws a shrinking sphere at the body's tip and, at its
// animation's end, aims at Spike's floor section if intact (else IDLE); CORE_OPENING and CORE_CLOSING wait for their
// animations (7 and 6), and CORE_CLOSING also follows CORE_HIT. Spike fell twice, each time about 80 VSyncs after a
// boss beam ended (PLAYER_STATE_FALL for 2 VSyncs, then 0x4D and 0x2B by turns: for 498 VSyncs the first time, to the
// record's end the second; the floor sections were not recorded and what made him fall was not told apart); no
// PLAYER_STATE_HURT; no defeat.
#define ROOM56_BOSS_P2_STATE_IDLE 0
#define ROOM56_BOSS_P2_STATE_CHARGE 1
#define ROOM56_BOSS_P2_STATE_PAUSE 3
#define ROOM56_BOSS_P2_STATE_CORE_OPENING 4
#define ROOM56_BOSS_P2_STATE_CORE_CLOSING 6

// Room56BossCtl.phase, which body runs, seen across the change in a fight started by hand: Spike freed from the
// scene's leave-stage mode and placed by RAM writes, StartFight called once, both arms' hp written 2 -> 1 by hand, the
// Stun Club put in his hand by a RAM write, and Spike placed by hand 200 in front of the lowered arm's tip with his
// facing written for the swings (14); the camera held and cookies held at 5 by hand; no defeat; Spike never hurt.
#define ROOM56_BOSS_PHASE_FIRST 0  // 2,043 VSyncs: the wide body with a red shape at each side (the arms, from the
                                   // code) until that arm's last hit (seen in game), then states 13 and 14 with both
                                   // arms gone
#define ROOM56_BOSS_PHASE_SECOND 1 // from the row after ROOM56_BOSS_STATE_BODY_BREAKS' last (state 0 and the phase-2
                                   // body's hp 3 on the same row): a narrower grey-and-red figure on the pedestal
                                   // (seen in game); 361 VSyncs (cut)


// Room56BossBeam.state and Room56BossMortar.state, seen in phase 1 of the fight with the fight started by hand
// (SpecterLand_Room56Boss_StartFight_80140A20 called once), Spike freed from the scene's leave-stage mode and placed on
// the arena floor by RAM writes, cookies held at 5 by hand, the camera held on the boss by hand, no input; the record
// ends with the fight running, no defeat. Spike was knocked down (PLAYER_STATE_HURT) once; what hit him was not told
// apart. Later he went into player state 0x80 and then 0x81 with no input, the second to the record's end; what set
// them was not told apart. In the shots pink glows at the arms' hands and pink beams down to the floor while beams read
// 1-3, a white-blue column of light above a raised arm while mortars read 1, and green-white rings and puffs on the
// floor while they read 2 and 3; which shape was which slot or value was not told apart. The beam values were run by
// the boss's arms (26 whole runs) and twice by the drones (their beams go through the same function, from the code).
#define ROOM56_BEAM_FREE 0     // (seen in RAM)
#define ROOM56_BEAM_CHARGING 1 // 24-30 VSyncs (seen in RAM)
#define ROOM56_BEAM_FLYING 2   // 10-26 VSyncs (seen in RAM)
#define ROOM56_BEAM_ENDED 3    // 12-26 VSyncs with its head at the floor height on every row, then ROOM56_BEAM_FREE
                               // (seen in RAM); from the code it ended at the floor, after 0x20 updates or on a contact
#define ROOM56_MORTAR_FREE 0    // (seen in RAM)
#define ROOM56_MORTAR_RISING 1  // 51-71 VSyncs, its y falling on every row of slots 0-3 (it went up; y grows downward;
                                // seen in RAM)
#define ROOM56_MORTAR_FALLING 2 // 115-137 VSyncs coming back down (seen in RAM); from the code at a random spot
#define ROOM56_MORTAR_LANDED 3  // 81-93 VSyncs, at the floor height in slots 0-3 (the y of slots 4-5 not recorded),
                                // then ROOM56_MORTAR_FREE (seen in RAM)

// Room56BossFloorSection.state, seen in phase 2 from a scene saved in phase 2 of a fight started by hand in an earlier
// record (StartFight not called), Spike freed and placed on the centre section by RAM writes, cookies held at 5 by
// hand, the camera held on the boss by hand, no input; the record ends with the fight running, no defeat. Only the
// centre section (0) changed; sections 1 and 2 read ROOM56_FLOOR_INTACT on every row. Each time it broke Spike, on
// it, fell (PLAYER_STATE_FALL), then went 0x4D and PLAYER_STATE_LAUNCHED in turn, thrown up as high as 1,469 above the
// floor's height (seen in RAM): four times after the first break, twice after the second (the last cut by the
// record's end); what threw him up was not told apart.
#define ROOM56_FLOOR_BROKEN 0    // 360 VSyncs (seen in RAM): a red swirl where the grating was (seen in game); from the
                                 // code its floor pieces drop
#define ROOM56_FLOOR_INTACT 1    // the red grating (seen in game)
#define ROOM56_FLOOR_BREAKING 2  // 98 VSyncs (both times), from the row the body's beam ended on it (seen in RAM): the
                                 // grating gone, a red swirl in its place (seen in game); from the code it blinks
#define ROOM56_FLOOR_RESTORING 3 // 60 VSyncs, then ROOM56_FLOOR_INTACT (seen in RAM): the red swirl still in its shots
                                 // and in the first one after it, the grating back in the next, 22 VSyncs after its
                                 // last row (seen in game); from the code it blinks

#endif
