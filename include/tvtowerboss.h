#ifndef TVTOWERBOSS_H
#define TVTOWERBOSS_H

// TV Tower room 0x44 (BUILDC2): the flying boss, stage overlay bns.08A800
// (boss hook 1, TVTower_Boss_Init / _Camera / _Update). These types are
// only valid inside that overlay: every global here is overlay-local BSS.
// Evidence: docs/tv-tower.md ("The boss").

// {first, last} frame of one animation; TVTower_BindActorModel_8013D1F0
// points an actor's anim table at an array of these.
typedef struct TVBossAnimRange {
    u16 start;              // 0x0 first frame (SetActorAnim jumps here)
    u16 end;                // 0x2 last frame
} TVBossAnimRange;

// D_80143D70_bossActors[2], 0xC4 bytes each: [0] is the boss (zakoData type
// 0xC8), [1] its ground shadow (drawn at y -0x1080, scaled by the boss's height).
// The first 0x60 bytes are the object header shared with the player
// (include/player.h); the names match include/room56boss.h's Room56BossPart.
typedef struct TVBossActor {
    s32 model;              // 0x00 model header
    u8 pad04[0x10];         // 0x04 same bytes as the model slots SkinnedModel.bones/colours/prims/verts
                            //      (TVTower_BindActorModel_8013D1F0, Model_ProjectVerts_80016A80 get this object as its
                            //      model)
    MATRIX *boneMats;       // 0x14 matrix per bone (DrawActorModel)
    void *animData;         // 0x18 written by BindActorModel: the data after the anim table
    u8 pad1C[8];            // 0x1C the shared object layout's SkinnedModel slot (rootTrans); no access in retail or the
                            //      prototype
    s32 posX;               // 0x24 position (also the start of the collision shape)
    s32 posY;               // 0x28
    s32 posZ;               // 0x2C
    u8 pad30[0x14];         // 0x30 the shared object layout's CollisionShape slots (moveX .. dir); no access in retail
                            //      or the prototype
    s16 radius;             // 0x44 collision radius (0x4E2)
    s16 height;             // 0x46 collision height (0x300)
    s16 hitWord;             // 0x48 attack word (1)
    s16 collFlags;          // 0x4A collision flags (-0x7EFE)
    u8 pad4C[4];            // 0x4C same bytes as CollisionShape.life (Collision_Set_80071EA4 gets the shape at posX);
                            //      CollisionOwner.collNode (Collision_Set_80071EA4 gets it as the shape's owner)
    u32 contact;            // 0x50 bits 28-31 kind of object touching (0xB = hit by an attack shape), low 12 bits collider index
    u8 pad54[8];            // 0x54 the shared object layout's CollisionShape slots (unk30/floorObj); no access in
                            //      retail or the prototype
    u16 animFrame;          // 0x5C current frame
    u16 pad5E;              // 0x5E the shared object layout's SkinnedModel slot (animId); no access in retail or the
                            //      prototype
    SVECTOR dir;            // 0x60 facing ((0x1000, 0, 0) at Init); .vy = sin(pitch)
    u8 pad68[8];            // 0x68 no access in retail or the prototype
    u8 unk70;               // 0x70 never read or stored by name: the word test (word & 0xFF00FF00) != 0x900 (state 9 with turning 0 skips the turn) masks this byte out
    u8 state;               // 0x71 TVBOSS_STATE_*; docs/tv-tower.md "States" (0 landed ... 23 exploding)
    u8 divePoint;           // 0x72 index into D_80143AC4_divePoints picked for the dive (state 9 -> 10)
    u8 turning;             // 0x73 1 while still turning toward lookAt; cleared once dir is within 2 * turnRate of it
    TVBossAnimRange *anims; // 0x74 anim table written by BindActorModel
    u16 animIdx;            // 0x78 current animation (SetActorAnim)
    u8 pad7A;               // 0x7A no access in retail or the prototype
    u8 missiles;            // 0x7B missiles left in the volley (3 at a time, one every 4 frames: LaunchMissile)
    s32 orbitAngle;         // 0x7C state 9 orbit angle around (0, 0x400) (0x400 at takeoff)
    s32 orbitStep;          // 0x80 +-0x16 per frame
    s32 orbitRadius;        // 0x84 eases toward 0x578
    SVECTOR target;         // 0x88 point StepToTarget / NearTarget move toward
    SVECTOR lookAt;         // 0x90 point it turns to face; .vy is the height it pitches toward
    SVECTOR prevDir;        // 0x98 last frame's dir (the roll follows the turn direction)
    s32 pitch;              // 0xA0 nose pitch angle (dir.vy = sin(pitch))
    s32 roll;               // 0xA4 bank angle (clamped to +-0xE4); DrawActorModel rotates the boss by it
    s32 turnRate;           // 0xA8 turn angle per frame (4 .. 0x44)
    u8 padAC;               // 0xAC no access in retail or the prototype
    u8 dead;                // 0xAD 1 at the end of the explosion: Update returns at once
    u8 hitCooldown;         // 0xAE no hits while > 0 (0x18 after a damaging hit, 0xC after a hit that did no damage: anim not 1/3/6/8, or hitter kind 0xD/0xF)
    u8 hp;                  // 0xAF 6 at Init; Draw blinks it red at 2 and below
    u16 effectC8Frames;         // 0xB0 frames left of effect 0xC8 spawned either side of the boss (0x7530 = until cleared)
    u16 timer;              // 0xB2 state timer
    s16 velX;               // 0xB4 knock-back velocity (state 20)
    s16 velY;               // 0xB6 vertical speed (rise, dive, fall)
    s16 velZ;               // 0xB8
    u8 hidden;              // 0xBA 1 once it blows up: Draw skips it
    u8 animPlaying;         // 0xBB 1 on SetActorAnim, 0 once the frame passes the anim's end
    s32 frameCount;         // 0xBC +1 per frame, drives the blinks and the missile timing
    s32 spinOrTint;              // 0xC0 state 22 spin speed (0x38, sign flips per bounce), then the state 23 screen tint level (0xA0 counting down)
} TVBossActor;

