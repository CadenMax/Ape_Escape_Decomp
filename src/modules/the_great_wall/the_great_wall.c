// the_great_wall.c: The Great Wall's room code: its enemies, mechanisms and camera hooks, 0x8013D000-0x80141AC0,
// GreatWall_CameraArcHook_8013D000 .. Mechanism_StepPlatformUpdate_80141874 in address order (64 functions). One of
// the developers' original files, recovered from the link layout: it opens the module, at its load address; it runs
// to the end of the module's code, where the data begins (build/tu-map/bns.tsv). Every object starts 16-aligned
// here, so only 16 of its function starts could begin an object unseen (16-aligned, no padding before them); none
// of them shows anything either way, so it is one file as far as the layout shows. The file name is ours: no string
// in the module names a source file. It builds in 2 parts (docs/build.md), because no single setting of this build
// reproduces the whole file: most of it with GCC 2.8.1 -O2 -G0 and gas; Mechanism_ShuttleUpdate_8013EDD0: GCC 2.8.1
// -O2 -G0 with maspsx.
#include "ctx.h"
#include "camera.h"
#include "player.h"
#include "zako.h"
#include "game.h"
#include "roomobj.h"
#include "roommodel.h"

typedef struct SPad {
    u16 eyeTargetX;                     // eye target x (Camera_EaseEye_80047484 reads scratchpad +0)
    u16 eyeTargetY;                     // eye target y
    u16 eyeTargetZ;                     // eye target z
    u16 unk6;
    u16 atTargetX;                      // look-at target x (Camera_EaseAt_80047578 reads scratchpad +8)
    u16 atTargetY;                      // look-at target y
    u16 atTargetZ;                      // look-at target z
    u16 unkE;
    u16 focusX;                         // focus x (scratchpad +0x10 block)
    u16 focusY;                         // focus y
    u16 focusZ;                         // focus z
} SPad;

typedef struct MyActor {
    u8 pad0[0x24];
    u8 unk24[0x3C];
    s16 unk60;
    s16 unk62;
    s16 unk64;
    u8 pad66[0x18];
    u8 unk7E;
    u8 pad7F[0x4C];
    s8 unkCB;
} MyActor;

typedef struct UVec {
    u16 vx;
    u16 vy;
    u16 vz;
    u16 pad;
} UVec;

typedef struct {
    s16 x;
    s16 y;
    s16 z;
} Vec3s;

typedef struct Sub8013D6F0 Sub8013D6F0;

typedef struct Type0DStartAttackSub8013D6F0 {
    char pad0[4];
    u16 anim1Start;                     // animTable[1].start
} Type0DStartAttackSub8013D6F0;

typedef struct AnimEntry {
    u16 start;                          // first frame of the animation
    u16 end;                            // last frame of the animation
} AnimEntry;

typedef struct Entry {
    u16 start;                          // first frame of the animation
    u16 end;                            // last frame of the animation
} Entry;

typedef struct Unk88 {
    u8 pad0[0xC];
    u16 anim3Start;                     // animTable[3].start
} Unk88;

typedef struct Unk8013EDB8 {
    s16 type;                           // 0x00 Mechanism.type
    s16 state;                          // 0x02 Mechanism.state
    s16 roomObj;                        // 0x04 Mechanism.roomObj (index into D_800EC410_game.roomObjs)
    s16 unk6;
    s16 unk8;
    s16 unkA;
    s16 unkC;
    s16 unkE;
    s16 unk10;
    s16 unk12;
    s16 unk14;
    s16 loopSE;                         // Sound_PlayLooped handle for SE 0x7D, -1 = none
} Unk8013EDB8;

typedef struct Obj {
    s16 type;                           // 0x00 Mechanism.type
    s16 state; // 0x02
    s16 index; // 0x04
    s16 unk6; // 0x06
    s16 unk8; // 0x08
    s16 steps;                          // flip point: the run reverses when the box's unk32 step counter reaches steps * 2 + 1
    s16 unkC; // 0x0C
    s16 unkE; // 0x0E
    s16 unk10; // 0x10
    s16 unk12; // 0x12
    s16 unk14; // 0x14
    s16 loopSE;                         // Sound_PlayLooped handle for SE 0x7D, -1 = none
} Obj;

typedef struct UnkStruct8013EFA0 {
    s16 type;                           // 0x00 Mechanism.type
    s16 state;                          // 0x02 Mechanism.state
    s16 roomObj;                        // 0x04 Mechanism.roomObj (index into D_800EC410_game.roomObjs)
    s16 timer;                          // wobble countdown, loaded from unkA on a hit
} UnkStruct8013EFA0;

typedef struct Unk8013F1C0 {
    s16 type;                           // 0x00 Mechanism.type
    s16 state;                          // 0x02 Mechanism.state
    s16 roomObj;                        // 0x04 Mechanism.roomObj (index into D_800EC410_game.roomObjs)
    s16 unk6;
    s16 unk8;
    s16 carrier;                        // room object it follows (index into roomObjs)
    s16 carrierStartX;                  // the carrier's x copied at init and never updated; every frame Update adds carrier x - this to the object and its model
    s16 carrierStartY;                  // the carrier's y copied at init and never updated; every frame Update adds carrier y - this to the object and its model
    s16 carrierStartZ;                  // the carrier's z copied at init and never updated; every frame Update adds carrier z - this to the object and its model
    s16 unk12;
    s16 loopSE;                         // Sound_PlayLooped handle for SE 0xB2
} Unk8013F1C0;

typedef struct CarriedHazardUpdateMyActor {
    s8 pad0[4];
    s16 roomObj;                        // 0x04 Mechanism.roomObj (index into D_800EC410_game.roomObjs)
    s16 unk6;
    s16 unk8;
    s16 carrier;                        // room object it follows (index into roomObjs)
    s16 carrierStartX;                  // the carrier's x copied at init and never updated; every frame Update adds carrier x - this to the object and its model
    s16 carrierStartY;                  // the carrier's y copied at init and never updated; every frame Update adds carrier y - this to the object and its model
    s16 carrierStartZ;                  // the carrier's z copied at init and never updated; every frame Update adds carrier z - this to the object and its model
    s16 unk12;
    s16 loopSE;                         // Sound_PlayLooped handle for SE 0xB2
} CarriedHazardUpdateMyActor;

typedef struct Vec6 {
    s16 x;
    s16 y;
    s16 z;
    s16 a;
    s16 b;
    s16 c;
} Vec6;

typedef struct {
    s16 type;                           // 0x00 Mechanism.type
    s16 state;                          // 0x02 Mechanism.state
    s16 unk4;
    s16 inside;                         // 1 while Spike is within radius of the pass entry's object
    s16 watchEntry;                     // spawn entry whose unk6 != 0 during a capture (playerMode 8) moves state 1 -> 2; already non-zero at init skips to state 3
    s16 passEntry;                      // spawn entry whose object Spike passes; set to state 2 when passed, 5 at the end
    s16 target;                         // first spawn entry started at the end (state 1, links running, model shown)
    s16 target2;                        // second spawn entry started at the end
    s16 radius;                         // distance from the pass object that counts as near
} Arg0Struct;

typedef struct Arg0 {
    s16 type;                           // 0x00 Mechanism.type
    s16 state;                          // 0x02 Mechanism.state
    s16 unk4;
    s16 inside;                         // 1 while Spike is within radius of the pass entry's object
    s16 watchEntry;                     // spawn entry whose unk6 != 0 during a capture (playerMode 8) moves state 1 -> 2; already non-zero at init skips to state 3
    s16 passEntry;                      // spawn entry whose object Spike passes; set to state 2 when passed, 5 at the end
    s16 target;                         // first spawn entry started at the end (state 1, links running, model shown)
    s16 target2;                        // second spawn entry started at the end
    s16 radius;                         // distance from the pass object that counts as near
    s16 unk12;
} Arg0;

typedef struct Unk8013F8D4 {
    s16 type;                           // 0x00 Mechanism.type
    s16 state;                          // 0x02 Mechanism.state
    s16 roomObj;                        // 0x04 Mechanism.roomObj (index into D_800EC410_game.roomObjs)
    s16 unk6;                           // the target scale while extending (0x2AA pulse, 0x1000 thrust; Update states 1/3 stop at it) and a countdown in states 5/6; GreatWall_ExtendPairHit only acts while it is 0x1000 and the model's scale is not 0x100, i.e. through the whole thrust, out and back
    s16 unk8; // 0x08
    s16 unkA; // 0x0A
    s16 unkC; // 0x0C
    s16 scaleZ1;                        // z scale of the first model (Update's arr[3]), 0x100 at rest
    s16 scaleZ2;                        // z scale of the second model (Update's arr[4]), 0x100 at rest
    s16 step;                           // scale change per frame
    s16 unk14;                          // which model moves next: case 0 copies it to state (1 = first model, 3 = second); after a pulse it holds k (3 or 4) and case 5 starts the same model's thrust (3 -> state 1, else state 3); after a thrust it is set to the other model's state (3 or 1), so the two models alternate
} Unk8013F8D4;

typedef struct Ctrl {
    s16 type;                           // 0x00 Mechanism.type
    s16 state;
    s16 roomObj;                        // 0x04 Mechanism.roomObj (index into D_800EC410_game.roomObjs)
    s16 unk6;                           // the target scale while extending (states 1/3 stop at it) and a countdown in states 5/6
    s16 arr[5];
    s16 step;                           // scale change per frame
    s16 unk14;                          // which model moves next (see Mechanism_ExtendPairInit_8013F8D4)
} Ctrl;

typedef struct PosXYZ {
    s16 x;
    s16 y;
    s16 z;
} PosXYZ;

typedef struct Actor8013 {
    s32 x; // 0x00
    s32 y; // 0x04
    s32 z; // 0x08
    s32 moveX;                          // 0x0C CollisionShape.moveX
    s32 moveY;                          // 0x10 CollisionShape.moveY
    s32 moveZ;                          // 0x14 CollisionShape.moveZ
    SVECTOR rot; // 0x18
    s16 radius;                         // 0x20 CollisionShape.radius
    s16 height;                         // 0x22 CollisionShape.height
    s16 unk24;
    s16 flags;                          // 0x26 CollisionShape.flags
} Actor8013;

typedef struct Actor {
    char pad0[0x2];
    s16 state;                          // 0 until the watched entry reaches state 1, then 2 (the Mechanism.state slot of the twin Mechanism_BreakOnTriggerUpdate)
    s16 roomObj;                        // index into D_800EC410_game.roomObjs (Mechanism.roomObj slot)
    char pad6[0x6];
    s16 watchEntry;                     // spawn entry whose state 1 breaks this object
} Actor;

typedef struct {
    short type;                         // 0x00 Mechanism.type
    short state;
    short roomObj;                      // 0x04 Mechanism.roomObj
    short counter;
    short steps;                        // the run ends when the box's unk32 step counter reaches steps * 2 + 1
    short watchEntry;                   // spawn entry whose count is compared with threshold
    short threshold;                    // count that starts the lowering
    unsigned char padE[4];
    short field12;
    short field14;                      // non-zero starts it in state 2 (already lowered); room 0x2C's entry 3 is type 10, so Mechanism_SaveState_8005B150 saves it on exit and Mechanisms_RestoreStates_8005AF6C writes 1 here on re-entry before this init (seen in PCSX-Redux, in-game tests round 14)
    short field16;
} Task;

typedef struct Arg {
    s16 type;                           // 0x00 Mechanism.type
    s16 state;                          // 0x02 Mechanism.state
    s16 roomObj;                        // 0x04 Mechanism.roomObj (index into D_800EC410_game.roomObjs)
    s16 unk6;
    s16 steps;                          // run ends when the box's unk32 step counter reaches steps * 2 + 1
    s16 watchEntry;                     // spawn entry whose count is compared with threshold
    s16 threshold;                      // count that starts the lowering (at the end of a capture)
    s16 eventCam;                       // event camera number + 1 (0 = none)
} Arg;

typedef struct Unk801400A4 {
    s16 type;                           // 0x00 Mechanism.type
    s16 state;                          // 0x02 Mechanism.state
    s16 unk4;
    s16 angle;                          // tilt, 0 .. 0x4AA; the z rotation is angle * angleScale
} Unk801400A4;

typedef struct Ent {
    s16 unk0;
    s16 state;
    s16 roomObj;                        // 0x04 Mechanism.roomObj
    s16 angle;                          // tilt, 0 .. 0x4AA; z rotation = angle * angleScale (not a position)
    s16 angleScale;                     // multiplier: rot.z = angle * angleScale
    s16 velUp;
    s16 model;                          // room model it rotates (D_800B4E24_roomModels index)
    s16 velDown;
} Ent;