// The boss controller: D_80143EF8_bossCtl, 0xE bytes. Its last two bytes are
// also referenced on their own as D_80143F04_waitingFlag (waiting) and
// D_80143F05_itemDropped (itemDropped).
typedef struct TVBossCtl {
    s16 pushAmp;            // 0x0 Spike's push-back speed (PushBack: moveZ = -pushAmp, * 3 / 4 per frame)
    u8 pushTime;            // 0x2 push-back frames left (10)
    u8 camKickTime;         // 0x3 camera shift frames left (the camera hook; 0xF from StartGroundWaves)
    s16 camKick;            // 0x4 camera shift (Camera_AddShift z), +0x18 per frame
    u8 attack;              // 0x6 attack after the charge-up: 0 drones, 1 ground waves (random)
    u8 charges;             // 0x7 charge-ups left while landed (2 on landing)
    s16 timer;              // 0x8 landed-state timer
    s16 chargeDelay;        // 0xA frames from the charge-up to the attack (0x1E)
    u8 waiting;             // 0xC 1 from Init until the room mechanism calls TVTower_Boss_Start (= D_80143F04_waitingFlag)
    u8 itemDropped;         // 0xD set once a missile or drone has dropped an item this attack (= D_80143F05_itemDropped; StartTakeoff clears it)
} TVBossCtl;

// The bomb: D_80144598_bomb[1], 0x84 bytes (DropBomb at the bottom of the dive, y -0x1258; UpdateBomb
// bounces it and explodes it). Model 3; same object header as TVBossActor.
typedef struct TVBossBomb {
    s32 model;              // 0x00 model header
    u8 pad04[0x20];         // 0x04 same bytes as the model slots SkinnedModel.anim/boneMats/bones/colours/prims/verts
                            //      (TVTower_BindActorModel_8013D1F0, TVTower_DrawActorModel_8013E9C8 get this object as
                            //      its model)
    s32 posX;               // 0x24 position
    s32 posY;               // 0x28
    s32 posZ;               // 0x2C
    u8 pad30[0x2C];         // 0x30 the shared object layout's CollisionShape slots (moveX .. floorObj); no access in
                            //      retail or the prototype
    s16 animFrame;          // 0x5C 0 while drawn
    u16 pad5E;              // 0x5E the shared object layout's SkinnedModel slot (animId); no access in retail or the
                            //      prototype
    SVECTOR dir;            // 0x60 (0, 0, 0x1000) while drawn
    u8 pad68[0xC];          // 0x68 no access in retail or the prototype
    TVBossAnimRange *anims; // 0x74 written by BindActorModel
    u8 pad78[2];            // 0x78 no access in retail or the prototype
    s16 velX;               // 0x7A velocity
    s16 velY;               // 0x7C +3 / +5 per frame (gravity)
    s16 velZ;               // 0x7E
    u8 state;               // 0x80 0 free, 1 falling, 2 bouncing, 3 fuse (explodes at timer 0x2E), 4 exploded
    u8 timer;               // 0x81 +1 per frame; 0 at the drop and on entering states 3 and 4 (fuse 0x2E, blast 0x29)
} TVBossBomb;

// A collision shape from Collision_AllocShape_80072280 (TVTower_AddAttackShape_8013D3EC
// fills x, y, z at 0x0). Only the contact word is read here.
typedef struct TVBossShape {
    s32 x;                  // 0x00
    s32 y;                  // 0x04
    s32 z;                  // 0x08
    u8 pad0C[0x20];         // 0x0C CollisionShape moveX .. node (Collision_AllocShape_80072280's shape; this view only
                            //      reads contact)
    u32 contact;            // 0x2C bits 28-31 kind of object touching (6, 10, 11 destroy a missile; 6 a drone)
} TVBossShape;

// Missiles, drones and ground waves start their attack part with the emitter
// layout TVTower_AddAttackShape_8013D3EC takes: shape pointer, then an s16
// position (a drone's is at +0x70).

// A missile's position: 8 bytes with its active flag and timer.
typedef struct TVBossMissilePos {
    s16 vx;                 // 0x0 position
    s16 vy;                 // 0x2
    s16 vz;                 // 0x4
    u8 active;              // 0x6 0 free
    u8 timer;               // 0x7 state timer
} TVBossMissilePos;

typedef struct TVBossVec3 {
    s16 vx;                 // 0x0
    s16 vy;                 // 0x2
    s16 vz;                 // 0x4
} TVBossVec3;

// A missile: D_801442D0_missiles[8], 0x14 bytes (LaunchMissile takes the last free slot).
typedef struct TVBossMissile {
    TVBossShape *shape;     // 0x00 collision shape from AddAttackShape (its contact at +0x2C: 6 / 10 / 11 destroy the missile)
    TVBossMissilePos pos;   // 0x04 position (+ active, timer); LaunchMissile copies all 8 bytes
    TVBossVec3 vel;         // 0x0C velocity (Matrix_FromDir points the model along it)
    u8 state;               // 0x12 0 launched (slowing down), 1 tracking Spike (0x12 frames, slow), 2 flying straight at the last aim (0xB4 frames; explodes on floor/contact)
} TVBossMissile;