typedef struct Unk8014019C_Arg {
    u8 pad0[6];
    u16 angle;                          // tilt, 0 .. 0x4AA
    u16 angleScale;                     // multiplier: rot.z = angle * angleScale
    u8 padA[2];
    s16 model;                          // room model it rotates
} Unk8014019C_Arg;

typedef struct Unk8014019C_Vec {
    s16 x;
    s16 y;
    s16 z;
} Unk8014019C_Vec;

typedef struct {
    short type;                         // 0x00 Mechanism.type
    short state;
    short roomObj;                      // 0x04 Mechanism.roomObj
    short holdTimer;                    // hold countdown (state 1), zeroed at init
    short watchEntry;                   // spawn entry whose count drives the growth
    short threshold;                    // count at which the scale stops and holds (the scale is clamped to it); Init also writes it into the watched entry's unk6, the slot Mechanism_TouchTurnerUpdate_80090ADC uses as its turn cap (turnMax); in room 0x2B the watched entries 6/7 are the TouchTurners, and entry 6's turn drives CountGrow 8 (seen in PCSX-Redux, in-game tests round 14)
    unsigned char padC[6];
    short scale;                        // current scale value passed to GreatWall_CountGrowApply
    short loopSE;                       // Sound_PlayLooped handle for SE 0x7F, -1 = none
    short field16;
} CountGrowInitTask;

typedef struct Ctl {
    s16 type;                           // 0x00 Mechanism.type
    s16 state;                          // 0x02 Mechanism.state
    s16 roomObj;                        // 0x04 Mechanism.roomObj (index into D_800EC410_game.roomObjs)
    s16 holdTimer;                      // frames left at full size (state 1); state 2 when < 0
    s16 watchEntry;                     // spawn entry whose count drives the growth (< 0 = none, count 0)
    s16 threshold;                      // count at which the scale stops (clamped to it) and holds; Init writes it into the watched entry's unk6
    s16 holdFrames;                     // frames the full size is held
    s16 decayStep;                      // amount scale drops per frame in state 2
    s16 axis;                           // 0 = x, 1 = z, else y (GreatWall_CountGrowApply)
    s16 scale;                          // current scale (follows the count, clamped to threshold), x/0x1000 in GreatWall_CountGrowApply
    s16 loopSE;                         // Sound_PlayLooped handle for SE 0x7F, -1 = none
} Ctl;

typedef struct Ctl2 {
    u8 pad0[0x10];
    s16 axis;                           // 0 = x, 1 = z, else y
    s16 scale;                          // scale value, x/0x1000
} Ctl2;

typedef struct Scale {
    s16 x;
    s16 y;
    s16 z;
} Scale;

typedef struct RevealSeqInitEnt {
    s8 pad0[0xE];
    u16 model;                          // 0x0E RoomObj.model
    s8 pad10[0x8];
    u16 flags;                          // 0x18 RoomObj.flags
    s8 pad1A[0x1E];
} RevealSeqInitEnt;

typedef struct Global {
    s8 pad0[0x214];
    RevealSeqInitEnt *roomObjs;                      // Game.roomObjs (D_800F4410_gameHi + 0x214 = 0x800EC410 + 0x8214)
} Global;

typedef struct RevealSeqInitArg {
    s16 type;                           // 0x00 Mechanism.type
    s16 state;                          // 0x02 Mechanism.state
    s16 roomObj;                        // 0x04 Mechanism.roomObj (index into D_800EC410_game.roomObjs)
    s16 timer;                          // frame counter of the sequence
    s16 unk8;
    s16 duration;                       // length of the sequence in 2-frame units
    u16 objIds01;                       // room objects 0 (high byte) and 1 (low byte) to reveal, 0xFF = none
    u16 objIds23;                       // room objects 2 and 3 to reveal, 0xFF = none
    u16 objIds45;                       // room objects 4 and 5 to reveal, 0xFF = none
    u16 objIds67;                       // room objects 6 and 7 to reveal, 0xFF = none
    s16 interval;                       // reveal interval in 2-frame units (duration / object count); the first reveal comes half an interval in
} RevealSeqInitArg;

typedef struct Thing {
    char pad0[6];
    u16 timer;                          // frame counter of the sequence
    char pad8[2];
    s16 duration;                       // length of the sequence in 2-frame units
    u16 objIds01;                       // room objects 0 (high byte) and 1 (low byte) to reveal, 0xFF = none
    u16 objIds23;                       // room objects 2 and 3 to reveal, 0xFF = none
    u16 objIds45;                       // room objects 4 and 5 to reveal, 0xFF = none
    u16 objIds67;                       // room objects 6 and 7 to reveal, 0xFF = none
    u16 interval;                       // reveal interval in 2-frame units (duration / object count); the first reveal comes half an interval in
} Thing;

typedef struct RotateBarInitEntry {
    u8 pad0[0x18];
    u16 unk18;
    u8 pad1A[0x1E];
} RotateBarInitEntry;

typedef struct RotateBarInitArg {
    s16 type;                           // 0x00 Mechanism.type
    s16 state;                          // 0x02 Mechanism.state
    s16 roomObj;                        // 0x04 Mechanism.roomObj (index into D_800EC410_game.roomObjs)
    s16 angle;                          // model rotation, 0 / 0x400 / 0x800, +0x20 per frame while turning
    s16 dir;                            // direction for RoomModel_RotateByDir (picks the rotation axis/sign)
    s16 unkA;                           // non-zero starts it already turned (state 2, angle 0x400); Mechanisms_RestoreStates_8005AF6C writes the saved state into it on re-entry (room 0x2B) (seen in PCSX-Redux, in-game tests round 14)
    u16 boxIds;                         // room objects solid at angle 0 (high byte) and at 0x400 (low byte)
    u16 touchIds1;                      // pair of room objects (high/low byte) whose attack-shape hit (RoomObj.contact) starts the turn 0 -> 0x400
    u16 touchIds2;                      // pair of room objects whose attack-shape hit starts the turn 0x400 -> 0x800
    s16 model;                          // room model it turns
} RotateBarInitArg;

typedef struct RotateBarUpdateCtrl {
    s16 type;                           // 0x00 Mechanism.type
    s16 state;
    s16 roomObj;                        // 0x04 Mechanism.roomObj (index into D_800EC410_game.roomObjs)
    s16 angle;                          // model rotation, 0 / 0x400 / 0x800, +0x20 per frame while turning
    s16 dir;                            // direction for RoomModel_RotateByDir (picks the rotation axis/sign)
    s16 unkA;
    u16 boxIds;                         // room objects solid at angle 0 (high byte) and at 0x400 (low byte)
    u16 touchIds1;                      // pair of room objects (high/low byte) whose attack-shape hit (RoomObj.contact) starts the turn 0 -> 0x400
    u16 touchIds2;                      // pair of room objects whose attack-shape hit starts the turn 0x400 -> 0x800
    s16 model;                          // room model it turns
} RotateBarUpdateCtrl;

typedef struct BreakOnTriggerUpdateArg0 {
    s16 type;                           // 0x00 Mechanism.type
    s16 state;                          // 0x02 Mechanism.state
    s16 roomObj;                        // 0x04 Mechanism.roomObj (index into D_800EC410_game.roomObjs)
    s16 unk6;
    s16 watchEntry;                     // spawn entry whose state 1 breaks this object
} BreakOnTriggerUpdateArg0;

typedef struct RiseOnSignalInitArg {
    s16 unk00;
    s16 state;                          // 0x02 Mechanism.state
    s16 roomObj;                        // 0x04 Mechanism.roomObj (index into D_800EC410_game.roomObjs)
    s16 raised;                        // how far above baseY it has risen (y grows down: y = baseY - raised)
    s16 watchEntry;                     // spawn entry whose state 2 raises it (state 3 at init: already raised)
} RiseOnSignalInitArg;

typedef struct EntityA {
    s16 unk0;
    s16 state;
    s16 roomObj;                        // 0x04 Mechanism.roomObj (index into D_800EC410_game.roomObjs)
    s16 raised;                         // how far above baseY it has risen (y grows down: y = baseY - raised)
    s16 watchEntry;                     // spawn entry whose state 2 raises it (y grows down)
} EntityA;

typedef struct SegmentLiftUpdateObj {
    s16 type;                           // 0x00 Mechanism.type
    s16 state; // 0x02
    s16 index; // 0x04
    s16 riderLatch;                     // set 1 when a run starts; a run starts only while 0; cleared when the player floorObj < 0; at the end of a run = whether the player stands on it
    s16 loopSE;                         // Sound_PlayLooped handle for SE 0xB5
    s16 unkA; // 0x0A
    s16 steps;                          // run ends when the box's unk32 step counter reaches steps * 2 + 1
    s16 unkE; // 0x0E
    s16 unk10; // 0x10
    s16 unk12;                          // the box's x when a run starts; this handler only writes it (main's StepPlatform_Update_800944C0 passes the same slots to Mechanism_CarryLinked_80094C4C as the box's last position)
    s16 unk14;                          // the box's y when a run starts; this handler only writes it (main's StepPlatform_Update_800944C0 passes the same slots to Mechanism_CarryLinked_80094C4C as the box's last position)
    s16 unk16;                          // the box's z when a run starts; this handler only writes it (main's StepPlatform_Update_800944C0 passes the same slots to Mechanism_CarryLinked_80094C4C as the box's last position)
} SegmentLiftUpdateObj;

typedef struct {
    s16 type;                           // 0x00 Mechanism.type
    s16 state;                          // 0x02 Mechanism.state
    s16 roomObj;                        // 0x04 Mechanism.roomObj (index into D_800EC410_game.roomObjs)
    s16 riderLatch;                     // set 1 when a run starts; a run starts only while 0; cleared when the player floorObj < 0; at the end of a run = whether the player stands on it
    s16 unk8; // 0x08
    s16 unkA; // 0x0A
    s16 steps;                          // run ends when the box's unk32 step counter reaches steps * 2 + 1
    s16 unkE; // 0x0E
    s16 unk10; // 0x10
    s16 unk12;                          // the box's x when a run starts; this handler only writes it (main's StepPlatform_Update_800944C0 passes the same slots to Mechanism_CarryLinked_80094C4C as the box's last position)
    s16 unk14;                          // the box's y when a run starts; this handler only writes it (main's StepPlatform_Update_800944C0 passes the same slots to Mechanism_CarryLinked_80094C4C as the box's last position)
    s16 unk16;                          // the box's z when a run starts; this handler only writes it (main's StepPlatform_Update_800944C0 passes the same slots to Mechanism_CarryLinked_80094C4C as the box's last position)
} StepPlatformUpdateArg;

extern Player D_800EC2A0_player;
extern CamZoneBox D_800E6980_camZoneBox;
extern u8 D_80141B54_hitRings[];
extern u16 D_800AE9D0_rand1;
extern u8 D_80141B00_type3DLandRings[];
extern ZakoGen D_800E7860_zakoGen;
extern s32 D_80141BA8_type34Se[];
extern Game D_800EC410_game;
extern s32 D_800EC2C8_playerPosY;
extern u8 D_800E69C8_camRadarView;
extern RoomModel *D_800B4E24_roomModels;
extern s32 D_800EC2CC_playerPosZ;
extern Global D_800F4410_gameHi;
extern s16 D_800EC2F8_playerFloorObj;