// A drone: D_80143AF0_drones[4], 0x98 bytes (model 2). Same object header as TVBossActor.
typedef struct TVBossDrone {
    s32 model;              // 0x00 model header
    u8 pad04[0x20];         // 0x04 same bytes as the model slots SkinnedModel.anim/boneMats/bones/colours/prims/verts
                            //      (TVTower_BindActorModel_8013D1F0, TVTower_DrawActorModel_8013E9C8 get this object as
                            //      its model)
    VECTOR pos;             // 0x24 position (collision shape, Shadow_Draw)
    u8 pad34[0x10];         // 0x34 the shared object layout's CollisionShape slots (moveY/moveZ/dir); no access in
                            //      retail or the prototype
    s16 radius;             // 0x44 collision radius (0x80)
    s16 height;             // 0x46 (0x80)
    s16 hitWord;             // 0x48 (1)
    s16 collFlags;          // 0x4A (0x200)
    u8 pad4C[4];            // 0x4C same bytes as CollisionShape.life (Collision_Set_80071EA4 gets the shape at posX);
                            //      CollisionOwner.collNode (Collision_Set_80071EA4 gets it as the shape's owner)
    u32 contact;            // 0x50 bits 28-31 kind touching (0xB = hit by an attack shape)
    u8 pad54[8];            // 0x54 the shared object layout's CollisionShape slots (unk30/floorObj); no access in
                            //      retail or the prototype
    u16 animFrame;          // 0x5C
    u16 pad5E;              // 0x5E the shared object layout's SkinnedModel slot (animId); no access in retail or the
                            //      prototype
    SVECTOR dir;            // 0x60 facing (follows vel)
    u8 pad68[8];            // 0x68 no access in retail or the prototype
    TVBossShape *shape;     // 0x70 attack shape from TVTower_AddAttackShapeNoAttack_8013D500 (emitter at +0x70; its contact at +0x2C: 6 destroys the drone)
    SVECTOR cur;            // 0x74 position as shorts (emitter position, lock-on target)
    TVBossAnimRange *anims; // 0x7C written by BindActorModel
    u8 pad80[2];            // 0x80 no access in retail or the prototype
    u8 bouncing;            // 0x82 mode 1: set once z drops below 0xA8C (or vel.pad is 1); from then it also bounces inside x +-0x600, z -0x200..0xA00
    u8 mode;                // 0x83 0 homes on Spike (the first drone), 1 circles then bounces
    u8 state;               // 0x84 TVBOSS_DRONE_*
    u8 timer;               // 0x85 frames since launch (compared with limit), then frames into the burst (state 3 ends at 8)
    u8 limit;               // 0x86 bursts after this many frames (0xFF, 0xF0)
    u8 delay;               // 0x87 frames before it appears (i * 30)
    SVECTOR vel;            // 0x88 velocity; .pad (0x8E) is the knock-away countdown (0x14)
    s16 circleAngle;        // 0x90 mode 1 circling angle, +0x71 per frame
    s16 bobAngle;           // 0x92 height bob angle, +0xE3 per frame
    u8 hp;                  // 0x94 2 hits
} TVBossDrone;

// A ground wave: D_80144570_groundWaves[2], 0x14 bytes (StartGroundWaves).
// Starts with the emitter layout.
typedef struct TVBossGroundWave {
    TVBossShape *shape;     // 0x00 collision shape from AddAttackShape
    s16 x;                  // 0x04 position
    s16 y;                  // 0x06
    s16 z;                  // 0x08
    u8 state;               // 0x0A 0 free, 1 falling, 2 rolling toward -z
    u8 unkB;                // 0x0B 0 at start
    s16 vx;                 // 0x0C velocity (from D_80143AA4_groundWaveParams)
    s16 vy;                 // 0x0E
    s16 vz;                 // 0x10
    s16 unk12;              // 0x12 no access in retail or the prototype
} TVBossGroundWave;

// A charge streak: D_80144370_chargeStreaks[32], 0x10 bytes (StartChargeEffect
// scatters them around a point, UpdateChargeEffect draws them in as lines).
typedef struct TVBossStreak {
    s16 x;                  // 0x0
    s16 y;                  // 0x2
    s16 z;                  // 0x4
    u8 life;                // 0x6 0x10 at spawn, 0 = free
    u8 delay;               // 0x7 0-15 frames before it moves
    s16 vx;                 // 0x8 (centre - start) / 16
    s16 vy;                 // 0xA
    s16 vz;                 // 0xC
    u8 asEffect;            // 0xE random: 0 drawn as a line, 1 spawned as effect 0xD1 + color
    u8 color;               // 0xF index into D_80143A9C_chargeStreakColors (the attack, 0 or 1)
} TVBossStreak;