extern void Camera_GetAimPoint_8004B914(s32, s32, u16 *);
extern s32 rcos(s32);
extern s32 rsin(s32);
extern void Camera_EaseAt_80047578(s32, s32, s32, s32);
extern void Camera_EaseEye_80047484(s32, s32, s32, s32);
extern void VectorNormalSS(SVECTOR *dst, SVECTOR *src);
extern void Matrix_Identity_8004639C(MATRIX *);
extern void RotMatrixY(s32, MATRIX *);
extern void ApplyMatrixSV(MATRIX *, SVECTOR *, SVECTOR *);
extern void Effect_SpawnRings_800702E4(s16 *, u8 *, s32, s32, s16 *);
extern void Effect_Spawn_80069918(s32, SVECTOR *);
extern s16 Ground_GetHeight_80043420(s16, s16, s16);
extern void Effect_SpawnPuffStill_8006D5C8(SVECTOR *);
extern void Zako_AddHitSphereNear_80058240(Zako *, s32, s32, s32, s32, s32, s32);
extern void Obj_PlaySE_80055424(Zako *, s32);
extern s32 Zako_IsPlayerOutOfRange_8005656C(Zako *, s32, s32, s32, s32);
extern void Zako_EmptyStub_80058154(Zako *, s16);
extern void Zako_PlayCycleSE_80054240(Zako *);
extern void Zako_WarpToPathPoint_80058658(Zako *, s32);
extern void Zako_FacePathPoint_8005868C(Zako *, s32);
extern s32 Sound_AddLoopEntry_8008850C(s32 arg0, s32 arg1, void *arg2);
extern void Zako_FollowPath_800585F0(Zako *, s32, s32, s32);
extern void Obj_ApplyVelocity_80055510(Zako *);
extern s32 Obj_Countdown_800558AC(Zako *, s32);
extern void Sound_FreeLoopSlot_800881F8(s32);
extern void Zako_Kill_80051EB8(Zako *, s32);
extern s32 Zako_PopHitResult_8005830C(Zako *, s32);
extern void Zako_EnableCollision_80051DEC(Zako *);
extern void Zako_DisableCollision_80051E54(Zako *);
extern int Player_WithinXZ_80057114(int, int, int);
extern s16 Zako_MoveToPathPoint_80058420(Zako *, s32, s32, s32);
extern s32 Zako_IsInViewCone_800565E4(Zako *, s32, s32, s32, s32);
extern void Obj_TurnToward_8005687C(Zako *, s16, s16, s32, s32);
extern void EnemyShot_Spawn_80059324(SVECTOR *, Zako *, s32, s32);
extern int abs(int);
extern s32 Math_InSquareXZ_80056E9C(s32, s32, s32);
extern s16 Zako_GetGroundY_80056C78(Zako *, s32, s32, s32);
extern void Zako_SetForwardVel_80056220(Zako *, s32);
extern void Zako_InitOrbit_80055F3C(Zako *, s32);
extern void Zako_OrbitHome_80055E8C(Zako *, s32);
extern void memset(void *, int, int);
extern void Effect_StartLightColumn_8006B37C(SVECTOR *);
extern void Zako_SetTypeModel_80052058(Zako *, s32);
extern s32 Vec_Length_80046638(s32, s32, s32);
extern s32 Sound_PlayLooped_800879B8(s32, s32);
extern void Sound_StopSE_80088144(s32, s32);
extern void Sound_SetSEPosVolume_80087C0C(s32, s32, s32, RoomObj *);
extern void Sound_PlaySEAt_80087AF8(s32, RoomObj *);
extern void Camera_Shake_80048A20(s32);
extern void Zako_TriggerGenerator_80052D0C(s32);
extern void RotMatrixZYX(SVECTOR *, MATRIX *);
extern void Mechanism_HazardBox_80091E04(s32, Vec6 *, s32);
extern void Camera_SetAllZonesPersistent_8004BD2C(void);
extern void EventCam_Start_8004D3BC(s32);
extern void Matrix_FromScale_800147F0(SVECTOR *, s32);
extern Actor8013 *Collision_AllocShape_80072280(s32, s32, s32, s32);
extern void Collision_Set_80071EA4(s32, Actor8013 *, s32);
extern void Pad_Vibrate_8001418C(s32, s32, s32);
extern void Effect_Break_8006AAC0(RoomObj *, s16, s32);
extern void Sound_PlaySE_800878D0(s32, RoomObj *);
extern void RoomModel_RotateByDir_80091CE4(s32, s32, s32);

s32 GreatWall_ExtendPairHit_8013FC68(s16 arg0, PosXYZ *pos, s32 side, s32 arg3);
s32 GreatWall_RaiseTiltApply_8014019C(Unk8014019C_Arg *self);
s32 GreatWall_CountGrowApply_801404B0(RoomObj *obj, Ctl2 *ctl);

// ---- Great Wall -----------------------------------------------------------

// Camera motion hook through D_800AF220_camMotionHooks[1/4/5/6/10/12]; the same address is a different function in other modules (e.g. PrimitiveBeach_CameraHook_8013D000).
void GreatWall_CameraArcHook_8013D000(s32 cam) {
    SPad *sp = (SPad *)0x1F800000;
    u16 aim[3];
    s32 angle;
    s32 ofs;
    s32 max;

    sp->focusX = D_800EC2A0_player.posX;
    sp->focusY = D_800EC2A0_player.posY;
    sp->focusZ = D_800EC2A0_player.posZ;
    Camera_GetAimPoint_8004B914(cam, 2, aim);
    ofs = (D_800E6980_camZoneBox.centre.vx - (s16)sp->focusX) + D_800E6980_camZoneBox.half.vx;
    max = D_800E6980_camZoneBox.half.vx * 2;
    aim[1] += D_800E6980_camZoneBox.half.vy;

    if (max < ofs) {
        ofs = max - 1;
    } else if (ofs < 0) {
        ofs = 0;
    }

    angle = (ofs << 11) / (D_800E6980_camZoneBox.half.vx * 2);
    // the arc look-at X/Z are overwritten by the player position on the next two lines
    sp->atTargetX = aim[0] + ((rcos(angle) * D_800E6980_camZoneBox.half.vx) / 8 >> 12);
    sp->atTargetZ = aim[2] - ((rsin(angle) * D_800E6980_camZoneBox.half.vz) / 8 >> 12);
    sp->atTargetX = D_800EC2A0_player.posX;
    sp->atTargetZ = D_800EC2A0_player.posZ;
    sp->atTargetY = aim[1] - 0x1EA;
    Camera_EaseAt_80047578(cam, 4, 4, 4);
    sp->eyeTargetX = aim[0] + ((rcos(angle) * D_800E6980_camZoneBox.half.vx) >> 12);
    sp->eyeTargetZ = aim[2] - ((rsin(angle) * D_800E6980_camZoneBox.half.vz) >> 12);
    sp->eyeTargetY = aim[1] - 0x400;
    Camera_EaseEye_80047484(cam, 4, 4, 4);
}

void GreatWall_CameraSideHook_8013D20C(MyActor *cam) {
    UVec *sp = (UVec *)0x1F800000;
    UVec pos;
    SVECTOR dir;
    MATRIX mtx;
    s32 radius;

    sp[2].vx = D_800EC2A0_player.posX;
    sp[2].vy = D_800EC2A0_player.posY;
    sp[2].vz = D_800EC2A0_player.posZ;
    Camera_GetAimPoint_8004B914((s32)cam, 2, (u16 *)&pos);
    dir.vy = 0;
    dir.vx = sp[2].vz - pos.vz;
    dir.vz = pos.vx - sp[2].vx;
    VectorNormalSS(&dir, &dir);
    Matrix_Identity_8004639C(&mtx);
    RotMatrixY(0x5B, &mtx);
    ApplyMatrixSV(&mtx, &dir, &dir);
    radius = 0x514;
    sp[1].vy = sp[2].vy + 0x100;
    sp[0].vy = sp[2].vy - 0x3E8;
    sp[1].vx = sp[2].vx + ((dir.vx * radius) >> 12);
    sp[1].vz = sp[2].vz + ((dir.vz * radius) >> 12);
    sp[0].vx = sp[2].vx - ((dir.vx * radius) >> 12);
    sp[0].vz = sp[2].vz - ((dir.vz * radius) >> 12);
    Camera_EaseAt_80047578((s32)cam, 2, 0x10, 2);
    Camera_EaseEye_80047484((s32)cam, 2, 0x10, 2);
}

// Also called by main Mechanism_Signal_8005B8A0 (cmd 2) when the room is 0x29.
void GreatWall_HitEffect_8013D358(s16 x, s32 y, s16 z) {
    s16 pos[3];
    s16 dir[3];

    pos[0] = x;
    pos[1] = y - 0x80;
    dir[2] = -0x1000;
    pos[2] = z;
    dir[0] = 0;
    dir[1] = 0;
    Effect_SpawnRings_800702E4(pos, D_80141B54_hitRings, 1, 4, dir);
    Effect_Spawn_80069918(0x112, (SVECTOR *)pos);
}

// ---- Zako type 0x3D -------------------------------------------------------

void ZakoAI_Type3D_LandDust_8013D3BC(s16 x, s16 y, s16 z) {
    Vec3s pos;
    s16 by;
    int i;

    by = Ground_GetHeight_80043420(x, y, z) - 0x10;
    pos.x = x;
    pos.y = by;
    pos.z = z;
    Effect_SpawnRings_800702E4((s16 *)&pos, (u8 *)D_80141B00_type3DLandRings, 1, 4, (s16 *)0);

    for (i = 0x18; i >= 0; i--) {
        D_800AE9D0_rand1 = (D_800AE9D0_rand1 * 5) + 1;
        pos.x = x + (((D_800AE9D0_rand1 >> 8) - 0x80) * 2);
        D_800AE9D0_rand1 = (D_800AE9D0_rand1 * 5) + 1;
        pos.y = by + (D_800AE9D0_rand1 >> 0xB);
        D_800AE9D0_rand1 = (D_800AE9D0_rand1 * 5) + 1;
        pos.z = z + (((D_800AE9D0_rand1 >> 8) - 0x80) * 2);
        Effect_Spawn_80069918(0x16, (SVECTOR *)&pos);
    }
}

// ---- Zako type 0x0D -------------------------------------------------------

void ZakoAI_Type0D_MoveShot_8013D4F0(Zako *z) {
    SVECTOR pos;

    if (z->unk8F != 0) {
        z->unk8F = z->unk8F + 1;
        z->unkBC = z->unkBC + z->velX;
        z->unkBE = z->unkBE + z->velY;
        z->unkC0 = z->unkC0 + z->velZ;
        pos.vx = z->unkBC;
        pos.vy = z->unkBE;
        pos.vz = z->unkC0;
        Effect_SpawnPuffStill_8006D5C8(&pos);
        z->hit[0] = ((s32 (*)(Zako *, s32, s32, s32, s32, s32, s32))Zako_AddHitSphereNear_80058240)(z, 0x50, pos.vx, pos.vy, pos.vz, z->attack, z->collFlags);

        if (z->unk8F >= 0x33) {
            z->unk8F = 0;
        }
    }
}

void ZakoAI_Type0D_FireShot_8013D5C0(Zako *z) {
    if (!((z->flags.w >> 2) & 1)) {
        if (z->anim == 2) {
            if (z->animFrame == z->animTable[z->anim * 2] + 7) {
                z->velX = ((z->dir.vx * 0xF) >> 0xB);
                z->velY = ((z->dir.vy * 0xF) >> 0xB);
                z->velZ = ((z->dir.vz * 0xF) >> 0xB);
                z->unkBC = z->posX + (z->velX * 2);
                z->unkBE = z->posY + (z->velY * 2);
                z->unkC0 = z->posZ + (z->velZ * 2);
                Obj_PlaySE_80055424(z, 0x4D);
                z->unk8F = 1;
                z->flags.w |= 1;
            }
        }
    }
}

s32 ZakoAI_Type0D_PlayerInRange_8013D6BC(Zako *z) {
    return Zako_IsPlayerOutOfRange_8005656C(z, z->homeX, z->posY, z->homeZ, z->searchRadius) == 0;
}

void ZakoAI_Type0D_StartAttack_8013D6F0(Zako *z) {
    if (ZakoAI_Type0D_PlayerInRange_8013D6BC(z) != 0) {
        z->state = 2;
        z->anim = 1;
        z->animFrame = ((Type0DStartAttackSub8013D6F0 *)z->animTable)->anim1Start;
        Obj_PlaySE_80055424(z, 0x62);
        z->unk8F = 0;
    }
}

void ZakoAI_Type0D_AimAtPlayer_8013D744(Zako *z) {
    SVECTOR *vec;

    z->dir.vx = D_800EC2A0_player.posX - z->posX;
    z->dir.vy = D_800EC2A0_player.posY - z->posY;
    z->dir.vz = D_800EC2A0_player.posZ - z->posZ;
    vec = &z->dir;
    VectorNormalSS(vec, vec);
}

void ZakoAI_Type0D_Update_8013D7AC(Zako *z) {
    u16 homeY;
    int state;
    int anim;

    if (z->flags.bits.init == 0) {
        z->shadowSize = 0x32;
        z->turnSpeed = 0x5B;
        z->radius = 0x3C;
        z->attack = 0x201;
        z->collFlags = -0x7DFE;
        z->height = 0x64;
        z->hitAnim = 3;
        z->drops = 5;
        z->countdown = 0;
        z->anim = 0;
        homeY = z->homeY - 0xC8;
        z->homeY = homeY;
        z->posY = (s16) homeY;
        z->flags.bits.rotMode = 2;
        z->animFrame = ((AnimEntry *)z->animTable)[0].start;
        z->flags.bits.init = 1;
    }

    Zako_EmptyStub_80058154(z, z->radius);
    ZakoAI_Type0D_AimAtPlayer_8013D744(z);
    state = z->state;
    switch (state) {
    case 1:
        if (z->countdown == 0) {
            ZakoAI_Type0D_StartAttack_8013D6F0(z);
        }

        if (z->animFrame >= ((AnimEntry *)z->animTable)[z->anim].end) {
            if (z->countdown != 0) {
                z->countdown = z->countdown - 1;
            }
        }
        break;
    case 2:
        ZakoAI_Type0D_FireShot_8013D5C0(z);
        anim = z->anim;
        if (z->animFrame >= ((AnimEntry *)z->animTable)[anim].end) {
            if (anim == state) {
                z->state = 1;
                z->anim = 0;
                z->animFrame = ((AnimEntry *)z->animTable)[0].start;
                z->countdown = 5;
            } else {
                z->anim = state;
                z->animFrame = ((AnimEntry *)z->animTable)[2].start;
            }
        }
        break;
    }

    ZakoAI_Type0D_MoveShot_8013D4F0(z);
    Zako_PlayCycleSE_80054240(z);
}