// A debris triangle: D_80143F08_debris[80], 0xC bytes (SpawnDebris fills all 80).
typedef struct TVBossDebris {
    s16 x;                  // 0x0
    s16 y;                  // 0x2
    s16 z;                  // 0x4
    s16 vy;                 // 0x6
    s8 vx;                  // 0x8
    s8 vz;                  // 0x9
    u8 life;                // 0xA 0x28-0x47 at spawn, 0 = free
} TVBossDebris;

// src/overlays/tv_tower_room44/tv_tower_boss.c
extern void TVTower_Boss_Start_80140760(void);

// TVBossBomb.state, seen in game: 1 as the bomb drops
// out of the machine, 2 when it hits the deck and bounces, 3 while it sits flashing, 4 the blast that knocks Spike down.
#define TVBOSS_BOMB_STATE_FALL 1
#define TVBOSS_BOMB_STATE_BOUNCE 2
#define TVBOSS_BOMB_STATE_FUSE 3
#define TVBOSS_BOMB_STATE_EXPLODE 4
// 0, no bomb out: seen in RAM in the run below with the boss's hp written 4 by hand (before any of its placements or
// swings): 0 until the drop, then 1 to 4, and 0 again from the row after the blast's 82 VSyncs to the record's end.
// From the code DropBomb takes the slot only at 0, and the boss camera aims at the bomb while it is not 0.
#define TVBOSS_BOMB_STATE_FREE 0

// TVBossGroundWave.state, seen in RAM in a third run with no intro and no input (the setup below, the boss's hp not
// written): two pairs of waves, both waves of a pair starting on the same row. 1 for 46-52 VSyncs: the wave rose 30 to
// 75, then dropped 855 to 950 toward the deck while moving 1,320 to 1,600 toward -z; 2 for 82-118 VSyncs: on the deck
// (y -4128) with x unchanged, sliding toward -z until z passed -512; then 0. The earlier run's shots show the waves as
// white-orange flame shapes sliding along the deck toward Spike (TVBOSS_STATE_GROUND_ATTACK).
#define TVBOSS_WAVE_FREE 0
#define TVBOSS_WAVE_FALLING 1
#define TVBOSS_WAVE_ROLLING 2

// TVBossMissile.state, read only while the slot's active byte is 1 (from the code); a spent missile keeps 2 with active
// 0. Seen in RAM in the same third run (nine launches in seven slots): 0 for 30-31 VSyncs from the launch, then 1 for
// 35-36, then 2 for 76-324 until active went to 0. From the code 0 slows the missile down, 1 turns it toward Spike, and
// 2 flies it straight until the deck, a touch or 0xB4 updates. Spike was knocked down four times in that run (player
// state 0x1D, then 0x1E-0x21), each on the row a missile's active byte went to 0; what hit him was not told apart.
// 1,859 VSyncs after the arrival he also went into player state 0x80 for 270 VSyncs and then 0x81 with no input, the
// second to the record's end; what set them was not told apart.
#define TVBOSS_MISSILE_LAUNCHED 0
#define TVBOSS_MISSILE_TRACKING 1
#define TVBOSS_MISSILE_STRAIGHT 2

// TVBossActor.state values, seen in game. The others stay numbers.
#define TVBOSS_STATE_TAKEOFF 0x08   // TVTower_Boss_StartTakeoff_8014097C: lifts off the floor
#define TVBOSS_STATE_ORBIT 0x09     // circles over Spike and fires the missiles
#define TVBOSS_STATE_RETREAT 0x0F   // TVTower_Boss_StartRetreat_80140A18: up and back to the far end of the deck
#define TVBOSS_STATE_DESCEND 0x10   // straight down to the floor
#define TVBOSS_STATE_EXPLODE 0x17   // the boss model is gone (D_801437A8_explodeRings)