// ---- Zako type 0x45 -------------------------------------------------------

void ZakoAI_Type45_AddHitSphere_8013D98C(Zako *z) {
    Zako_AddHitSphereNear_80058240(z, 0x12C, (s16)z->posX, (s16)(z->posY - 0x12C), (s16)z->posZ, 0xA01, 0x200);
}

void ZakoAI_Type45_Update_8013D9D8(Zako *obj) {
    if (!((obj->flags.w >> 3) & 1)) {
        obj->shadowSize = 0x190;
        obj->velZ = 0;
        obj->velY = 0;
        obj->velX = 0;
        obj->unk8F = 0;
        obj->radius = 1;
        obj->height = 0x320;
        obj->collFlags = -0x7EFD;
        obj->attack = 1;
        obj->orbitAngle = 0;
        obj->flags.w &= ~0x1000;
        obj->pathIdx = 1;
        obj->flags.w &= ~0x40;
        Zako_WarpToPathPoint_80058658(obj, 0);
        Zako_FacePathPoint_8005868C(obj, 1);
        obj->velY = 0x64;
        obj->homeY = obj->posY;
        obj->posY += 0x3E8;
        obj->state = 1;
        obj->anim = 0;
        obj->animFrame = ((Entry *)obj->animTable)[0].start;
        obj->flags.w |= 8;
    }

    Zako_EmptyStub_80058154(obj, obj->radius);

    switch (obj->state) {
    case 1:
        obj->velY -= 7;
        obj->posY += obj->velY;
        if (obj->homeY >= obj->posY) {
            obj->posY = obj->homeY;
            obj->state = 2;
            obj->anim = 1;
            obj->animFrame = ((Entry *)obj->animTable)[1].start;
        }

        ZakoAI_Type45_AddHitSphere_8013D98C(obj);
        break;
    case 2:
        ZakoAI_Type45_AddHitSphere_8013D98C(obj);

        if (obj->animFrame >= ((Entry *)obj->animTable)[obj->anim].end) {
            obj->loopSE = Sound_AddLoopEntry_8008850C(0x707C, 0x1000, &obj->posX);
            obj->state = 3;
            obj->anim = 2;
            obj->animFrame = ((Entry *)obj->animTable)[2].start;
        }
        break;
    case 3:
        Zako_FollowPath_800585F0(obj, 0x28, 0, 1);

        if (obj->pathIdx == 0) {
            obj->state = 4;
            obj->velY = 0;
            obj->turnLeft = 0;
            Obj_Countdown_800558AC(obj, 0x14);
        } else {
            Obj_ApplyVelocity_80055510(obj);
        }

        ZakoAI_Type45_AddHitSphere_8013D98C(obj);
        break;
    case 4:
        obj->velY += 8;
        Obj_ApplyVelocity_80055510(obj);

        if (Obj_Countdown_800558AC(obj, -1) == 0) {
            Sound_FreeLoopSlot_800881F8(obj->loopSE);
            D_800E7860_zakoGen.live--;
            Zako_Kill_80051EB8(obj, 0);
        }
        break;
    }
}

// ---- Zako type 0x3D -------------------------------------------------------

void ZakoAI_Type3D_Update_8013DC64(Zako *e) {
    s32 state;
    u32 flags;
    u16 frame;
    u16 base;

    if (!((e->flags.w >> 3) & 1)) {
        e->attack = 1;
        e->collFlags = -0x7DFD;
        e->radius = 0xC8;
        e->shadowSize = 0xC8;
        e->anim = 0;
        e->flags.w &= ~0x1000;
        e->animFrame = ((AnimEntry *)e->animTable)->start;
        e->flags.w |= 8;
    }

    Zako_EmptyStub_80058154(e, e->radius);
    state = e->state;
    switch (state) {
    case 1:
        if (e->animFrame >= ((AnimEntry *)e->animTable)[e->anim].end) {
            e->state = 2;
            e->anim = state;
            e->animFrame = ((AnimEntry *)e->animTable)[1].start;
            Obj_PlaySE_80055424(e, 0x79);
            e->flags.w &= ~1;
            e->hit[0] = ((s32 (*)(Zako *, s32, s32, s32, s32, s32, s32))Zako_AddHitSphereNear_80058240)(e, 0xFA, (s16)e->posX, (s16)e->posY, (s16)e->posZ, 0xA01, 0x203);
            ZakoAI_Type3D_LandDust_8013D3BC((s16)e->posX, (s16)e->posY, (s16)e->posZ);
        }
        break;
    case 2:
        if (Zako_PopHitResult_8005830C(e, 0) == 6) {
            e->flags.w |= 1;
        }

        flags = e->flags.w;
        if (!(flags & 1)) {
            base = ((AnimEntry *)e->animTable)[e->anim].start;
            frame = e->animFrame;
            if (frame == base + 1) {
                e->flags.w = flags | 0x4002;
                Zako_EnableCollision_80051DEC(e);
            } else if (frame == base + 0x2A) {
                Zako_DisableCollision_80051E54(e);
                e->flags.w &= ~0x4000;
                e->flags.w &= ~2;
            }
        }

        if (e->animFrame >= ((AnimEntry *)e->animTable)[e->anim].end) {
            Zako_Kill_80051EB8(e, 0);
            D_800E7860_zakoGen.live--;
        }
        break;
    }
}

// ---- Zako type 0x34 -------------------------------------------------------

void ZakoAI_Type34_AttackNear_8013DE8C(Zako *actor)
{
    if (actor->anim == 4) {
        if (actor->animFrame == actor->animTable[actor->anim * 2 + 1]) {
            actor->anim = 2;
            actor->animFrame = actor->animTable[4];
        }
    } else if (Player_WithinXZ_80057114(actor->posX, actor->posZ, 200)) {
        actor->anim = 4;
        actor->animFrame = actor->animTable[8];
    }

    Zako_AddHitSphereNear_80058240(actor, 100, (short)actor->posX, actor->rootTrans[1],
                  (short)actor->posZ, 1, 0x202);
}

void ZakoAI_Type34_Patrol_8013DF50(Zako *z) {
    s32 len;
    s32 idx;
    s32 cur;

    if (Zako_MoveToPathPoint_80058420(z, z->pathIdx, 1, 0x32) != 0) {
        if ((z->flags.w >> 6) & 1) {
            idx = z->pathIdx;
            if ((idx & 0xFF) == 0) {
                z->pathIdx = idx + 1;
                z->state = 4;
                z->anim = 3;
                z->flags.w &= ~0x40;
                z->animFrame = ((Unk88 *)z->animTable)->anim3Start;
                return;
            }

            z->pathIdx = idx - 1;
        } else {
            len = z->pathLen;
            cur = z->pathIdx;
            if (cur == len - 1) {
                z->pathIdx = len - 2;
                z->state = 4;
                z->anim = 3;
                z->flags.w |= 0x40;
                z->animFrame = ((Unk88 *)z->animTable)->anim3Start;
                return;
            }

            z->pathIdx = cur + 1;
        }
    }

    Obj_ApplyVelocity_80055510(z);
}

s32 ZakoAI_Type34_SeesPlayer_8013E044(Zako *z) {
    s32 seen;

    seen = 0;

    if (Player_WithinXZ_80057114(z->posX, z->posZ, 0x1200) != 0) {
        seen = Zako_IsInViewCone_800565E4(z, 0x5A, 0xB50,
                               (s16) (D_800EC2A0_player.posX - z->posX),
                               (s16) (D_800EC2A0_player.posZ - z->posZ)) != 0;
    }

    return seen;
}

void ZakoAI_Type34_Update_8013E0D0(Zako *z) {
    s16 *p;
    s16 *q;
    u32 r;
    Entry *e;

    if (((z->flags.w >> 3) & 1) == 0) {
        z->shadowSize = 0x32;
        z->turnSpeed = 0x16;
        e = ((Entry *)z->animTable);
        // four nested do/while(0) (fewer is not enough): keep z->path loaded here and reloaded for q; needed for the byte match
        do { do { do { do { p = ((s16 *)z->path); } while (0); } while (0); } while (0); } while (0);
        z->pathIdx = 0;
        z->anim = 0;
        z->animFrame = e->start;
        z->posX = p[0];
        z->posY = p[1];
        z->posZ = p[2];
        q = ((s16 *)z->path);
        Obj_TurnToward_8005687C(z, q[4] - z->posX, q[6] - z->posZ, 0, z->turnSpeed);
        z->flags.w |= 8;
    }

    switch (z->state) {
    case 1:
        if (ZakoAI_Type34_SeesPlayer_8013E044(z)) {
            z->state = 2;
            z->anim = 1;
            z->animFrame = ((Entry *)z->animTable)[1].start;
        }
        break;
    case 2:
        if (z->animFrame >= ((Entry *)z->animTable)[z->anim].end) {
            z->state = 3;
            z->anim = 2;
            z->animFrame = ((Entry *)z->animTable)[2].start;
        }
        break;
    case 3:
        ZakoAI_Type34_AttackNear_8013DE8C(z);
        ZakoAI_Type34_Patrol_8013DF50(z);

        if (Obj_Countdown_800558AC(z, -1) == 0) {
            { s32 *tb = D_80141BA8_type34Se; r = D_800AE9D0_rand1 * 5 + 1; D_800AE9D0_rand1 = r; Obj_PlaySE_80055424(z, tb[(r >> 8) & 1]); }
            D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1;
            Obj_Countdown_800558AC(z, (D_800AE9D0_rand1 >> 11) + 0x1E);
        }
        break;
    case 4:
        if (z->animFrame >= ((Entry *)z->animTable)[z->anim].end) {
            z->state = 5;
            z->anim = 0;
            z->animFrame = ((Entry *)z->animTable)->start;
            Obj_TurnToward_8005687C(z, -z->dir.vx, -z->dir.vz, 0, z->turnSpeed);
        }
        break;
    case 5:
        if (z->turnLeft == 0) {
            z->state = 1;
        }
        break;
    }
}

// ---- Zako type 0x25 -------------------------------------------------------

void ZakoAI_Type25_BuzzSE_8013E358(Zako *z) {
    if (Player_WithinXZ_80057114(z->posX, z->posZ, 0x800) != 0) {
        if ((D_800EC410_game.frame & 3) == 0) {
            Obj_PlaySE_80055424(z, 0x12);
        }
    }
}

void ZakoAI_Type25_Fire_8013E3AC(Zako *z) {
    SVECTOR pos;

    pos.vx = z->posX + ((z->dir.vx * 65) >> 10);
    pos.vy = z->posY + 0x64;
    pos.vz = z->posZ + ((z->dir.vz * 65) >> 10);
    EnemyShot_Spawn_80059324(&pos, z, 0xA, 1);
    Obj_PlaySE_80055424(z, 0x64);
    Effect_Spawn_80069918(7, &pos);
}

s32 ZakoAI_Type25_ClampMag_8013E43C(s32 value, s32 limit) {
    s32 magnitude;

    magnitude = abs(value);
    if (limit >= magnitude) {
        return value;
    }

    if (value > 0) {
        return limit;
    }

    return -limit;
}

void ZakoAI_Type25_Accelerate_8013E46C(s16 *vel, s16 *out, s32 delta, s32 maxVel, s32 step) {
    s16 v;

    *vel = v = *vel + ZakoAI_Type25_ClampMag_8013E43C(delta, step);
    if (v > maxVel) {
        *vel = maxVel;
    } else if (v < -maxVel) {
        *vel = -maxVel;
    }

    *out = *vel;

    if (*vel < 0) {
        *vel = *vel + 1;
    } else if (*vel > 0) {
        *vel = *vel - 1;
    }
}

void ZakoAI_Type25_BobToY_8013E51C(Zako* self, s32 targetY) {
    s32 bob;

    bob = (rsin((s32) ((D_800EC410_game.frame % 60) * 4096 / 60)) * 50) >> 12;
    ZakoAI_Type25_Accelerate_8013E46C(&self->unkA8, &self->velY, targetY - self->posY + bob, 0x14, 4);
}

void ZakoAI_Type25_StartOrbit_8013E5C4(Zako *z) {
    z->state = 1;
    z->anim = 0;
    z->animFrame = *z->animTable;
    z->turnSpeed = 0x5B;
    Obj_Countdown_800558AC(z, 0x3C);
}

s32 ZakoAI_Type25_CheckGiveUp_8013E604(Zako *z) {
    Player *p;

    if (Math_InSquareXZ_80056E9C(z->posX - z->homeX, z->posZ - z->homeZ, z->areaRadius + 0x400) != 0) {
        p = &D_800EC2A0_player;
        if (Zako_GetGroundY_80056C78(z, 0, 0, 0) >= p->posY) {
            if (z->homeY < p->posY) {
                return 0;
            }
        }
    }

    ZakoAI_Type25_StartOrbit_8013E5C4(z);
    return 1;
}

void ZakoAI_Type25_RampSpeed_8013E6A8(s16 *speed, s32 maxSpeed, s32 accel) {
    if (accel != 0) {
        if (*speed < maxSpeed * 8) {
            *speed += 10;
        }
    } else {
        *speed -= 5;
        if (*speed < 0) {
            *speed = 0;
        }
    }
}

void ZakoAI_Type25_Chase_8013E6F8(Zako *z) {
    s32 dx;
    s32 dz;
    s32 limit;

    limit = 0x9C3F;
    dx = D_800EC2A0_player.posX - z->posX;
    dz = D_800EC2A0_player.posZ - z->posZ;
    if (((dx * dx) + (dz * dz)) <= limit) {
        ZakoAI_Type25_RampSpeed_8013E6A8((u16 *)&z->scaleZ, 0x14, 0);

        if (z->state != 5) {
            z->state = 5;
            Obj_Countdown_800558AC(z, 0x3C);
        }
    } else {
        ZakoAI_Type25_RampSpeed_8013E6A8((u16 *)&z->scaleZ, 0x14, 1);
        Obj_TurnToward_8005687C(z, dx, dz, 0, z->turnSpeed);
    }

    Zako_SetForwardVel_80056220(z, (s32) ((u16)z->scaleZ << 0x10) >> 0x13);
}

void ZakoAI_Type25_Update_8013E7E8(Zako *actor) {
    Player *ptr;

    if (((actor->flags.w >> 3) & 1) == 0) {
        actor->attack = 1;
        actor->collFlags = 0x103;
        actor->shadowSize = 0x32;
        actor->radius = 0x96;
        actor->height = 0x82;
        actor->turnSpeed = 0x5B;
        actor->hitAnim = 2;
        actor->drops = 5;
        actor->unkA8 = 0;
        Zako_InitOrbit_80055F3C(actor, 0xC);
        ZakoAI_Type25_StartOrbit_8013E5C4(actor);
        actor->flags.w |= 8;
    }

    Zako_EmptyStub_80058154(actor, actor->radius);
    ZakoAI_Type25_BuzzSE_8013E358(actor);

    switch (actor->state) {
    case 1:
        Zako_OrbitHome_80055E8C(actor, 0xC);
        ZakoAI_Type25_BobToY_8013E51C(actor, actor->homeY);
        Obj_ApplyVelocity_80055510(actor);

        if (Obj_Countdown_800558AC(actor, -1) == 0) {
            if (Player_WithinXZ_80057114(actor->posX, actor->posZ, 0x500) != 0) {
                ptr = &D_800EC2A0_player;
                if (Zako_GetGroundY_80056C78(actor, 0, 0, 0) >= ptr->posY) {
                    if (actor->posY < ptr->posY) {
                        actor->state = 2;
                        actor->scaleZ = 0;
                    }
                }
            }
        }
        break;
    case 2:
        ZakoAI_Type25_Chase_8013E6F8(actor);
        ZakoAI_Type25_BobToY_8013E51C(actor, D_800EC2C8_playerPosY - 0x200);
        Obj_ApplyVelocity_80055510(actor);
        ZakoAI_Type25_CheckGiveUp_8013E604(actor);
        break;
    case 5:
        ZakoAI_Type25_Chase_8013E6F8(actor);
        ZakoAI_Type25_BobToY_8013E51C(actor, D_800EC2C8_playerPosY - 0x200);
        Obj_ApplyVelocity_80055510(actor);

        if (ZakoAI_Type25_CheckGiveUp_8013E604(actor) == 0) {
            if (Obj_Countdown_800558AC(actor, -1) == 0) {
                if (actor->anim == 1) {
                    if (actor->animFrame == ((AnimEntry *)actor->animTable)[actor->anim].start + 0x13) {
                        ZakoAI_Type25_Fire_8013E3AC(actor);
                    }

                    if (actor->animFrame >= ((AnimEntry *)actor->animTable)[actor->anim].end) {
                        ZakoAI_Type25_StartOrbit_8013E5C4(actor);
                    }
                } else {
                    if (actor->animFrame >= ((AnimEntry *)actor->animTable)[actor->anim].end) {
                        actor->anim = 1;
                        actor->animFrame = ((AnimEntry *)actor->animTable)[1].start;
                    }
                }
            }
        }
        break;
    }
}

// ---- Zako type 0x19 -------------------------------------------------------

void ZakoAI_Type19_StartLoopSE_8013EA9C(Zako *obj) {
    if (obj->loopSE == -1) {
        obj->loopSE = Sound_AddLoopEntry_8008850C(0x705D, 0x1000, &obj->posX);
    }
}

void ZakoAI_Type19_StopLoopSE_8013EADC(Zako *z) {
    s8 slot;

    slot = z->loopSE;
    if (slot != -1) {
        Sound_FreeLoopSlot_800881F8(slot);
    }

    z->loopSE = -1;
}

void ZakoAI_Type19_StartColumnEffect_8013EB20(Zako *z) {
    SVECTOR fxPos;
    SVECTOR pos;

    memset(&pos, 0, 8);
    pos.vx = z->posX;
    pos.vy = z->posY;
    pos.vz = z->posZ;
    fxPos = pos;
    Effect_StartLightColumn_8006B37C(&fxPos);
}

void ZakoAI_Type19_Update_8013EB9C(Zako *z) {
    s32 state;

    if (!((z->flags.w >> 3) & 1)) {
        z->radius = 0xFA;
        z->height = 0x200;
        z->loopSE = -1;
        z->state = 1;
        z->shadowSize = 0;
        z->anim = 0;
        z->flags.w &= ~0x1000;
        z->animFrame = ((AnimEntry *)z->animTable)->start;
        Zako_DisableCollision_80051E54(z);
        Zako_SetTypeModel_80052058(z, 0x84);
        z->scaleX = 0;
        z->flags.w |= 8;
    }

    if (z->monkeySignal == 1) {
        z->state = 2;
        z->anim = 1;
        z->animFrame = ((AnimEntry *)z->animTable)[1].start;
        Zako_EnableCollision_80051DEC(z);
        Zako_SetTypeModel_80052058(z, 0x84);
        Obj_PlaySE_80055424(z, 0x5C);
    }

    z->monkeySignal = 0;
    Zako_EmptyStub_80058154(z, z->radius);
    state = z->state;
    switch (state) {
    case 1:
        break;
    case 2:
        if (z->animFrame >= ((AnimEntry *)z->animTable)[z->anim].end) {
            z->state = 3;
            z->anim = state;
            z->animFrame = ((AnimEntry *)z->animTable)[2].start;
            z->scaleX = 0x12C;
            ZakoAI_Type19_StartLoopSE_8013EA9C(z);
            ZakoAI_Type19_StartColumnEffect_8013EB20(z);
        }
        break;
    case 3:
        if (z->scaleX != 0) {
            z->scaleX--;
        } else {
            z->state = 4;
            z->anim = state;
            z->animFrame = ((AnimEntry *)z->animTable)[3].start;
            ZakoAI_Type19_StopLoopSE_8013EADC(z);
            Obj_PlaySE_80055424(z, 0x5E);
        }
        break;
    case 4:
        if (z->animFrame >= ((AnimEntry *)z->animTable)[z->anim].end) {
            z->state = 1;
            z->anim = 0;
            z->animFrame = ((AnimEntry *)z->animTable)->start;
            Zako_SetTypeModel_80052058(z, 0x19);
            Zako_DisableCollision_80051E54(z);
        }
        break;
    }
}

// ---- Mechanisms -----------------------------------------------------------

s32 Mechanism_ShuttleInit_8013EDB8(Unk8013EDB8 *self) {
    self->loopSE = -1;
    self->state = 0;
    self->unk6 = 0;
    return 0;
}

s32 Mechanism_ShuttleUpdate_8013EDD0(Obj *self) {
    RoomObj *obj;
    SVECTOR pos;
    s32 t;

    obj = &D_800EC410_game.roomObjs[self->index];

    switch (self->state) {
    case 0:
        if (obj->unk32 >= self->steps * 2 + 1) {
            t = -obj->unk2A;
            obj->unk2A = t;
            self->state = 2;
        }
        break;
    case 2:
        if (obj->unk32 == 1) {
            t = -obj->unk2A;
            obj->unk2A = t;
            self->state = 0;
        }
        break;
    }

    if (D_800EC410_game.transitionReq.b == 0x18 || D_800E69C8_camRadarView == 1) {
        pos = D_800EC410_game.cameraEye;
    } else {
        pos.vx = D_800EC2A0_player.posX;
        pos.vy = D_800EC2A0_player.posY;
        pos.vz = D_800EC2A0_player.posZ;
    }

    if (Vec_Length_80046638(pos.vx - obj->x, pos.vy - obj->y, pos.vz - obj->z) < 0x1800) {
        if (self->loopSE < 0) {
            self->loopSE = Sound_PlayLooped_800879B8(1, 0x7D);
        } else {
            Sound_SetSEPosVolume_80087C0C(0x7D, self->loopSE, 0x1800, obj);
        }
    } else if (self->loopSE >= 0) {
        Sound_StopSE_80088144(0x7D, self->loopSE);
        self->loopSE = -1;
    }

    return 0;
}

s32 Mechanism_WobbleOnHitInit_8013EFA0(UnkStruct8013EFA0 *self) {
    self->state = 0;
    self->timer = 0;
    return 0;
}

// Zako_TriggerGenerator_80052D0C(1) arms the ZAKO generator (D_800E78A2_zakoGenTrigger); this module's types 0x3D and 0x45 decrement D_800E7860_zakoGen.live when they remove themselves (0x3D at the end of its emerge animation, 0x45 after its path); in room 0x29 (generator mode 3) the hit triggers Zako_Generator3, which spawns type 0x3D in pairs (seen in PCSX-Redux, in-game tests round 14).
s32 Mechanism_WobbleOnHitUpdate_8013EFB0(Mechanism *se) {
    MATRIX mtx;
    SVECTOR rot;
    RoomObj *obj;
    s32 angle;

    angle = 0;
    obj = &D_800EC410_game.roomObjs[se->roomObj];

    switch (se->state) {
    case 0:
        if (obj->contact >= 0) {
            se->state = 1;
            se->unk6 = se->unkA;
            Sound_PlaySEAt_80087AF8(0xAC, obj);
            Camera_Shake_80048A20(0);
            GreatWall_HitEffect_8013D358(obj->x, obj->y, obj->z);
            Zako_TriggerGenerator_80052D0C(1);
        }
        break;
    case 1:
        se->unk6 = se->unk6 - 1;
        if (se->unk6 < 0) {
            se->state = 0;
            se->unk6 = 0;
        }

        angle = ((-(se->unk6 << 9) / se->unkA) *
                  rsin((se->unk6 << 13) / se->unkA)) / 4096;
        break;
    }

    if (se->unkC >= 0) {
        rot.vy = 0;
        rot.vz = 0;
        rot.vx = angle;
        RotMatrixZYX(&rot, &mtx);
        *(MATRIX *)D_800B4E24_roomModels[se->unkC].rotOrMtx = mtx;
    }

    return 0;
}

s32 Mechanism_CarriedHazardInit_8013F1C0(Unk8013F1C0 *self) {
    RoomObj *carrier;

    carrier = D_800EC410_game.roomObjs;
    self->state = 0;
    self->unk6 = 0;
    carrier += self->carrier;
    self->carrierStartX = carrier->x;
    self->carrierStartY = carrier->y;
    self->carrierStartZ = carrier->z;
    self->loopSE = Sound_PlayLooped_800879B8(1, 0xB2);
    return 0;
}