// More TVBossActor.state values, seen in the fight with no intro: story byte 0 written 2 by hand before the door from
// room 0x42 (the fight starts on arrival), Spike placed into the door zone and then 100 above the deck, cookies held at
// 5 by hand, the camera not held; no defeat. In one of the two runs the boss's hp was written 4 by hand 20 VSyncs after
// arrival (from the code dives come only below 5 hp), the Stun Club put in Spike's hand by a RAM write, and he was
// placed by hand 1,400 in front of the landed boss, or 150 from a flying drone, with his facing written and a swing
// pressed (41 times, 34 swings started). Spike was knocked down three times in each run, while missiles or drones flew;
// what hit him was not told apart. In the run with no swings he also went into player state 0x80 and then 0x81 with no
// input, the second to the record's end; what set them was not told apart. 4, 11, 21 and 22 are named in the block
// after this one. Moves are given from where the state's own updates took the machine: the move of the update that ends
// a state shows on the next state's first row.
#define TVBOSS_STATE_LANDED 0x00        // on the deck at (0, -4096, 5120): 20-21 VSyncs as the fight starts (then
                                        // TVBOSS_STATE_TAKEOFF) and 160 after TVBOSS_STATE_DESCEND (then
                                        // TVBOSS_STATE_GROUND_ATTACK); the machine at the far end of the deck
                                        // (seen in game)
#define TVBOSS_STATE_GROUND_ATTACK 0x02 // still on the deck: two charge-ups, each followed by the drones (attack 0)
                                        // or the ground waves (attack 1): 638 VSyncs (waves twice) and 1,358
                                        // (drones twice); a glow at its front, then white-orange flame shapes sliding
                                        // along the deck toward Spike or pink-topped cyan saucer shapes round him
                                        // (seen in game)
#define TVBOSS_STATE_EXPOSED 0x03       // still on the deck with a green hexagon at its front (seen in game): 504
                                        // VSyncs at hp 6; at hp 4 (written by hand) 150 until a club swing's hit
                                        // took its hp to 3, the row TVBOSS_STATE_HIT began (four swings before it
                                        // took nothing); from the code it plays one of the four animations a hit
                                        // can hurt in
#define TVBOSS_STATE_DIVE_APPROACH 0x0A // once (hp 4, written by hand): from the orbit to (0, -6144, -3016) next to
                                        // its dive point, 1,516 past Spike along -z, as high as y -6591, in 144
                                        // VSyncs (seen in RAM)
#define TVBOSS_STATE_DIVE_HOVER 0x0C    // once: x and z unchanged at (0, -3016) for 156 VSyncs while it sank 624,
                                        // 8 per update (seen in RAM)
#define TVBOSS_STATE_DIVE 0x0D          // once, 76 VSyncs: up 338, then down to y -4696, 600 above the deck (908
                                        // below where it began), and 1,516 in +z to Spike's x and z (seen in RAM);
                                        // the machine low over Spike in the shots (seen in game)
#define TVBOSS_STATE_DROP_BOMB 0x0E     // once: 2 VSyncs at y -4696, 600 above the deck; the bomb read
                                        // TVBOSS_BOMB_STATE_FALL from the first of them (seen in RAM; from the code
                                        // TVTower_Boss_DropBomb runs on the update that sets this state), then
                                        // TVBOSS_STATE_RETREAT
#define TVBOSS_STATE_HIT 0x14           // once: 46 VSyncs from the row the club hit took its hp from 4 to 3 (hp
                                        // written by hand), pushed 999 in +z and up 192 from where it stood (seen
                                        // in RAM); an orange-white flash at its front, then a large pink-white
                                        // burst with the machine tilted (seen in game); then TVBOSS_STATE_TAKEOFF