s32 Mechanism_CarriedHazardUpdate_8013F240(CarriedHazardUpdateMyActor *self, s32 arg1) {
    Vec6 box;
    RoomObj *objs;
    RoomObj *obj;
    RoomObj *carrier;
    s32 kind;

    objs = D_800EC410_game.roomObjs;
    obj = &objs[self->roomObj];
    carrier = &objs[self->carrier];
    obj->x += carrier->x - self->carrierStartX;
    obj->y += carrier->y - self->carrierStartY;
    obj->z += carrier->z - self->carrierStartZ;

    if (obj->model >= 0) {
        D_800B4E24_roomModels[obj->model].posX += carrier->x - self->carrierStartX;
        D_800B4E24_roomModels[obj->model].posY += carrier->y - self->carrierStartY;
        D_800B4E24_roomModels[obj->model].posZ += carrier->z - self->carrierStartZ;
    }

    Sound_SetSEPosVolume_80087C0C(0xB2, self->loopSE, 0x1000, obj);
    kind = 3;

    if (obj->z < D_800EC2CC_playerPosZ) {
        kind = 2;
    }

    box.x = obj->x;
    box.y = obj->y + obj->sizeY;
    box.z = obj->z;
    box.a = obj->sizeX + 0x60;
    box.b = obj->sizeY * 2;
    box.c = obj->sizeZ + 0x60;
    Mechanism_HazardBox_80091E04(kind, &box, 0x80);
    return 0;
}

s32 Mechanism_PassCaptureInit_8013F3F8(Arg0Struct *self) {
    s32 sub;
    s32 flag;
    Mechanism *entry;
    s32 idx;
    RoomObj *obj;

    sub = self->watchEntry;
    flag = 0;
    self->state = 0;
    self->inside = 0;

    if (sub >= 0) {
        entry = &D_800EC410_game.mechanisms[sub];
        flag = entry->unk6;
    }

    if (flag != 0) {
        idx = self->target;
        if (idx >= 0) {
            entry = &D_800EC410_game.mechanisms[idx];
            entry->state = 1;
            obj = &D_800EC410_game.roomObjs[entry->roomObj];
            sub = obj->model;
            if (sub >= 0) {
                D_800B4E24_roomModels[sub].areaMask = 0xFFFF;
            }

            obj->flags = (obj->flags & 0xFFF0) | 2;
        }

        idx = self->target2;
        if (idx >= 0) {
            entry = &D_800EC410_game.mechanisms[idx];
            entry->state = 1;
            obj = &D_800EC410_game.roomObjs[entry->roomObj];
            sub = obj->model;
            if (sub >= 0) {
                D_800B4E24_roomModels[sub].areaMask = 0xFFFF;
            }

            obj->flags = (obj->flags & 0xFFF0) | 2;
        }

        Camera_SetAllZonesPersistent_8004BD2C();
        self->state = 3;
    }

    return 0;
}

s32 Mechanism_PassCaptureUpdate_8013F584(Arg0 *self) {
    Mechanism *entry;
    RoomObj *obj;
    s16 idx;
    s16 objZ;
    s32 dx;
    s32 dz;
    s32 dist;
    s16 r;

    switch (self->state) {
    case 0:
        idx = self->passEntry;
        if (idx < 0) {
            break;
        }

        entry = &D_800EC410_game.mechanisms[idx];
        obj = &D_800EC410_game.roomObjs[entry->roomObj];
        dx = obj->x - D_800EC2A0_player.posX;
        objZ = obj->z;
        dz = objZ - D_800EC2A0_player.posZ;
        dist = (dx * dx) + (dz * dz);

        if (self->inside == 0) {
            r = self->radius;
            if (dist < (r * r)) {
                self->inside = 1;
            }
        } else {
            r = self->radius;
            if ((r * r) < dist) {
                if (objZ < D_800EC2A0_player.posZ) {
                    entry->state = 2;

                    if (obj->model >= 0) {
                        D_800B4E24_roomModels[obj->model].areaMask = 0xFFFF;
                    }

                    self->state = 1;
                }

                self->inside = 0;
            }
        }
        break;
    case 1:
        idx = self->watchEntry;
        if (idx < 0) {
            break;
        }

        entry = &D_800EC410_game.mechanisms[idx];
        if (entry->unk6 == 0) {
            break;
        }

        if (D_800EC410_game.playerMode != 8) {
            break;
        }

        self->state = 2;
        self->inside = 0;
        break;
    case 2:
        if (D_800EC410_game.playerMode != 0) {
            break;
        }

        idx = self->target;
        if (idx >= 0) {
            entry = &D_800EC410_game.mechanisms[idx];
            entry->state = 1;
            obj = &D_800EC410_game.roomObjs[entry->roomObj];
            if (obj->model >= 0) {
                D_800B4E24_roomModels[obj->model].areaMask = 0xFFFF;
            }

            obj->flags = (obj->flags & 0xFFF0) | 2;
        }

        idx = self->target2;
        if (idx >= 0) {
            entry = &D_800EC410_game.mechanisms[idx];
            entry->state = 1;
            obj = &D_800EC410_game.roomObjs[entry->roomObj];
            if (obj->model >= 0) {
                D_800B4E24_roomModels[obj->model].areaMask = 0xFFFF;
            }

            obj->flags = (obj->flags & 0xFFF0) | 2;
        }

        idx = self->passEntry;
        if (idx >= 0) {
            entry = &D_800EC410_game.mechanisms[idx];
            entry->state = 5;
        }

        Camera_SetAllZonesPersistent_8004BD2C();
        self->state = 3;

        if (D_800EC410_game.gameMode != 0x13) {
            EventCam_Start_8004D3BC(0);
            D_800EC410_game.freezeFlags = 7;
        }
        break;
    }

    return 0;
}

s32 Mechanism_ExtendPairInit_8013F8D4(Unk8013F8D4 *self) {
    self->scaleZ1 = 0x100;
    self->scaleZ2 = 0x100;
    self->unk14 = 1;
    self->state = 0;
    self->unk6 = 0;
    self->step = 0;
    return 0;
}

s32 Mechanism_ExtendPairUpdate_8013F8FC(Ctrl *c) {
    SVECTOR v;
    RoomObj *obj;
    s32 k;

    obj = &D_800EC410_game.roomObjs[c->roomObj];
    D_800B4E24_roomModels[c->arr[1]].posX = obj->x;
    D_800B4E24_roomModels[c->arr[1]].posY = obj->y - obj->sizeY;
    D_800B4E24_roomModels[c->arr[1]].posZ = obj->z + obj->sizeX;
    D_800B4E24_roomModels[c->arr[2]].posX = obj->x;
    D_800B4E24_roomModels[c->arr[2]].posY = obj->y - obj->sizeY;
    D_800B4E24_roomModels[c->arr[2]].posZ = obj->z - obj->sizeX;

    switch (c->state) {
    case 0:
        c->unk6 = 0x2AA;
        c->step = 0x2A;
        c->state = c->unk14;
        break;
    case 1:
    case 3:
        k = (c->state == 1) ? 3 : 4;
        c->arr[k] += c->step;
        if (c->arr[k] >= c->unk6) {
            c->arr[k] = c->unk6;

            if (k == 3) {
                c->state = 2;
            } else {
                c->state = 4;
            }
        }
        break;
    case 2:
    case 4:
        k = (c->state == 2) ? 3 : 4;
        c->arr[k] -= c->step;
        if (c->arr[k] <= 0x100) {
            c->arr[k] = 0x100;

            if (c->unk6 == 0x2AA) {
                c->state = 5;
                c->unk6 = 0x14;
                c->unk14 = k;
            } else {
                c->state = 6;
                c->unk6 = 0x23;
                c->unk14 = (k == 3) ? 3 : 1;
            }
        }
        break;
    case 5:
        if (--c->unk6 < 0) {
            c->state = (c->unk14 == 3) ? 1 : 3;
            c->unk6 = 0x1000;
            c->step = 0x199;
            Sound_PlaySEAt_80087AF8(0xAD, obj);
        }
        break;
    case 6:
        if (--c->unk6 < 0) {
            c->state = 0;
            c->unk6 = 0;
        }
        break;
    }

    GreatWall_ExtendPairHit_8013FC68((s16)c->unk6, (PosXYZ *)&D_800B4E24_roomModels[c->arr[1]].posX, -1, c->arr[3]);
    GreatWall_ExtendPairHit_8013FC68((s16)c->unk6, (PosXYZ *)&D_800B4E24_roomModels[c->arr[2]].posX, 1, c->arr[4]);
    v.vy = 0x1000;
    v.vx = 0x1000;
    v.vz = c->arr[3];
    Matrix_FromScale_800147F0(&v, D_800B4E24_roomModels[c->arr[1]].rotOrMtx);
    v.vz = c->arr[4];
    Matrix_FromScale_800147F0(&v, D_800B4E24_roomModels[c->arr[2]].rotOrMtx);
    return 0;
}

// ---- Great Wall -----------------------------------------------------------

s32 GreatWall_ExtendPairHit_8013FC68(s16 arg0, PosXYZ *pos, s32 side, s32 arg3) {
    s32 half;
    s32 zpos;
    s16 ypos;
    Actor8013 *shape;
    SVECTOR rot;

    if (arg3 != 0x100 && arg0 == 0x1000) {
        half = arg3 / 8;
        zpos = pos->z + side * half;

        if ((pos->x - 0x300) < D_800EC2A0_player.posX && D_800EC2A0_player.posX < (pos->x + 0x300)) {
            ypos = pos->y;
            if (D_800EC2A0_player.posY < (ypos + 0x40) && (ypos - 0x200) < D_800EC2A0_player.posY &&
                ((zpos - half) - 0x40) < D_800EC2A0_player.posZ && D_800EC2A0_player.posZ < (zpos + half + 0x40)) {
                rot.vx = rot.vy = 0;
                rot.vz = side << 12;
                shape = Collision_AllocShape_80072280(D_800EC2A0_player.posX, ypos, zpos, half);
                if (shape != 0) {
                    shape->rot = rot;
                    shape->x = D_800EC2A0_player.posX;
                    shape->y = D_800EC2A0_player.posY - 0x80;
                    shape->z = D_800EC2A0_player.posZ - (side << 7);
                    shape->radius = 0x80;
                    shape->unk24 = 1;
                    shape->flags = 0x202;
                    Collision_Set_80071EA4(6, shape, 0);
                    return 0;
                }
            }
        }
    }

    return 0;
}

// ---- Mechanisms -----------------------------------------------------------

// Not in any handler table or call: when the spawn entry in its +0xC field (watchEntry) reaches state 1 it sets its object's flags 0x8000, sets its own state to 2 and calls Pad_Vibrate, and if the object has a model hides it, spawns Effect_Break_8006AAC0(variant 1) debris and calls Camera_Shake(0). Mechanism_BreakOnTriggerUpdate_801412C4 is the same break except that it reads the watched entry from +8, sets state 1 and shakes the camera even without a model.
s32 Mechanism_BreakOnTriggerAltUpdate_8013FDC8(Actor *a) {
    RoomObj *obj;
    Mechanism *entry;
    s16 model;

    if (a->state == 0) {
        entry = D_800EC410_game.mechanisms + a->watchEntry;
        if (entry->state == 1) {
            obj = &D_800EC410_game.roomObjs[a->roomObj];
            obj->flags |= 0x8000;
            a->state = 2;
            ((void (*)(s32, s32, s32, Actor *))Pad_Vibrate_8001418C)(0, 1, 3, a);
            model = obj->model;
            if (model >= 0) {
                D_800B4E24_roomModels[model].areaMask = 0;
                Effect_Break_8006AAC0(obj, obj->model, 1);
                Camera_Shake_80048A20(0);
            }
        }
    }

    return 0;
}

int Mechanism_LowerOnCountInit_8013FEA4(Task *task)
{
    RoomObj *object = &D_800EC410_game.roomObjs[task->roomObj];
    Mechanism *entry;

    if (task->field14 == 0) {
        entry = &D_800EC410_game.mechanisms[task->watchEntry];
        if (entry->unk16 < task->threshold) {
            object->flags = (object->flags & 0xFFF0) | 1;
            task->state = 0;
            task->counter = 0;
        } else {
            task->state = 2;
        }
    } else {
        task->state = 2;
    }

    return 0;
}

s32 Mechanism_LowerOnCountUpdate_8013FF40(Arg *self) {
    RoomObj *obj;
    Mechanism *counter;
    s16 camId;

    obj = D_800EC410_game.roomObjs + self->roomObj;

    switch (self->state) {
    case 0:
        counter = D_800EC410_game.mechanisms + self->watchEntry;
        if ((counter->unk16 >= self->threshold) && (D_800EC410_game.playerMode == 8)) {
            self->state = 1;
        }
        break;
    case 1:
        if (D_800EC410_game.playerMode == 0) {
            obj->flags = (u16) ((obj->flags & 0xFFF0) | 2);
            self->state = 2;
            Sound_PlaySE_800878D0(0x9C, obj);
            camId = self->eventCam;
            if (camId > 0) {
                EventCam_Start_8004D3BC(camId - 1);
                D_800EC410_game.freezeFlags = 7;
            }
        }
        break;
    case 2:
        if (obj->unk32 >= ((self->steps * 2) + 1)) {
            obj->flags = (u16) ((obj->flags & 0xFFF0) | 1);
            self->state = 3;
        }
        break;
    }

    return 0;
}