// Four more TVBossActor.state values. TAKEOFF_WAIT, from the code: set when TVBOSS_STATE_EXPOSED's timer runs out, it
// starts animation 7 and calls the takeoff when that animation ends; seen in RAM in the no-swing run above: 40 VSyncs
// with animation 7 from its first row, then TVBOSS_STATE_TAKEOFF with animation 5. The other three were seen in RAM in
// a third run with the same start (story byte, placements, cookies held at 5, camera not held) in which the boss's hp
// was written 1 by hand 20 VSyncs after arrival (a defeat set up by hand), the Stun Club put in Spike's hand by a RAM
// write, and, while the boss read TVBOSS_STATE_EXPOSED, Spike placed by hand 1,400 in front of it with his facing
// written and a swing pressed every 30 VSyncs; the fifth swing's hit took its hp to 0. Before the first placement he
// was in player state 0x80 for 242 VSyncs with no input, to the row of that placement (what set it not told apart); no
// other hurt, fall or death in that run. DIVE_TURN (seen in RAM in that run and in a fourth with the same setup that
// ended before its first swing ran, where Spike was in 0x80 for 56 VSyncs with no input and then hurt, cause not told
// apart): 12 VSyncs in each between TVBOSS_STATE_DIVE_APPROACH and TVBOSS_STATE_DIVE_HOVER, x and z unchanged, rising
// 14 per update (70 in all), its facing (x, z) turning toward +z, Spike's side, from (2148, 3494) to (122, 4098) in one
// run and from (-2217, 3470) to (-626, 4070) in the other, its turn flag set until the last update. DEFEAT_FLY: after
// TVBOSS_STATE_HIT at hp 0, 404 VSyncs: up 1,472 in y (to -5760, reached 120 VSyncs in) and from z 6119 to 1110 in -z
// toward (0, -5760, 1024), with x 0 throughout (the machine high over the deck in the shots 1, 97 and 337 VSyncs into
// it, seen in game; out of frame in the one at 217). DEFEAT_FALL: 36 VSyncs: down 1,664 in y onto the deck in 20, up
// 280 again and back down, its pitch and roll turning each update; on that second landing (from the code its second;
// its move shows on the next state's first row) TVBOSS_STATE_EXPLODE (the machine lower and more tilted in each shot,
// lying tilted on the deck at the end, seen in game; the screen orange-white in the shots that follow). y grows
// downward.
#define TVBOSS_STATE_TAKEOFF_WAIT 0x04
#define TVBOSS_STATE_DIVE_TURN 0x0B
#define TVBOSS_STATE_DEFEAT_FLY 0x15
#define TVBOSS_STATE_DEFEAT_FALL 0x16

// TVBossDrone.state, seen in the same run (the drones' attack came twice; each time all four came out): drone 0 left
// TVBOSS_DRONE_APPEARING on the next row, drones 1-3 after 61 / 121 / 181 VSyncs (their delays, from the code).
#define TVBOSS_DRONE_FREE 0
#define TVBOSS_DRONE_APPEARING 1
#define TVBOSS_DRONE_FLYING 2           // pink-topped cyan saucer shapes over the deck round Spike (seen in game)
#define TVBOSS_DRONE_BURSTING 3         // 15-16 VSyncs, then TVBOSS_DRONE_FREE (seen in RAM), eight times: four from
                                        // the row a club hit took a drone's hp from 1 to 0 (a white and blue flash
                                        // in the shot during one), four with hp 2 (from the code a timeout or the
                                        // drone's hit shape touching Spike, not told apart; three came one or two
                                        // rows after Spike was knocked down)
#define TVBOSS_DRONE_KNOCKED_AWAY 4     // 37-38 VSyncs from the row a club hit took a drone's hp from 2 to 1 (four
                                        // times), then TVBOSS_DRONE_FLYING (seen in RAM)

#endif