s32 Mechanism_RaiseTiltInit_801400A4(Unk801400A4 *self) {
    self->state = 4;
    self->angle = 0;
    return 0;
}

s32 Mechanism_RaiseTiltUpdate_801400B8(Ent *self) {
    u8 *obj;
    s16 st;

    obj = (u8 *)D_800EC410_game.roomObjs + self->roomObj * 0x38;
    st = self->state;
    if (st != 2) {
        if ((st < 3) || (st == 4) || (st != 5)) {
            goto end;
        }

        self->angle += self->velUp;
        if (self->angle >= 0x4AB) {
            self->angle = 0x4AA;
            self->state = 2;
            ((void (*)(s32, void *, s32))Sound_PlaySEAt_80087AF8)(0xB1, obj, 2);
        }
    } else {
        self->angle -= self->velDown;
        if (self->angle < 0) {
            self->angle = 0;
            self->state = 4;
        }
    }

    GreatWall_RaiseTiltApply_8014019C((Unk8014019C_Arg *)self);
end:
    return 0;
}

// ---- Great Wall -----------------------------------------------------------

s32 GreatWall_RaiseTiltApply_8014019C(Unk8014019C_Arg *self) {
    Unk8014019C_Vec rot;

    if ((*D_800B4E24_roomModels[self->model].model & 0xF) == 3) {
        rot.y = 0;
        rot.x = 0;
        rot.z = self->angle * self->angleScale;
        RotMatrixZYX((SVECTOR *)&rot, (MATRIX *)D_800B4E24_roomModels[self->model].rotOrMtx);
        return 0;
    }

    return 0;
}

// ---- Mechanisms -----------------------------------------------------------

int Mechanism_CountGrowInit_80140224(CountGrowInitTask *task)
{
    RoomObj *object = &D_800EC410_game.roomObjs[task->roomObj];
    short x;
    short y;
    short z;
    Mechanism *entry;

    object->flags = (object->flags & 0xFFF0) | 1;
    task->state = 0;
    task->holdTimer = 0;
    task->scale = 0;
    task->loopSE = -1;
    x = object->sizeX;
    y = object->sizeY;
    z = object->sizeZ;
    object->unk32 = x;
    object->unk34 = y;
    object->unk36 = z;

    if (task->watchEntry >= 0) {
        entry = &D_800EC410_game.mechanisms[task->watchEntry];
        entry->unk6 = task->threshold;
    }

    return 0;
}

s32 Mechanism_CountGrowUpdate_801402C0(Ctl *self) {
    RoomObj *obj;
    Mechanism *counter;
    s32 count;
    u16 prev;

    count = 0;
    obj = &D_800EC410_game.roomObjs[self->roomObj];

    if (self->watchEntry >= 0) {
        counter = &D_800EC410_game.mechanisms[self->watchEntry];
        count = counter->unk16;
    }

    switch (self->state) {
    case 0:
        prev = self->scale;

        if (count < self->scale) {
            self->state = 2;
            self->scale = prev - self->decayStep;
        } else {
            self->scale = count;

            if (count >= self->threshold) {
                self->scale = self->threshold;
                self->state = 1;
                self->holdTimer = self->holdFrames;
            }
        }
        break;
    case 1:
        self->holdTimer = self->holdTimer - 1;
        if (self->holdTimer < 0) {
            self->state = 2;
        }
        break;
    case 2:
        self->scale = self->scale - self->decayStep;
        if (self->scale < count) {
            self->scale = count;

            if (count >= self->threshold) {
                self->scale = self->threshold;
                self->state = 1;
                self->holdTimer = self->holdFrames;
            } else {
                self->state = 0;
            }
        } else if (self->scale < 0) {
            self->scale = 0;
            self->state = 0;
        }
        break;
    }

    if (self->scale != 0) {
        if (self->loopSE < 0) {
            self->loopSE = Sound_PlayLooped_800879B8(1, 0x7F);
        } else {
            Sound_SetSEPosVolume_80087C0C(0x7F, self->loopSE, 0x1000, obj);
        }
    } else {
        if (self->loopSE >= 0) {
            Sound_StopSE_80088144(0x7F, self->loopSE);
            self->loopSE = -1;
        }
    }

    GreatWall_CountGrowApply_801404B0(obj, (Ctl2 *)self);
    return 0;
}

// ---- Great Wall -----------------------------------------------------------

// RoomObj (now RoomObj): sizeX = 0x06 RoomObj.sizeX; sizeY = 0x08 RoomObj.sizeY; sizeZ = 0x0A RoomObj.sizeZ; model = 0x0E RoomObj.model
s32 GreatWall_CountGrowApply_801404B0(RoomObj *obj, Ctl2 *ctl) {
    Scale scale;
    s32 val;
    s16 temp;

    temp = ctl->axis;
    if (temp == 0) {
        val = (obj->unk32 * ctl->scale) / 0x1000;
        obj->sizeX = val;
        scale.x = ctl->scale;
        scale.z = 0x1000;
        scale.y = 0x1000;
    } else if (temp == 1) {
        scale.y = 0x1000;
        scale.x = 0x1000;
        scale.z = ctl->scale;
        val = (obj->unk36 * ctl->scale) / 0x1000;
        obj->sizeZ = val;
    } else {
        scale.z = 0x1000;
        scale.x = 0x1000;
        scale.y = ctl->scale;
        val = (obj->unk34 * ctl->scale) / 0x1000;
        obj->sizeY = val;
    }

    temp = obj->model;
    if (temp >= 0) {
        Matrix_FromScale_800147F0((SVECTOR *)&scale, D_800B4E24_roomModels[temp].rotOrMtx);
    }

    return 0;
}

// ---- Mechanisms -----------------------------------------------------------

s32 Mechanism_SinkRiseInit_801405C4(Mechanism *se) {
    RoomObj *obj;
    s16 idx;

    obj = &D_800EC410_game.roomObjs[se->roomObj];
    idx = obj->model;
    if (idx >= 0) {
        *D_800B4E24_roomModels[idx].model |= 0x2000;
    }

    obj->unk32 = obj->sizeX;
    obj->unk34 = obj->sizeY;
    obj->unk36 = obj->sizeZ;

    if (se->unk8 == 0) {
        se->state = 0;
        se->unk6 = 0;
    } else {
        se->state = 2;
        se->unk6 = 0x1000;
    }

    return 0;
}

s32 Mechanism_SinkRiseUpdate_8014066C(Mechanism *se) {
    RoomObj *obj;

    obj = &D_800EC410_game.roomObjs[se->roomObj];

    switch (se->state) {
    case 0:
        se->unk6 = se->unk6 + se->unkA;
        if ((s16) se->unk6 > 0x1000) {
            se->unk6 = 0;
            se->state = 1;
        } else {
            obj->sizeY = obj->unk34 - (((s16) obj->unk34 * (s16) se->unk6) / 0x1000);

            if (obj->model >= 0) {
                D_800B4E24_roomModels[obj->model].frame = se->unk6;
            }
        }
        break;
    case 1:
        se->unk6 = se->unk6 + 1;
        if (se->unkC < (s16) se->unk6) {
            se->unk6 = 0x1000;
            se->state = 2;
            Sound_PlaySEAt_80087AF8(0xAE, obj);
        }

        obj->sizeY = 0;

        if (obj->model >= 0) {
            D_800B4E24_roomModels[obj->model].frame = 0x1000;
        }
        break;
    case 2:
        se->unk6 = se->unk6 - se->unkE;
        if ((s16) se->unk6 < 0) {
            se->unk6 = 0;
            se->state = 3;
        } else {
            obj->sizeY = obj->unk34 - (((s16) obj->unk34 * (s16) se->unk6) / 0x1000);

            if (obj->model >= 0) {
                D_800B4E24_roomModels[obj->model].frame = se->unk6;
            }
        }
        break;
    case 3:
        se->unk6 = se->unk6 + 1;
        if (se->unk10 < (s16) se->unk6) {
            se->unk6 = 0;
            se->state = 0;
            Sound_PlaySEAt_80087AF8(0xAF, obj);
        }

        obj->sizeY = obj->unk34;

        if (obj->model >= 0) {
            D_800B4E24_roomModels[obj->model].frame = 0;
        }
        break;
    }

    return 0;
}

s32 Mechanism_RevealSeqInit_8014087C(RevealSeqInitArg *self) {
    s16 ids[8];
    s16 i;
    s16 count;
    s16 idx;
    s16 model;
    RevealSeqInitEnt *e;

    ids[0] = self->objIds01 >> 8;
    ids[1] = self->objIds01 & 0xFF;
    ids[2] = self->objIds23 >> 8;
    ids[3] = self->objIds23 & 0xFF;
    ids[4] = self->objIds45 >> 8;
    ids[5] = self->objIds45 & 0xFF;
    ids[6] = self->objIds67 >> 8;
    ids[7] = self->objIds67 & 0xFF;

    i = 0;
    count = 0;

    for (; i < 8; i++) {
        idx = ids[i];
        if (idx >= 0 && idx != 0xFF) {
            e = D_800F4410_gameHi.roomObjs + idx;
            count++;
            e->flags = (e->flags & 0xFFF0) | 1;
            model = e->model + i;
            e->model = model;
            D_800B4E24_roomModels[model].areaMask = 0;
        }
    }

    self->state = 0;
    self->timer = 0;
    self->interval = self->duration / count;
    return 0;
}

s32 Mechanism_RevealSeqUpdate_801409C8(Thing *self) {
    s16 ids[8];
    s32 elapsed;
    s32 interval;
    RoomObj *obj;

    self->timer = self->timer + 1;
    if ((s16)self->timer < (s16)self->duration * 2) {
        if ((s16)self->timer >= ((s16)self->interval / 2) * 2) {
            ids[0] = self->objIds01 >> 8;
            ids[1] = (u8)self->objIds01;
            ids[2] = self->objIds23 >> 8;
            ids[3] = (u8)self->objIds23;
            ids[4] = self->objIds45 >> 8;
            ids[5] = (u8)self->objIds45;
            ids[6] = self->objIds67 >> 8;
            ids[7] = (u8)self->objIds67;
            elapsed = (s16)self->timer - ((s16)self->interval / 2) * 2;
            interval = (s16)self->interval * 2;
            if ((elapsed % interval) == 0) {
                obj = &D_800EC410_game.roomObjs[ids[elapsed / interval]];
                obj->flags = (obj->flags & 0xFFF0) | 2;
                D_800B4E24_roomModels[obj->model].areaMask = 0xFFFF;
            }
        }
    }

    return 0;
}

s32 Mechanism_RotateBarInit_80140B58(RotateBarInitArg *self) {
    s32 t;
    s32 u;
    s32 c0 = self->boxIds >> 8;
    s32 c1 = self->boxIds & 0xFF;
    s32 e0 = self->touchIds1 >> 8;
    s32 e1 = self->touchIds1 & 0xFF;
    s32 g0 = self->touchIds2 >> 8;
    s32 g1 = self->touchIds2 & 0xFF;
    RotateBarInitEntry *e;

    if (self->unkA == 0) {
        self->state = 0;
        t = c0;
        if (t >= 0) {
            e = (RotateBarInitEntry *)((u8 *)D_800EC410_game.roomObjs + t * 0x38);
            e->unk18 = (e->unk18 & 0xFFF0) | 1;
        }

        t = c1;
        if (t >= 0) {
            e = (RotateBarInitEntry *)((u8 *)D_800EC410_game.roomObjs + t * 0x38);
            e->unk18 |= 0x8000;
        }

        t = e0;
        if (t >= 0) {
            e = (RotateBarInitEntry *)((u8 *)D_800EC410_game.roomObjs + t * 0x38);
            e->unk18 = (e->unk18 & 0xFFF0) | 1;
        }

        t = e1;
        if (t >= 0) {
            e = (RotateBarInitEntry *)((u8 *)D_800EC410_game.roomObjs + t * 0x38);
            e->unk18 = (e->unk18 & 0xFFF0) | 1;
        }

        u = g0;
        if (u >= 0) {
            e = (RotateBarInitEntry *)((u8 *)D_800EC410_game.roomObjs + u * 0x38);
            e->unk18 |= 0x8000;
        }

        u = g1;
        if (u >= 0) {
            e = (RotateBarInitEntry *)((u8 *)D_800EC410_game.roomObjs + u * 0x38);
            e->unk18 |= 0x8000;
        }

        self->angle = 0;
    } else {
        self->state = 2;
        t = c0;
        if (t >= 0) {
            e = (RotateBarInitEntry *)((u8 *)D_800EC410_game.roomObjs + t * 0x38);
            e->unk18 |= 0x8000;
        }

        t = c1;
        if (t >= 0) {
            e = (RotateBarInitEntry *)((u8 *)D_800EC410_game.roomObjs + t * 0x38);
            e->unk18 = (e->unk18 & 0xFFF0) | 1;
        }

        t = e0;
        if (t >= 0) {
            e = (RotateBarInitEntry *)((u8 *)D_800EC410_game.roomObjs + t * 0x38);
            e->unk18 |= 0x8000;
        }

        t = e1;
        if (t >= 0) {
            e = (RotateBarInitEntry *)((u8 *)D_800EC410_game.roomObjs + t * 0x38);
            e->unk18 |= 0x8000;
        }

        u = g0;
        if (u >= 0) {
            e = (RotateBarInitEntry *)((u8 *)D_800EC410_game.roomObjs + u * 0x38);
            e->unk18 = (e->unk18 & 0xFFF0) | 1;
        }

        u = g1;
        if (u >= 0) {
            e = (RotateBarInitEntry *)((u8 *)D_800EC410_game.roomObjs + u * 0x38);
            e->unk18 = (e->unk18 & 0xFFF0) | 1;
        }

        self->angle = 0x400;
        RoomModel_RotateByDir_80091CE4(self->dir, self->model, 0x400);
    }

    return 0;
}

s32 Mechanism_RotateBarUpdate_80140EB0(RotateBarUpdateCtrl *ctrl) {
    RoomObj *a;
    RoomObj *b;
    RoomObj *c;
    s32 c0 = ctrl->boxIds >> 8;
    s32 c1 = ctrl->boxIds & 0xFF;
    s32 e0 = ctrl->touchIds1 >> 8;
    s32 e1 = ctrl->touchIds1 & 0xFF;
    s32 g0 = ctrl->touchIds2 >> 8;
    s32 g1 = ctrl->touchIds2 & 0xFF;

    switch (ctrl->state) {
    case 0:
        a = &D_800EC410_game.roomObjs[e0];
        b = &D_800EC410_game.roomObjs[e1];
        if (a->contact >= 0 || b->contact >= 0) {
            ctrl->state = 1;
            a->flags |= 0x8000;
            b->flags |= 0x8000;
            a = &D_800EC410_game.roomObjs[c0];
            a->flags |= 0x8000;
            ctrl->angle = 0;

            if (a->contact >= 0) {
                Sound_PlaySEAt_80087AF8(0xB4, a);
            } else {
                Sound_PlaySEAt_80087AF8(0xB4, b);
            }
        }
        break;
    case 1:
        RoomModel_RotateByDir_80091CE4(ctrl->dir, ctrl->model, ctrl->angle);
        ctrl->angle += 0x20;
        if (ctrl->angle > 0x400) {
            ctrl->state = 2;
            a = &D_800EC410_game.roomObjs[g0];
            a->flags &= 0x7FFF;
            b = &D_800EC410_game.roomObjs[g1];
            b->flags &= 0x7FFF;
            a = &D_800EC410_game.roomObjs[c1];
            a->flags &= 0x7FFF;
        }
        break;
    case 2:
        a = &D_800EC410_game.roomObjs[g0];
        b = &D_800EC410_game.roomObjs[g1];
        if (a->contact >= 0 || b->contact >= 0) {
            ctrl->state = 3;
            a->flags |= 0x8000;
            b->flags |= 0x8000;
            a = &D_800EC410_game.roomObjs[c1];
            a->flags |= 0x8000;
            ctrl->angle = 0x400;

            if (a->contact >= 0) {
                Sound_PlaySEAt_80087AF8(0xB4, a);
            } else {
                Sound_PlaySEAt_80087AF8(0xB4, b);
            }
        }
        break;
    case 3:
        RoomModel_RotateByDir_80091CE4(ctrl->dir, ctrl->model, ctrl->angle);
        ctrl->angle += 0x20;
        if (ctrl->angle > 0x800) {
            ctrl->state = 0;
            a = &D_800EC410_game.roomObjs[e0];
            a->flags &= 0x7FFF;
            b = &D_800EC410_game.roomObjs[e1];
            b->flags &= 0x7FFF;
            a = &D_800EC410_game.roomObjs[c0];
            a->flags &= 0x7FFF;
        }
        break;
    }

    return 0;
}

s32 Mechanism_BreakOnTriggerInit_80141240(Mechanism *se) {
    RoomObj *obj;
    s16 idx;

    obj = &D_800EC410_game.roomObjs[se->roomObj];

    if (se->unkA == 0) {
        se->state = 0;
    } else {
        se->state = 1;
        idx = obj->model;
        if (idx >= 0) {
            D_800B4E24_roomModels[idx].areaMask = 0;
        }

        obj->flags |= 0x8000;
    }

    return 0;
}

s32 Mechanism_BreakOnTriggerUpdate_801412C4(BreakOnTriggerUpdateArg0 *self) {
    RoomObj *obj;
    Mechanism *trigger;
    s32 trigState;

    obj = &D_800EC410_game.roomObjs[self->roomObj];

    if (self->state == 0) {
        trigger = &D_800EC410_game.mechanisms[self->watchEntry];
        trigState = trigger->state;
        if (trigState == 1) {
            Camera_Shake_80048A20(0);
            Pad_Vibrate_8001418C(0, 1, 3);
            self->state = trigState;
            obj->flags |= 0x8000;

            if (obj->model >= 0) {
                D_800B4E24_roomModels[obj->model].areaMask = 0;
                Effect_Break_8006AAC0(obj, obj->model, 1);
            }
        }
    }

    return 0;
}

s32 Mechanism_TriggeredMoveUpdate_801413AC(Mechanism *se) {
    RoomObj *obj;
    s16 state;

    obj = &D_800EC410_game.roomObjs[se->roomObj];
    state = se->state;
    if (state == 1) {
        if (obj->unk32 == state) {
            se->unk8 = Sound_PlayLooped_800879B8(0, 0x7C);
        }

        if (obj->unk32 >= (se->unkC * 2) + 1) {
            obj->flags = (obj->flags & 0xFFF0) | 1;
            se->state = 2;
            Sound_StopSE_80088144(0x7C, se->unk8);
        }
    }

    return 0;
}

s32 Mechanism_RiseOnSignalInit_8014146C(RiseOnSignalInitArg *self) {
    RoomObj *obj;
    Mechanism *signal;

    obj = &D_800EC410_game.roomObjs[self->roomObj];
    obj->baseX = obj->x;
    obj->baseY = obj->y;
    obj->baseZ = obj->z;
    signal = &D_800EC410_game.mechanisms[self->watchEntry];
    if (signal->state == 3) {
        self->state = 2;

        if (obj->model >= 0) {
            D_800B4E24_roomModels[obj->model].posY -= obj->sizeY;
        }

        obj->y -= obj->sizeY;
    } else {
        self->state = 0;
        self->raised = 0;
    }

    return 0;
}

s32 Mechanism_RiseOnSignalUpdate_80141538(EntityA *self) {
    RoomObj *obj;
    Mechanism *signal;
    s16 newY;

    obj = &D_800EC410_game.roomObjs[self->roomObj];

    switch (self->state) {
    case 0:
        signal = &D_800EC410_game.mechanisms[self->watchEntry];
        if (signal->state == 2) {
            self->state = 1;
            self->raised = 0;
        }
        break;
    case 1:
        self->raised += 0x20;
        if (obj->sizeY < self->raised) {
            self->raised = obj->sizeY;
            self->state = 2;
            ((void (*)(s32))Sound_PlaySE_800878D0)(0x81);
        }

        newY = obj->baseY - self->raised;
        obj->y = newY;

        if (obj->model >= 0) {
            D_800B4E24_roomModels[obj->model].posY = newY;
        }
        break;
    case 2:
        break;
    }

    return 0;
}

s32 Mechanism_SegmentLiftUpdate_8014164C(SegmentLiftUpdateObj *self) {
    RoomObj *obj;
    s16 idx;

    idx = self->index;
    obj = &D_800EC410_game.roomObjs[idx];

    switch (self->state) {
    case 0:
        if ((D_800EC2F8_playerFloorObj == idx) && (D_800EC410_game.playerMode == 6) && (self->riderLatch == 0)) {
            obj->flags = (obj->flags & 0xFFF0) | 2;
            self->riderLatch = 1;
            self->state = 1;
            self->unk12 = obj->x;
            self->unk14 = obj->y;
            self->unk16 = obj->z;
            self->loopSE = Sound_PlayLooped_800879B8(1, 0xB5);
        } else if ((D_800EC2F8_playerFloorObj < 0) && (self->riderLatch != 0)) {
            self->riderLatch = 0;
        }
        break;
    case 1:
        if (obj->unk32 >= ((self->steps * 2) + 1)) {
            obj->flags = (obj->flags & 0xFFF0) | 1;
            self->state = 2;
            Sound_StopSE_80088144(0xB5, self->loopSE);
            self->riderLatch = (D_800EC2F8_playerFloorObj == self->index);
        } else {
            Sound_SetSEPosVolume_80087C0C(0xB5, self->loopSE, 0x1000, obj);
        }
        break;
    case 2:
        if ((D_800EC2F8_playerFloorObj == idx) && (D_800EC410_game.playerMode == 6) && (self->riderLatch == 0)) {
            obj->flags = (obj->flags & 0xFFF0) | 2;
            self->state = 3;
            self->riderLatch = 1;
            self->unk12 = obj->x;
            self->unk14 = obj->y;
            self->unk16 = obj->z;
            self->loopSE = Sound_PlayLooped_800879B8(1, 0xB5);
        } else if ((D_800EC2F8_playerFloorObj < 0) && (self->riderLatch != 0)) {
            self->riderLatch = 0;
        }
        break;
    case 3:
        if (obj->unk32 == 1) {
            obj->flags = (obj->flags & 0xFFF0) | 1;
            self->state = 0;
            Sound_StopSE_80088144(0xB5, self->loopSE);
            self->riderLatch = (D_800EC2F8_playerFloorObj == self->index);
        } else {
            Sound_SetSEPosVolume_80087C0C(0xB5, self->loopSE, 0x1000, obj);
        }
        break;
    }

    return 0;
}

s32 Mechanism_StepPlatformUpdate_80141874(StepPlatformUpdateArg *self) {
    RoomObj *obj;
    s16 idx;

    idx = self->roomObj;
    obj = &D_800EC410_game.roomObjs[idx];

    switch (self->state) {
    case 0:
        if ((D_800EC2F8_playerFloorObj == idx) && (self->riderLatch == 0)) {
            obj->flags = (obj->flags & 0xFFF0) | 2;
            self->riderLatch = 1;
            self->state = 1;
            self->unk12 = obj->x;
            self->unk14 = obj->y;
            self->unk16 = obj->z;
            Sound_PlaySEAt_80087AF8(0x9C, obj);
            break;
        }

        if ((D_800EC2F8_playerFloorObj < 0) && (self->riderLatch != 0)) {
            self->riderLatch = 0;
        }
        break;
    case 1:
        if (obj->unk32 == 0xB5) {
            Sound_PlaySEAt_80087AF8(0x9C, obj);
        }

        if (obj->unk32 >= ((self->steps * 2) + 1)) {
            obj->flags = (obj->flags & 0xFFF0) | 1;
            self->state = 2;
            // shares case 3's latch update; a copy here compiles differently -- needed for the byte match
            goto block_24;
        }
        break;
    case 2:
        if ((D_800EC2F8_playerFloorObj == idx) && (self->riderLatch == 0)) {
            obj->flags = (obj->flags & 0xFFF0) | 2;
            self->state = 3;
            self->riderLatch = 1;
            self->unk12 = obj->x;
            self->unk14 = obj->y;
            self->unk16 = obj->z;
            break;
        }

        if ((D_800EC2F8_playerFloorObj < 0) && (self->riderLatch != 0)) {
            self->riderLatch = 0;
        }
        break;
    case 3:
        if (obj->unk32 == 0xDD) {
            Sound_PlaySEAt_80087AF8(0x9C, obj);
        }

        if (obj->unk32 == 1) {
            obj->flags = (obj->flags & 0xFFF0) | 1;
            self->state = 0;
            Sound_PlaySEAt_80087AF8(0x9C, obj);
block_24:
            self->riderLatch = (D_800EC2F8_playerFloorObj == self->roomObj);
        }
        break;
    }

    return 0;
}
