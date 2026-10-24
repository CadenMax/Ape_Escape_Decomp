// tv_tower_rooms3f_43.c: TV Tower rooms 0x3F-0x43: their enemies, mechanisms and the tank, 0x8013D000-0x801440C4,
// Mechanism_CountEventInit_8013D000 .. TVTower_BoatIdle_80143F38 in address order (93 functions). One of the
// developers' original files, recovered from the link layout: it opens the module, at its load address; it runs to
// the end of the module's code, where the data begins (build/tu-map/bns.tsv). Every object starts 16-aligned here,
// so only 27 of its function starts could begin an object unseen (16-aligned, no padding before them); none of them
// shows anything either way, so it is one file as far as the layout shows. The file name is ours: no string in the
// module names a source file. It builds in 2 parts (docs/build.md), because no single setting of this build
// reproduces the whole file: most of it with GCC 2.8.1 -O2 -G0 -mhard-float and gas; TVTower_TankCamBoard_8013F000:
// GCC 2.8.1 -O2 -G0 with maspsx.
#include "ctx.h"
#include "game.h"
#include "roomobj.h"
#include "roommodel.h"
#include "player.h"
#include "zako.h"
#include "zakoshots.h"
#include "inline_n.h"
#include "vehicle.h"
#include "pad.h"
#include "camera.h"

#define RND() (D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1)

#define RAND() (D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1)

#define CLAMP(x, lo, hi) ((x) < (lo) ? (lo) : ((x) > (hi) ? (hi) : (x)))

typedef struct {
    s16 type;                           // 0x00 Mechanism.type
    s16 state;                          // 0x02 Mechanism.state; 0x02 Mechanism.state: 0 waiting, 1 count reached, 2 fired
    s16 roomObj;                        // 0x04 Mechanism.roomObj
    s16 unk6;
    s16 watchEntry;                     // spawn entry whose count is compared with threshold
    s16 threshold;                      // the count must exceed this
    s16 eventCam;                       // event camera number + 1 (0 = none); event camera number + 1 (0 = none); started by the Update
    s16 target1;                        // first spawn entry triggered
    s16 target2;                        // second spawn entry triggered
} Arg8013D08C;

typedef struct Slot8013D08C {
    char pad0[0x16];
    s16 count;                          // 0x16 Mechanism.unk16
} Slot8013D08C;

typedef struct EntA {
    s16 type;                           // 0x00 Mechanism.type
    s16 state;                          // 0x02 Mechanism.state
    s16 roomObj;                        // 0x04 Mechanism.roomObj
    s16 offsetY;                        // y offset added to startY
    s16 watchEntry;                     // spawn entry whose state starts the move
    s16 unkA;
    s16 model;                          // room model moved and hidden (D_800B4E24_roomModels index)
} EntA;

typedef struct SinkAndHideUpdateActor {
    s16 type;                           // 0x00 Mechanism.type
    s16 state;                          // 0x02 Mechanism.state
    s16 roomObj;                        // 0x04 Mechanism.roomObj
    u16 offsetY;                        // y offset added to startY
    s16 watchEntry;                     // spawn entry whose state 1 starts the move
    u16 startY;                         // the model's posY when the move started
    s16 model;                          // room model moved and hidden (D_800B4E24_roomModels index)
    u16 stepY;                          // added to offsetY per frame
    s16 maxOffsetY;                     // once offsetY passes it the model is hidden
} SinkAndHideUpdateActor;

typedef struct Actor {
    s16 type;                           // 0x00 Mechanism.type
    s16 state;                          // 0x02 Mechanism.state
    s16 roomObj;                        // 0x04 Mechanism.roomObj
    s16 unk6;
    s16 watchEntry;                     // spawn entry whose state 1 swaps the model
    s16 unkA;
    s16 model;                          // room model swapped (D_800B4E24_roomModels index, < 0 = none)
    s16 mesh;                           // table mesh bound to it; < 0 hides the model instead
} Actor;

typedef struct {
    short type, state, object, counter; // 0x00 Mechanism.type
    short entries[4];
} Task;

typedef struct Ctrl {
    s16 type;                           // 0x00 Mechanism.type
    s16 state;
    s16 index;
    s16 steppedOn;                      // 1 once the player has stood on it (playerFloorObj == the room object); cleared when he stands on no room object; a run starts only from 0
    s16 unk8;
    s16 unkA;
    s16 endStep;                        // the run stops when RoomObj.unk32 reaches endStep * 2 + 1 (SE 0x9C when the run starts, at the halfway step and when it stops)
    s16 targetEntry;                    // spawn entry whose state this sets: 2 when a run starts (its room object's model is shown), 5 when it ends
} Ctrl;

typedef struct {
    s16 type;                           // 0x00 Mechanism.type
    s16 state;                          // 0x02 Mechanism.state
    s16 roomObj;                        // 0x04 Mechanism.roomObj
    s16 unk6;
    s16 watchEntry;                     // spawn entry whose nonzero state shows the object; spawn entry whose state 1 starts event camera 3
    s16 unkA;
    s16 unkC;
    s16 targetEntry;                    // spawn entry whose state this sets: 5 here; the Update sets 2 when a run starts (showing its room object's model) and 5 when it ends
} Arg;

typedef struct Anim {
    s16 x;                              // node position x
    s16 y;                              // node position y
    s16 z;                              // node position z
    s16 unk6;
    s16 unk8;
    s16 unkA;
    s16 duration;                       // segment length in units of 2 frames; a node reached with duration <= 0 is passed at once
    s16 next;                           // index of the next path node
} Anim;

typedef struct Obj {
    s16 x;                              // 0x00 RoomObj.x
    s16 y;                              // 0x02 RoomObj.y
    s16 z;                              // 0x04 RoomObj.z
    s16 unk6[3];
    s16 phase;                          // 0x0C RoomObj.phase: frame within the path segment
    s16 model;                          // 0x0E RoomObj.model
    s16 unk10[8];
    s16 areaMask;                       // 0x20 RoomObj.areaMask
    s16 unk22;
    s16 baseX;                          // 0x24 RoomObj.baseX: segment start
    s16 baseY;                          // 0x26 RoomObj.baseY
    s16 baseZ;                          // 0x28 RoomObj.baseZ
    s16 unk2A[4];
    s16 unk32;
} Obj;

typedef struct TriggerCamSEInitActor {
    s16 type;                           // 0x00 Mechanism.type
    s16 state;                          // 0x02 Mechanism.state
    s16 roomObj;                        // 0x04 Mechanism.roomObj
    s16 unk6;
    s16 watchEntry;                     // spawn entry whose state 1 starts the camera
    s16 unkA;
    s32 unkC;
    s32 unk10;
    s16 unk14;                          // nonzero starts in state 2 (done); Mechanisms_RestoreStates_8005AF6C writes it from the saved state on room re-entry (the entry's type is 42; 7 was the table index), so a finished camera stays done (seen in PCSX-Redux, in-game tests round 14)
    s16 unk16;
} TriggerCamSEInitActor;

typedef struct TriggerCamSEUpdateActor {
    s16 type;                           // 0x00 Mechanism.type
    s16 state;                          // 0x02 Mechanism.state
    s16 roomObj;                        // 0x04 Mechanism.roomObj
    s16 timer;                          // frames since the camera started; the SE stops at 0x3D
    s16 watchEntry;                     // spawn entry whose state 1 starts the camera (< 0 = disabled)
    s16 unkA;
    s16 eventCam;                       // event camera number + 1
    s16 unkE;
    s16 unk10;
    s16 loopSE;                         // loop SE 0xB9 handle
} TriggerCamSEUpdateActor;

typedef struct Unk8013DD64_Obj {
    char pad0[8];
    s16 modelCount;                     // models in the display
    s16 watchEntry;                     // spawn entry whose count is shown
    s16 firstModel;                     // first room model of the display
    s16 mesh;                           // mesh bound to the counted models
    s16 countOffset;                    // subtracted from the watched count before it is compared with the model index
} Unk8013DD64_Obj;

typedef struct Thing {
    s16 type;                           // 0x00 Mechanism.type
    s16 state;                          // 0x02 Mechanism.state
    s16 roomObj;                        // 0x04 Mechanism.roomObj
    s16 unk6;
    s16 watchEntry;                     // spawn entry whose count is compared with threshold
    s16 threshold;                      // count at which the camera zones are made persistent
} Thing;

typedef struct CamZonesPersistentInitEntry {
    s8 unk0[0x16];
    s16 count;                          // 0x16 Mechanism.unk16
} CamZonesPersistentInitEntry;

typedef struct UnkB {
    u8 unk00[0x16];
    s16 count;                          // 0x16 Mechanism.unk16
} UnkB;

typedef struct CamZonesPersistentUpdateActor {
    u8 unk00[2];
    s16 state;                          // 0x02 Mechanism.state: 0 waiting, 1 count reached, 2 done
    u8 unk04[4];
    s16 watchEntry;                     // spawn entry whose count is compared with threshold
    s16 threshold;                      // count at which the camera zones are made persistent
} CamZonesPersistentUpdateActor;

typedef struct SignalMoverInitActor {
    s16 type;                           // 0x00 Mechanism.type
    s16 state;                          // 0x02 Mechanism.state
    s16 roomObj;                        // 0x04 Mechanism.roomObj
    s16 unk06;
    s16 watchEntry;                     // spawn entry whose state 2 starts the path
    s16 unk0A;
    s16 unk0C;
    s16 unk0E;
    s16 unk10;
    s16 unk12;
    s16 unk14;
    s16 sound;                          // loop SE 0xB1 handle (-1 = none)
} SignalMoverInitActor;

typedef struct Arg8013E004 {
    s16 type;                           // 0x00 Mechanism.type
    s16 state;                          // 0x02 Mechanism.state
    s16 roomObj;                        // 0x04 Mechanism.roomObj
    s16 unk6;
    s16 watchEntry;                     // spawn entry whose state 2 starts the path
    s16 unkA;
    s16 endStep;                        // the path run stops when RoomObj.unk32 reaches endStep * 2
    u8 padE[8];
    s16 sound;
} Arg8013E004;

typedef struct ArgStruct {
    s16 type;                           // 0x00 Mechanism.type
    s16 state;                          // 0x02 Mechanism.state
    s16 roomObj;                        // 0x04 Mechanism.roomObj
    s16 unk6;
    s16 watchEntry;                     // spawn entry whose nonzero state shows the object
} ArgStruct;

typedef struct SpinEaseInitActor {
    s16 type;                           // 0x00 Mechanism.type
    s16 state;                          // 0x02 Mechanism.state
    s16 roomObj;                        // 0x04 Mechanism.roomObj
    s16 unk6;
    s16 watchEntry;                     // spawn entry whose nonzero state starts the ease
    s16 easeTarget;                     // value both room objects' unk2A are eased to over 30 frames: their spin period (roomobj.h unk2A for spin shapes; seen in the running game, the spin phase wraps at the new value after the ease)
    s16 unkC;
    s16 unkE;
    s16 unk10;
    s16 loopSE;                         // loop SE 0xB4 handle
    s16 easeStart0;                     // roomObjs[roomObj].unk2A at room start, the start of the ease
    s16 easeStart1;                     // roomObjs[roomObj + 1].unk2A at room start, the start of the ease
} SpinEaseInitActor;

typedef struct {
    s16 type;                           // 0x00 Mechanism.type
    s16 state;                          // 0x02 Mechanism.state
    s16 roomObj;                        // 0x04 Mechanism.roomObj
    s16 timer;                          // frames into the 30-frame ease
    s16 watchEntry;                     // spawn entry whose nonzero state starts the ease
    s16 easeTarget;                     // value both room objects' unk2A are eased to over 30 frames: their spin period (roomobj.h unk2A for spin shapes; seen in the running game, the spin phase wraps at the new value after the ease)
    s16 unkC;
    s16 unkE;
    s16 unk10;
    s16 loopSE;                         // loop SE 0xB4 handle
    s16 easeStart0;                     // roomObjs[roomObj].unk2A at room start, the start of the ease
    s16 easeStart1;                     // roomObjs[roomObj + 1].unk2A at room start, the start of the ease
} StructA;

typedef struct {
    short type;
    short code;
    short value;
    unsigned char pad6[0xA];
} Link;

typedef struct {
    short type;                         // 0x00 Mechanism.type
    short state;
    short object;
    short counter;
    short entry;
    short value;
} LinkValueOnSignalInitTask;

typedef struct {
    unsigned char pad0[0x30];
    short link;
    unsigned char pad32[6];
} Object;

typedef struct {
    short type;                         // 0x00 Mechanism.type
    short state;
    unsigned char pad4[0x14];
} LinkValueOnSignalUpdateEntry;

typedef struct {
    unsigned char pad0[0x214];
    Object *objects;
    unsigned char pad218[8];
    Link *links;
    unsigned char pad224[4];
    LinkValueOnSignalUpdateEntry *entries;
} Engine;

typedef struct RideSinkInitActor {
    s16 type;                           // 0x00 Mechanism.type
    s16 state;                          // 0x02 Mechanism.state
    s16 roomObj;                        // 0x04 Mechanism.roomObj
    s16 timer;                          // frames before it returns after Spike leaves
    u8 pad8[8]; // 0x08
    s16 prevX;                          // room object x last carried (Mechanism_CarryLinked prevPos)
    s16 prevY;                          // room object y last carried (Mechanism_CarryLinked prevPos)
    s16 prevZ;                          // room object z last carried (Mechanism_CarryLinked prevPos)
} RideSinkInitActor;

typedef struct RideSinkUpdateArg {
    s16 type;                           // 0x00 Mechanism.type
    s16 state;                          // 0x02 Mechanism.state
    s16 roomObj;                        // 0x04 Mechanism.roomObj
    s16 timer;                          // frames before it returns after Spike leaves
    s16 linked;                         // linked spawn entry (-1 = none): ridden chain test and carried entry
    s16 rideLimit;                      // largest y offset from baseY while ridden
    s16 returnStep;                     // subtracted from y per frame on the way back (half in state 4)
    s16 rideStep;                       // added to y (and Spike's moveY) per frame while ridden
    s16 prevPos[3];                     // room object position last carried (Mechanism_CarryLinked prevPos)
    s16 watchEntry;                     // spawn entry whose state 1 sends it back to baseY
} RideSinkUpdateArg;

typedef struct {
    s16 type;                           // 0x00 Mechanism.type
    s16 state;                          // 0x02 Mechanism.state
    s16 roomObj;                        // 0x04 Mechanism.roomObj
    s16 unk6;
    s16 unk8;
    s16 watchEntry;                     // spawn entry whose state 1 starts the object (< 0 = none)
    s16 endStep;                        // RoomObj.unk32 step count at which the path run stops (Init fast-forwards to it with Mechanism_PathSkipNode)
    s16 useSE;                          // > 0: loop SE 0xB1 while it runs, plus SE 0x9B when it starts and when it stops (Update)
} Arg8013EA44;

typedef struct Obj8013EB94 {
    u8 pad0[2];
    s16 state;                          // 0x02 Mechanism.state
    s16 roomObj;                        // 0x04 Mechanism.roomObj
    s16 timer;                          // frames since the signal; appears at 11
    u8 pad8[2];
    s16 watchEntry;                     // spawn entry whose state 1 starts the object (< 0 = none)
    s16 endStep;                        // RoomObj.unk32 step count at which the path run stops (Init fast-forwards to it with Mechanism_PathSkipNode)
    s16 useSE;                          // > 0: loop SE 0xB1 while it runs, plus SE 0x9B when it starts and when it stops
    u8 pad10[4];
    s16 loopSE;                         // loop SE 0xB1 handle
} Obj8013EB94;

typedef struct Frame {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;                           // with unk8/unkA: copied into RoomObj.sizeX/Y/Z here; RoomObjKind08_PathStep_80089E4C (room_obj.c) copies them to sizeX/Y/Z for kind 12 but reads them as rotations in degrees*100 for kind 8 and as scale numerators for the other kinds, so the role depends on the kind
    s16 unk8;
    s16 unkA;
    s16 unkC;
    s16 next;                           // index of the next path node
} Frame;

typedef struct Entity {
    u8 unk00[0x6];
    s16 sizeX;                          // 0x06 RoomObj.sizeX
    s16 sizeY;                          // 0x08 RoomObj.sizeY
    s16 sizeZ;                          // 0x0A RoomObj.sizeZ
    u8 unk0C[0x16];
    s16 unk22;
    u8 unk24[0xE];
    s16 unk32;
} Entity;

typedef struct CamOnTriggerInitObj {
    s16 type;                           // 0x00 Mechanism.type
    s16 state;                          // 0x02 Mechanism.state
    s16 roomObj;                        // 0x04 Mechanism.roomObj
    s16 unk6;
    s16 watchEntry;                     // spawn entry whose state 1 starts event camera 3
} CamOnTriggerInitObj;

typedef struct {
    u32 tag;
    u32 code[5];
} Prim24;

typedef struct TankCamFollowEntity {
    u8 pad0[0xC];
    u16 eyeY;                           // 0x0C CameraActor.eye.vy
    u8 padE[0x32 - 0xE];
    s8 recenterTimer;                   // 0x32 CameraActor.recenterTimer
    s8 unk33;
    s8 swingTimer;                      // 0x34 CameraActor.swingTimer
    u8 pad35[3];
    s32 dist;                           // 0x38 CameraActor.dist
    s32 unk3C;
    s32 yaw;                            // 0x40 CameraActor.yaw
    s32 prevYaw;                        // 0x44 CameraActor.prevYaw
    s32 facing;                         // 0x48 CameraActor.facing
    s32 yawDiff;                        // 0x4C CameraActor.yawDiff
    u8 pad50[0x6C - 0x50];
    u16 inputEyeY;                        // 0x6C CameraActor.inputEyeY
} TankCamFollowEntity;

typedef struct Spad {
    u16 eyeTargetX;                     // eye target x: Camera_EaseEye_80047484 eases the eye toward scratchpad +0/+2/+4
    u16 eyeTargetY;                     // eye target y
    u16 eyeTargetZ;                     // eye target z
    u16 unk6;
    u16 atTargetX;                      // look-at target x: Camera_EaseAt_80047578 eases the look-at toward scratchpad +8/+A/+C
    u16 atTargetY;                      // look-at target y
    u16 atTargetZ;                      // look-at target z
    u16 unkE;
    u16 focusX;                         // focus x (scratchpad +0x10 block; Camera_TrackFocus_80048DF0 compares +0x10/+0x14 with lastFocusX/Z)
    u16 focusY;                         // focus y (scratchpad +0x10 block; Camera_TrackFocus_80048DF0 compares +0x10/+0x14 with lastFocusX/Z)
    u16 focusZ;                         // focus z (scratchpad +0x10 block; Camera_TrackFocus_80048DF0 compares +0x10/+0x14 with lastFocusX/Z)
    u8 pad16[0x40 - 0x16];
    vu16 focusDirX;                     // focus direction x (scratchpad +0x40; Camera_TrackFocus copies it to prevFocusDir)
    vu16 unk42;
    vu16 focusDirZ;                     // focus direction z (scratchpad +0x40; Camera_TrackFocus copies it to prevFocusDir)
} Spad;

typedef struct ScratchPad {
    u16 eyeTargetX;                     // eye target x: Camera_EaseEye_80047484 eases the eye toward scratchpad +0/+2/+4
    u16 eyeTargetY;                     // eye target y
    u16 eyeTargetZ;                     // eye target z
    u16 unk06;
    u16 atTargetX;                      // look-at target x: Camera_EaseAt_80047578 eases the look-at toward scratchpad +8/+A/+C
    u16 atTargetY;                      // look-at target y
    u16 atTargetZ;                      // look-at target z
    u16 unk0E;
    u16 focusX;                         // focus x (scratchpad +0x10 block; Camera_TrackFocus_80048DF0 compares +0x10/+0x14 with lastFocusX/Z)
    u16 focusY;                         // focus y (scratchpad +0x10 block; Camera_TrackFocus_80048DF0 compares +0x10/+0x14 with lastFocusX/Z)
    u16 focusZ;                         // focus z (scratchpad +0x10 block; Camera_TrackFocus_80048DF0 compares +0x10/+0x14 with lastFocusX/Z)
} ScratchPad;

typedef struct LocalVec {
    s16 x;
    u16 y;
    s16 z;
} LocalVec;

typedef struct UnkBytes8 {
    u8 b[8];
} UnkBytes8;

typedef struct UnkD80144690 {
    u8 unk00[0x24];
    s32 posX;                           // position (the zako's)
    s32 posY;                           // position
    s32 posZ;                           // position
    u8 unk30[0x2C];
    s16 animFrame;                      // animation frame
    u8 unk5E[2];
    UnkBytes8 dir;                      // facing (copied from the zako's dir)
    s16 unk68;
    u8 unk6A[6];
} UnkD80144690;

typedef struct Obj70 {
    s32 unk00[5];
    s32 boneMats;                       // MATRIX * per bone
    s32 unk18[3];
    s32 pos[15];                        // position (posX/Y/Z as s32)
    s32 dir[4];                         // facing
} Obj70;

typedef struct {
    s16 x;
    s16 y;
    s16 z;
} Vec3s;

typedef struct Unk8013FB00 {
    u16 x;                              // ZakoType42Shot.x
    u16 y;                              // ZakoType42Shot.y
    u16 z;                              // ZakoType42Shot.z
} Unk8013FB00;

typedef struct ShotTarget {
    u8 pad0[0x24];
    s32 posX;                           // part 3 (the shell model) position = the shot
    s32 posY;                           // part 3 (the shell model) position = the shot
    s32 posZ;                           // part 3 (the shell model) position = the shot
    u8 pad30[0x30];
    SVECTOR dir;                        // part 3 facing = the shot's normalised velocity
} ShotTarget;

typedef struct Type42LoadPartsUnkD80144690 {
    u8 unk00[0x70];
} Type42LoadPartsUnkD80144690;

typedef struct Globals {
    u8 unk00[0x5C];
    u16 animFrame;                      // part 0's animation frame; Emerge also uses it as its timer (to 0x37)
} Globals;

typedef struct Blk8 {
    char b[8];
} Blk8;

typedef struct Type42DrawAnimPartThing {
    char pad00[0x24];
    s32 posX;                           // position (the zako's)
    s32 posY;                           // position
    s32 posZ;                           // position
    char pad30[0x5C - 0x30];
    u16 animFrame;                      // animation frame, cycled 0-3 (4-0x12 in state 5)
    u16 unk5E;
    Blk8 dir;                           // facing (the zako's)
    char pad68[0x80 - 0x68];
    u8 unk80;
    char pad81[0xC8 - 0x81];
    u8 unkC8;
    char padC9[0xE0 - 0xC9];
    u32 unkE0;
} Type42DrawAnimPartThing;

typedef struct Type42CheckValidHitEntity {
    char unk00[0x24];
    s32 posX;                           // 0x24 Zako.posX
    char unk28[0x4];
    s32 posZ;                           // 0x2C Zako.posZ
    char unk30[0x20];
    u32 contact;                        // 0x50 Zako.contact
} Type42CheckValidHitEntity;

typedef struct EntityInfo {
    char unk00[0x24];
    s16 unk24;
} EntityInfo;

typedef struct Vec3u {
    u16 x;
    u16 y;
    u16 z;
    u16 w;
} Vec3u;

typedef struct SubA {
    s16 unk0;
    u16 y;                              // attach point y
} SubA;

typedef struct {
    u16 start;                          // first frame of the animation
    u16 end;                            // last frame of the animation
} Type06UpdateEntry;

typedef struct EntityB {
    u16 x;                              // CollisionShape.x (low half)
    u16 unk02; // 0x02
    u16 y;                              // CollisionShape.y (low half)
    u16 unk06; // 0x06
    u16 z;                              // CollisionShape.z (low half)
    u8 pad0A[0x24 - 0x0A]; // 0x0A
    s16 unk24; // 0x24
    u16 unk26; // 0x26
} EntityB;

typedef struct AnimEntry {
    u16 start;                          // first frame of the animation
    u16 unk02; // 0x02
} AnimEntry;

typedef struct Type06ShootAtPlayerThing {
    char pad0[0x24];
    u16 posX;                           // 0x24 Zako.posX (low half)
    u16 unk26;
    u16 posY;                           // 0x28 Zako.posY (low half)
    u16 unk2A;
    u16 posZ;                           // 0x2C Zako.posZ (low half)
    char pad2E[0x60 - 0x2E];
    s16 dirX;                           // 0x60 Zako.dir.vx
    s16 unk62;
    s16 dirZ;                           // 0x64 Zako.dir.vz
} Type06ShootAtPlayerThing;

typedef struct Point {
    u16 x;
    u16 y;
    u16 z;
    u16 pad;
} Point;

typedef struct { u16 start, end; } Animation;

typedef struct Unk80144858 {
    u8 unk0[10];
    u8 life;                            // frames left, 0 = free slot
    u8 unkB;
} Unk80144858;

typedef struct {
    s16 x;                              // position
    s16 y;                              // position
    s16 z;                              // position
    s16 vy;                             // y velocity (+3 per frame in the update)
    s8 vx;                              // x velocity
    s8 vz;                              // z velocity
    u8 life;                            // frames left, 0 = free slot
    u8 unkB;
} Particle;

typedef struct {
    u32 addr:24;
    u32 len:8;
} Tag;

typedef struct {
    Tag tag;
    u32 c0;
    u32 xy0;
    u32 c1;
    u32 xy1;
    u32 c2;
    u32 xy2;
} PolyG3;

typedef struct {
    Tag tag;
    u32 code;
} Tpage;

typedef struct {
    SVECTOR v[3];
    u8 pad[8];
} Tri;

typedef struct {
    MATRIX m;
    MATRIX base;
    SVECTOR rot;
    Tri tri[4];
    u32 sxy[3];
    s32 otz;
} Scratch;

typedef struct {
    u8 pad[0x24];
    u16 unk24;
} Unk721D0;

typedef struct { u16 a : 1; u16 b : 3; } Bits;

typedef struct HwBlk {
    u8 pad00[0xA]; // 0x00
    u16 y;                              // area box y (Room_AreaAt output +0xA)
    u8 pad0C[4]; // 0x0C
    u16 sizeY;                          // area box sizeY (Room_AreaAt output +0x10)
} HwBlk;

typedef struct HwStruct {
    u16 unk00[5];
    u16 y;                              // area box y (Room_AreaAt output +0xA)
    s16 unk0C[2];
    s16 sizeY;                          // area box sizeY (Room_AreaAt output +0x10)
} HwStruct;

extern Game D_800EC410_game;
extern RoomModel *D_800B4E24_roomModels;
extern s16 D_800EC2F8_playerFloorObj;
extern s32 D_80144630_liftLoopSE;
extern Player D_800EC2A0_player;
extern SVECTOR D_80144638_boardDir;
extern s32 D_800E5538_padHeld;
extern u8 D_800EC300_playerDir[];
extern u16 D_800E698A_camZoneHalfY;
extern Type42LoadPartsUnkD80144690 D_80144690_type42Parts[4];
extern s32 D_800E7DC0_projVerts;
extern ZakoType42Shot D_80144640_type42Shots[];
extern Zako D_800E6A20_zako[];
extern ShotTarget D_801447E0_type42ShellModel;
extern u8 D_80144418_emergeRings[];
extern Type42DrawAnimPartThing D_80144770_type42AnimPart;
extern u16 D_800AE9D0_rand1;
extern u16 D_800AE9D2_rand2;
extern s8 D_800E78AC_zakoValue2;
extern s32 D_800EC2C8_playerPosY;
extern s32 D_80144850_type12HeightGate;
extern s32 D_800EC2C4_playerPosX;
extern s32 D_800EC2CC_playerPosZ;
extern Particle D_80144858_shellShards[];
extern u8 *D_800EC414_gamePrim;
extern MATRIX D_800E7980_viewMatrix;
extern u8 D_800B1D5C_ringTemplate2[];
extern u8 D_80144608_effectScripts[];
extern Vehicle *D_800B4E84_vehicle;
extern SVECTOR D_800F4BF0_boneAngles[3];
extern MATRIX D_800E9D20_boneMats;
extern Pad D_800E53E0_pad;
extern CameraCtl D_800E6990_cameraCtl;
extern MATRIX D_800F47F0_poseMats;
extern s32 D_80144610_shellMuzzle[];
extern s32 D_80144618_gunMuzzle[];
extern SVECTOR D_80144620_shotDir;
extern void *D_800EC418_gameOt;
extern PadSampleBytes D_800E5480_padStick;
extern s32 D_800E5584_padRightTurn;
extern s32 D_800E5588_padLeftTurn;
extern s32 D_800EC0D4_gravt;
extern u8 D_800E69C2_camLookMode;

extern void Mechanism_Trigger_8008FD10(s32, Arg8013D08C *);
extern void EventCam_Start_8004D3BC(s32 arg0);
extern void RoomModel_BindFromTable_80015CE8(RoomModel *, s32);
extern void Sound_PlaySEAt_80087AF8(s32, RoomObj *);
extern s16 RoomObj_AreaMask_80088ACC(Obj *);
extern s32 Sound_PlayLooped_800879B8(s32, s32);
extern void Sound_StopSE_80088144(s32 arg0, s32 arg1);
extern void Camera_SetAllZonesPersistent_8004BD2C(void);
extern void Sound_ScaleSEVolume_80087C7C(s32, s32, s32, s32);
extern s32 Mechanism_ChainRidden_80094B28(s32);
extern void Mechanism_CarryLinked_80094C4C(s32, RoomObj *, s16 *);
extern void Matrix_FromScale_800147F0(SVECTOR *, void *);
extern void Sound_PlaySE_800878D0(s32);
extern void Camera_ExitLook_80048450(void);
extern void Camera_EndRadarView_80048768(void);
extern void Camera_TrackFocus_80048DF0(TankCamFollowEntity *);
extern void Camera_ReadDpad_8004925C(TankCamFollowEntity *);
extern void Matrix_FromDirYAxis_80014AA4(SVECTOR *, SVECTOR *, s32, s32);
extern void ApplyMatrixSV(MATRIX *, SVECTOR *, SVECTOR *);
extern s32 rcos(s32);
extern s32 rsin(s32);
extern void Camera_EaseAt_80047578(s32, s32, s32, s32);
extern void Camera_EaseEye_80047484(s32, s32, s32, s32);
extern void Camera_KeepEyeAboveGround_80048F8C(TankCamFollowEntity *);
extern void Camera_GetAimPoint_8004B914(s32, s32, LocalVec *);
extern void Zako_SetTypeModel_80052058(Zako *arg0, s32 arg1);
extern void Zako_GetAnimTable_800520C8(UnkD80144690 *, s32);
extern s32 Obj_IsOffscreen_80051430(void *, s32, s32);
extern void Matrix_FromDir_8001486C(void *, s32);
extern void Model_PoseBones_800157A0(Obj70 *, s32);
extern void Model_ProjectVerts_80016A80(Vehicle *);
extern void Model_DrawEnvOrLit_80016EDC(OtBuf *, s32 *, Obj70 *);
extern s32 Vec_Length_80046638(s32 x, s32 y, s32 z);
extern void VectorNormalSS(SVECTOR *a, SVECTOR *b);
extern void Obj_PlaySE_80055424(Zako *, s32);
extern s16 Ground_GetHeight_80043420(s16, s16, s16);
extern void Effect_Spawn_80069918(int, short *);
extern s32 Zako_PopHitResult_8005830C(Zako *, s32);
extern s32 Zako_AddHitSphere_8005815C(Zako *, s32, s16, s16, s16, s32, s32);
extern void Zako_AddFrameHook_800575A8(void (*arg0)(void));
extern void memset(void *dst, s32 val, s32 len);
extern void Effect_SpawnRings_800702E4(SVECTOR *arg0, void *arg1, s32 arg2, s32 arg3, s32 arg4);
extern s32 Sound_AddLoopEntry_8008850C(s32, s32, void *);
extern void Sound_FreeLoopSlot_800881F8(s32);
extern s32 Obj_Countdown_800558AC(Zako *, s32);
extern void Zako_EnableCollision_80051DEC(Zako *);
extern s32 Player_WithinXZ_80057114(s32, s32, s32);
extern EntityInfo *Collision_GetShape_800721D0(s32);
extern void Zako_SpawnEffect_80057524(Zako *, s32, s32, s32, s32);
extern void Obj_TurnToward_8005687C(Zako *, s16, s16, s32, s32);
extern void Effect_DrawGlow_8006AC50(void *, s32, s32);
extern s32 Zako_AddHitSphereNear_80058240(void *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6);
extern s32 Zako_AllocAttachPoint_80057160(Zako *, s32, s32);
extern void Zako_DisableCollision_80051E54(Zako *);
extern void Zako_FacePathPoint_8005868C(Zako *, s32);
extern void Zako_EmptyStub_80058154(Zako *, s16);
extern void Zako_ClampAnimFrame_800570F4(Zako *, s32);
extern void Effect_Explosion_8006B450(s16, s16, s16);
extern void Effect_SpawnZigzag_80070BD0(void *, s32, s32, s32);
extern s32 Zako_SeesPlayer_800567D8(Zako *, s32, s32, s32);
extern void Zako_TakeHit_80052600(Zako *);
extern void Zako_PlayHitEffect_80052884(Zako *);
extern void Zako_SpawnDeflectSparks_8005746C(Zako *, s16, s16, s16);
extern s16 Zako_AnimPhaseWave_80056030(Zako *, s32, s32, s32);
extern s32 Zako_FollowPath_800585F0(Zako *, s32, s32, s32);
extern void Obj_ApplyVelocity_80055510(Zako *);
extern s32 Zako_IsPlayerOutOfRange_8005656C(Zako *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4);
extern void EnemyShot_Spawn_80059324(SVECTOR *a, Type06ShootAtPlayerThing *b, s32 c, SVECTOR *d);
extern void Zako_WarpToPathPoint_80058658(Zako *, s32);
extern s32 Zako_SeesPlayerFromHome_80056694(Zako *, s32, s32);
extern void Zako_StepSpeedRamp_80056DE4(void *, s32, s32, s32);
extern void Zako_MoveToPoint_80055738(Zako *, s16, s16, s16, s32);
extern void Zako_TurnToPlayer_8005698C(Zako *);
extern s32 Zako_IsOutsideArea_80055390(Zako *, s32);
extern void RotMatrixZYX(SVECTOR *, MATRIX *);
extern void CompMatrix(MATRIX *, MATRIX *, MATRIX *);
extern void SetRotMatrix(MATRIX *);
extern void SetTransMatrix(MATRIX *);
extern void Effect_SpawnFrom_8006974C(s32, SVECTOR *, void *, s32);
extern s32 Ground_HeightAt_800433D0(s32, s32, s32, s16 *);
extern s32 Room_AreaAt_80079858(s32, s32, s32);
extern void Matrix_FromDirXZ_80014824(SVECTOR *, s32);
extern s16 Math_StepToward_800463C4(s32, s32, s32);
extern void Model_BuildBoneMats_80015524(Vehicle *, s32);
extern void Model_Draw_80017CF4(void *, MATRIX *, void *);
extern void Matrix_Identity_8004639C(MATRIX *);
extern void Model_ProjectRigid_800161E0(void *, MATRIX *, MATRIX *);
extern void Effect_SpawnPuff_8006D5A8(SVECTOR *);
extern void RotTransSV(void *, void *, void *);
extern void PlayerShot_Fire_80085700(void *, SVECTOR *, s32);
extern void Player_SetMode_8007B3D4(s32);
extern void Camera_ClearFollowTimers_8004B85C(void);
extern void Camera_StartSlingshotAim_8004B4D8(void);
extern void Camera_EndSlingshotAim_8004B530(void);
extern void Anim_DecodeFrame_80014D90(void *);
extern void RotMatrixY(s32, MATRIX *);
extern void Player_LimitVelChangeXZ_800669FC(s32);
extern void Boat_UpdateSplashes_8006C018(void);

s32 Mechanism_MoverPathStep_8013D94C(Obj *obj);
s32 Mechanism_PathSkipNode_8013ED24(Entity *obj);
void Mechanism_SpinEaseEffects_801426B0(void);

// ---- Mechanisms -----------------------------------------------------------

s32 Mechanism_CountEventInit_8013D000(Arg8013D08C *g) {
    Mechanism *e = &D_800EC410_game.mechanisms[g->watchEntry];

    if (e->unk16 > g->threshold) {
        Mechanism_Trigger_8008FD10(g->target1, g);
        Mechanism_Trigger_8008FD10(g->target2, g);
        g->state = 2;
    } else {
        g->state = 0;
    }

    return 0;
}

s32 Mechanism_CountEventUpdate_8013D08C(Arg8013D08C *g) {
    Slot8013D08C *p;

    switch (g->state) {
    case 0:
        p = (Slot8013D08C *)((char *)D_800EC410_game.mechanisms + g->watchEntry * 0x18);
        if (p->count > g->threshold && D_800EC410_game.playerMode == 8) {
            g->state = 1;
        }
        break;
    case 1:
        if (D_800EC410_game.playerMode == 0) {
            Mechanism_Trigger_8008FD10(g->target1, g);
            Mechanism_Trigger_8008FD10(g->target2, g);
            g->state = 2;

            if (D_800EC410_game.gameMode != 0x13) {
                if (g->eventCam > 0) {
                    EventCam_Start_8004D3BC(g->eventCam - 1);
                    D_800EC410_game.freezeFlags = 7;
                }
            }
        }
        break;
    case 2:
        break;
    }

    return 0;
}

s32 Mechanism_SinkAndHideInit_8013D19C(EntA *g) {
    s16 model;
    Mechanism *e;

    g->offsetY = 0;
    e = &D_800EC410_game.mechanisms[g->watchEntry];
    if (e->state == 0) {
        g->state = 0;
    } else {
        g->state = 2;
        model = g->model;
        if (model >= 0) {
            D_800B4E24_roomModels[model].areaMask = 0;
        }
    }

    return 0;
}

s32 Mechanism_SinkAndHideUpdate_8013D210(SinkAndHideUpdateActor *actor) {
    Mechanism *entry;
    s16 state;
    s32 next;
    s32 unused[2];

    entry = &D_800EC410_game.mechanisms[actor->watchEntry];
    state = actor->state;
    if (state != 1) {
        if (state < 2) {
            if (state == 0) {
                next = entry->state;
                if (next == 1) {
                    actor->state = next;
                    actor->offsetY = 0;
                    actor->startY = (u16)D_800B4E24_roomModels[actor->model].posY;
                }
            }
        }
    } else {
        actor->offsetY = actor->offsetY + actor->stepY;
        if (actor->maxOffsetY < (s16)actor->offsetY) {
            actor->state = 2;

            if (actor->model >= 0) {
                D_800B4E24_roomModels[actor->model].areaMask = 0;
            }
        }

        D_800B4E24_roomModels[actor->model].posY = actor->startY + actor->offsetY;
    }

    return 0;
}

s32 Mechanism_ModelSwapInit_8013D31C(Actor *g) {
    s32 idx;
    s32 sub;
    Mechanism *e;

    g->unk6 = 0;
    e = &D_800EC410_game.mechanisms[g->watchEntry];
    if (e->state == 0) {
        g->state = 0;
    } else {
        idx = g->model;
        g->state = 1;

        if (idx >= 0) {
            sub = g->mesh;
            if (sub >= 0) {
                RoomModel_BindFromTable_80015CE8(&D_800B4E24_roomModels[idx], sub);
            } else {
                D_800B4E24_roomModels[idx].areaMask = 0;
            }
        }
    }

    return 0;
}

s32 Mechanism_ModelSwapUpdate_8013D3C4(Actor *g) {
    Mechanism *entry;
    s32 state;
    s32 idx;
    s32 sub;

    entry = &D_800EC410_game.mechanisms[g->watchEntry];

    if (g->state == 0) {
        state = entry->state;
        if (state == 1) {
            g->state = state;
            idx = g->model;
            if (idx >= 0) {
                sub = g->mesh;
                if (sub >= 0) {
                    RoomModel_BindFromTable_80015CE8(&D_800B4E24_roomModels[idx], sub);
                } else {
                    D_800B4E24_roomModels[idx].areaMask = 0;
                }
            }
        }
    }

    return 0;
}

// Room 0x41 mechanism init: if entry unk8's state is already nonzero, clears this mechanism's own room object's motion bits (kind &= 0xFF) and sets flag 0x8000 on the room objects of entries unkC / unkE.
int Mechanism_StopOnTriggerInit_8013D46C(Task *task)
{
    RoomObj *object = D_800EC410_game.roomObjs;
    Mechanism *entry;
    int i;
    task->counter = 0;
    entry = &D_800EC410_game.mechanisms[task->entries[0]];
    object += task->object;

    if (entry->state == 0) {
        task->state = 0;
    } else {
        task->state = 1;
        object->kind &= 0xFF;

        for (i = 0; i < 2; i++) {
            if (task->entries[i + 2] >= 0) {
                Mechanism *linked = &D_800EC410_game.mechanisms[task->entries[i + 2]];
                object = &D_800EC410_game.roomObjs[linked->roomObj];
                object->flags |= 0x8000;
            }
        }
    }

    return 0;
}

// Room 0x41 mechanism update: when entry unk8's state becomes 1, clears this mechanism's own room object's motion bits (kind &= 0xFF) and sets flag 0x8000 on the room objects of entries unkC / unkE.
int Mechanism_StopOnTriggerUpdate_8013D548(Task *task)
{
    RoomObj *object = &D_800EC410_game.roomObjs[task->object];
    Mechanism *entry = &D_800EC410_game.mechanisms[task->entries[0]];
    int i;

    if (task->state == 0 && entry->state == 1) {
        task->state = 1;
        object->kind &= 0xFF;

        for (i = 0; i < 2; i++) {
            if (task->entries[i + 2] >= 0) {
                Mechanism *linked = &D_800EC410_game.mechanisms[task->entries[i + 2]];
                object = &D_800EC410_game.roomObjs[linked->roomObj];
                object->flags |= 0x8000;
            }
        }
    }

    return 0;
}

s32 Mechanism_StepPathLiftInit_8013D620(Mechanism *e) {
    RoomObj *obj;

    obj = &D_800EC410_game.roomObjs[e->roomObj];
    obj->flags = (u16) ((obj->flags & 0xFFF0) | 1);
    e->state = 0;
    e->unk6 = 0;

    if (obj->unk32 < ((e->unkA * 2) + 1)) {
        do {
            Mechanism_MoverPathStep_8013D94C((Obj *)obj);
        } while (obj->unk32 < ((e->unkA * 2) + 1));
    }

    return 0;
}

s32 Mechanism_StepPathLiftUpdate_8013D6D0(Ctrl *c) {
    RoomObj *obj = &D_800EC410_game.roomObjs[c->index];
    Mechanism *e;

    switch (c->state) {
    case 0:
        break;
    case 1:
        if (c->steppedOn == 0 && D_800EC2F8_playerFloorObj == c->index) {
            obj->flags = (obj->flags & 0xFFF0) | 2;
            c->steppedOn = 1;
            c->state = 2;
            e = &D_800EC410_game.mechanisms[c->targetEntry];
            e->state = 2;
            obj = &D_800EC410_game.roomObjs[e->roomObj];
            if (obj->model >= 0) {
                D_800B4E24_roomModels[obj->model].areaMask = 0xFFFF;
            }

            Sound_PlaySEAt_80087AF8(0x9C, obj);
        } else if (D_800EC2F8_playerFloorObj < 0 && c->steppedOn != 0) {
            c->steppedOn = 0;
        }
        break;
    case 2:
        if (obj->unk32 == ((c->endStep / 2) * 2 | 1)) {
            Sound_PlaySEAt_80087AF8(0x9C, obj);
        }

        if (obj->unk32 >= c->endStep * 2 + 1) {
            obj->flags = (obj->flags & 0xFFF0) | 1;
            e = &D_800EC410_game.mechanisms[c->targetEntry];
            e->state = 5;
            c->state = 1;
            Sound_PlaySEAt_80087AF8(0x9C, obj);
            c->steppedOn = (D_800EC2F8_playerFloorObj == c->index);
        }
        break;
    }

    return 0;
}

s32 Mechanism_StepPathLiftInitReady_8013D8D8(Arg *g) {
    RoomObj *obj;
    Mechanism *e;

    obj = &D_800EC410_game.roomObjs[g->roomObj];
    obj->flags = (obj->flags & 0xFFF0) | 1;
    e = &D_800EC410_game.mechanisms[g->targetEntry];
    e->state = 5;
    g->state = 1;
    g->unk6 = 0;
    return 0;
}

s32 Mechanism_MoverPathStep_8013D94C(Obj *obj) {
    Anim *anim;
    RoomModel *node;
    s16 t;
    s16 idx;
    s32 denom;
    s32 nx;
    s32 ny;
    s32 nz;

    if (obj->unk22 < 0) {
        return 0;
    }

    anim = &((Anim *)D_800EC410_game.pathNodes)[obj->unk22];
    t = obj->phase;
    denom = anim->duration * 2;
    nx = (u16)obj->baseX + t * (anim->x - obj->baseX) / denom;
    ny = (u16)obj->baseY + t * (anim->y - obj->baseY) / denom;
    nz = (u16)obj->baseZ + t * (anim->z - obj->baseZ) / denom;
    idx = obj->model;

    if (idx >= 0) {
        node = D_800B4E24_roomModels;
        node[idx].posX = nx;
        node[obj->model].posY = ny;
        node[obj->model].posZ = nz;
    }

    obj->z = nz;
    obj->x = nx;
    obj->y = ny;
    obj->areaMask = RoomObj_AreaMask_80088ACC(obj);
    obj->phase++;
    obj->unk32++;

    if (obj->phase >= anim->duration * 2) {
        obj->phase = 0;
        obj->unk22 = anim->next;
        if (((Anim *)D_800EC410_game.pathNodes)[obj->unk22].duration <= 0) {
            obj->baseX = ((Anim *)D_800EC410_game.pathNodes)[obj->unk22].x;
            obj->baseY = ((Anim *)D_800EC410_game.pathNodes)[obj->unk22].y;
            obj->baseZ = ((Anim *)D_800EC410_game.pathNodes)[obj->unk22].z;
            obj->unk22 = ((Anim *)D_800EC410_game.pathNodes)[obj->unk22].next;
            obj->unk32 = 0;
        } else {
            obj->baseX = anim->x;
            obj->baseY = anim->y;
            obj->baseZ = anim->z;
        }
    }

    return 0;
}

s32 Mechanism_TriggerCamSEInit_8013DBF0(TriggerCamSEInitActor *g) {
    Mechanism *e;
    s32 state;

    g->unk6 = 0;

    if (g->unk14 == 0) {
        e = &D_800EC410_game.mechanisms[g->watchEntry];
        state = e->state;
        if (state == 1) {
            g->state = state;
        } else {
            g->state = 0;
        }
    } else {
        g->state = 2;
    }

    return 0;
}

s32 Mechanism_TriggerCamSEUpdate_8013DC5C(TriggerCamSEUpdateActor *g) {
    s16 slot;
    s32 state;
    Mechanism *e;

    slot = g->watchEntry;
    if (slot < 0) {
        return 0;
    }

    switch (g->state) {
    case 0:
        e = D_800EC410_game.mechanisms;
        e += slot;
        state = e->state;
        if (state == 1) {
            g->loopSE = Sound_PlayLooped_800879B8(0, 0xB9);
            EventCam_Start_8004D3BC(g->eventCam - 1);
            D_800EC410_game.freezeFlags = 7;
            D_800EC2F8_playerFloorObj = -1;
            g->state = state;
            g->timer = 0;
        }
        break;
    case 1:
        g->timer += 1;
        if (g->timer >= 0x3D) {
            Sound_StopSE_80088144(0xB9, g->loopSE);
            g->state = 2;
        }
        break;
    case 2:
        break;
    }

    return 0;
}

s32 Mechanism_CountModels_8013DD64(Unk8013DD64_Obj *obj) {
    s16 idx;
    s32 lim;
    s32 i;
    Mechanism *p;

    idx = obj->watchEntry;
    if ((idx >= 0) && (obj->firstModel >= 0) && (obj->mesh >= 0)) {
        p = &D_800EC410_game.mechanisms[idx];
        lim = p->unk16;

        for (i = 0; i < obj->modelCount; i++) {
            if (i < lim - obj->countOffset) {
                RoomModel_BindFromTable_80015CE8((RoomModel *)((*(u8 **)&D_800B4E24_roomModels) + ((obj->firstModel + i) << 5)), (s32)obj->mesh);
            }
        }
    }

    return 0;
}

s32 Mechanism_CamZonesPersistentInit_8013DE4C(Thing *g) {
    s32 slot;
    s32 cond;
    CamZonesPersistentInitEntry *p;

    slot = g->watchEntry;
    p = (CamZonesPersistentInitEntry *)((s8 *)D_800EC410_game.mechanisms + slot * 0x18);
    cond = p->count < g->threshold;
    g->state = 0;

    if (!cond) {
        g->state = 2;
        ((s32 (*)(s32, Thing *))Camera_SetAllZonesPersistent_8004BD2C)(slot, g);
    }

    return 0;
}

s32 Mechanism_CamZonesPersistentUpdate_8013DEB4(CamZonesPersistentUpdateActor *p) {
    UnkB *e;

    switch (p->state) {
    case 0:
        e = (UnkB *)((u8 *)D_800EC410_game.mechanisms + p->watchEntry * 0x18);
        if (e->count >= p->threshold) {
            if (D_800EC410_game.playerMode == 8) {
                p->state = 1;
            }
        }
        break;
    case 1:
        if (D_800EC410_game.playerMode == 0) {
            p->state = 2;
            Camera_SetAllZonesPersistent_8004BD2C();
        }
        break;
    case 2:
        break;
    }

    return 0;
}

s32 Mechanism_SignalMoverInit_8013DF6C(SignalMoverInitActor *g) {
    RoomObj *obj;
    Mechanism *e;

    obj = &D_800EC410_game.roomObjs[g->roomObj];
    e = &D_800EC410_game.mechanisms[g->watchEntry];
    if (e->state == 2) {
        g->state = 1;
        obj->flags = (obj->flags & 0xFFF0) | 2;
    } else {
        g->state = 0;
        obj->flags = (obj->flags & 0xFFF0) | 1;
    }

    g->sound = -1;
    g->unk06 = 0;
    return 0;
}

s32 Mechanism_SignalMoverUpdate_8013E004(Arg8013E004 *g) {
    RoomObj *obj;
    Mechanism *e;
    int state;

    obj = &D_800EC410_game.roomObjs[g->roomObj];

    switch (g->state) {
    case 0:
        e = &D_800EC410_game.mechanisms[g->watchEntry];
        state = e->state;
        if (state == 2) {
            g->state = 1;
            obj->flags = (obj->flags & 0xFFF0) | 2;
            EventCam_Start_8004D3BC(2);
            g->unk6 = 0;
            D_800EC410_game.freezeFlags = 7;
            g->sound = Sound_PlayLooped_800879B8(0, 0xB1);
        }
        break;
    case 1:
        if (obj->unk32 >= g->endStep * 2) {
            obj->flags = (obj->flags & 0xFFF0) | 1;
            g->state = 2;
            Sound_StopSE_80088144(0xB1, g->sound);
            D_800EC410_game.freezeFlags = 0;
        }
        break;
    case 2:
        break;
    }

    return 0;
}

s32 Mechanism_AppearOnSignalInit_8013E120(ArgStruct *g) {
    RoomObj *obj;
    Mechanism *ent;
    int i;
    int j;
    int k;

    obj = &D_800EC410_game.roomObjs[g->roomObj];
    ent = &D_800EC410_game.mechanisms[g->watchEntry];
    if (ent->state != 0) {
        g->state = 1;

        if (obj->flags & 0x8000) {
            i = obj->model;
            if (i >= 0) {
                D_800B4E24_roomModels[i].areaMask = 0;
            }
        } else {
            obj->flags &= 0x7FFF;
            j = obj->model;
            if (j >= 0) {
                D_800B4E24_roomModels[j].areaMask = 0xFFFF;
            }
        }
    } else {
        g->state = 0;
        obj->flags |= 0x8000;
        k = obj->model;
        if (k >= 0) {
            D_800B4E24_roomModels[k].areaMask = 0;
        }
    }

    g->unk6 = 0;
    return 0;
}

s32 Mechanism_AppearOnSignalUpdate_8013E20C(Arg *g) {
    RoomObj *obj;
    Mechanism *e;
    s32 idx;

    obj = D_800EC410_game.roomObjs + g->roomObj;

    if (g->state == 0) {
        e = D_800EC410_game.mechanisms + g->watchEntry;
        if (e->state != 0) {
            g->state = 1;
            idx = obj->model;
            obj->flags = obj->flags & 0x7FFF;

            if (idx >= 0) {
                D_800B4E24_roomModels[idx].areaMask = 0xFFFF;
            }
        }
    }

    return 0;
}

s32 Mechanism_SpinEaseInit_8013E2A8(SpinEaseInitActor *g) {
    Mechanism *e = &D_800EC410_game.mechanisms[g->watchEntry];
    RoomObj *obj;

    if (e->state != 0) {
        g->state = 2;
        obj = &D_800EC410_game.roomObjs[g->roomObj];
        obj->unk2A = g->easeTarget;
        obj = &D_800EC410_game.roomObjs[g->roomObj + 1];
        obj->unk2A = g->easeTarget;
    } else {
        g->state = 0;
        obj = &D_800EC410_game.roomObjs[g->roomObj];
        g->easeStart0 = obj->unk2A;
        g->easeStart1 = D_800EC410_game.roomObjs[g->roomObj + 1].unk2A;
        g->loopSE = Sound_PlayLooped_800879B8(0, 0xB4);
    }

    g->unk6 = 0;
    return 0;
}

s32 Mechanism_SpinEaseUpdate_8013E3A4(StructA *g) {
    RoomObj *obj;
    Mechanism *e;
    s16 slot;

    if (g->state != 1) {
        if (g->state < 2) {
            if (g->state == 0) {
                slot = g->watchEntry;
                e = D_800EC410_game.mechanisms + slot;
                if (e->state != 0) {
                    g->state = 1;
                    g->timer = 0;
                }

                ((void (*)(s32))Mechanism_SpinEaseEffects_801426B0)(slot);
            }
        }
    } else {
        g->timer++;
        if (g->timer >= 30) {
            g->state = 2;
            Sound_StopSE_80088144(0xB4, g->loopSE);
            obj = D_800EC410_game.roomObjs + g->roomObj;
            obj->unk2A = g->easeTarget;
            obj = &D_800EC410_game.roomObjs[g->roomObj + 1];
            obj->unk2A = g->easeTarget;
        } else {
            Sound_ScaleSEVolume_80087C7C(0xB4, g->loopSE, 30 - g->timer, 30);
            obj = D_800EC410_game.roomObjs + g->roomObj;
            obj->unk2A = g->easeStart0 + (g->easeTarget - g->easeStart0) * g->timer / 30;
            obj = &D_800EC410_game.roomObjs[g->roomObj + 1];
            obj->unk2A = g->easeStart1 + (g->easeTarget - g->easeStart1) * g->timer / 30;
        }
    }

    return 0;
}

int Mechanism_LinkValueOnSignalInit_8013E59C(LinkValueOnSignalInitTask *task)
{
    Mechanism *entry = &D_800EC410_game.mechanisms[task->entry];
    RoomObj *object;
    Link *link;

    if (entry->state != 0) {
        task->state = 1;
        object = &D_800EC410_game.roomObjs[task->object];
        if (object->link >= 0) {
            link = &((Link *)D_800EC410_game.links)[object->link];
            if (link->type == 3 && link->code == 90) {
                link->value = task->value;
            }
        }
    } else {
        task->state = 0;
    }

    task->counter = 0;
    return 0;
}

int Mechanism_LinkValueOnSignalUpdate_8013E64C(LinkValueOnSignalInitTask *task)
{
    u32 base = (u32)((u8 *)&D_800EC410_game);
    Engine *engine;
    LinkValueOnSignalUpdateEntry *entry;
    Object *object;
    Link *link;
    engine = (Engine *)(base + 0x8000);

    if (task->state == 0) {
        entry = &engine->entries[task->entry];
        if (entry->state != 0) {
            task->state = 1;
            object = &engine->objects[task->object];
            if (object->link >= 0) {
                link = &engine->links[object->link];
                if (link->type == 3 && link->code == 90) {
                    link->value = task->value;
                }
            }
        }
    }

    return 0;
}

s32 Mechanism_RideSinkInit_8013E704(RideSinkInitActor *g) {
    RoomObj *obj;

    obj = D_800EC410_game.roomObjs + g->roomObj;
    g->state = 0;
    g->timer = 0;
    g->prevX = obj->x;
    g->prevY = obj->y;
    g->prevZ = obj->z;
    D_80144630_liftLoopSE = -1;
    obj->baseY = obj->y;
    return 0;
}

// Lift that sinks (y grows, up to rideLimit) while Spike stands on it or its linked chain is ridden,
// and rises back to baseY at half returnStep once a 30-frame timer runs below 0 after he leaves (at full returnStep while the watched entry's state is 1). Does nothing while playerMode is 8 or mechanisms[18].state is 1. Shares one loop-SE handle (D_80144630_liftLoopSE) across all instances.
s32 Mechanism_RideSinkUpdate_8013E774(RideSinkUpdateArg *g) {
    Mechanism *e;
    RoomObj *obj;

    if (D_800EC410_game.playerMode == 8) {
        return 0;
    }

    if (D_800EC410_game.mechanisms[18].state == 1) {
        return 0;
    }

    obj = &D_800EC410_game.roomObjs[g->roomObj];
    e = &D_800EC410_game.mechanisms[g->watchEntry];
    if (e->state == 1) {
        g->state = 1;

        if (D_80144630_liftLoopSE < 0) {
            D_80144630_liftLoopSE = Sound_PlayLooped_800879B8(0, 0xB1);
        }
    } else if (D_800EC2F8_playerFloorObj == g->roomObj || Mechanism_ChainRidden_80094B28(g->linked) != 0) {
        g->state = 2;

        if (D_80144630_liftLoopSE < 0) {
            D_80144630_liftLoopSE = Sound_PlayLooped_800879B8(0, 0xB1);
        }
    } else if (g->state != 4) {
        g->state = 3;

        if (D_80144630_liftLoopSE >= 0) {
            Sound_StopSE_80088144(0xB1, D_80144630_liftLoopSE);
            D_80144630_liftLoopSE = -1;
        }
    }

    switch (g->state) {
    case 0:
        break;
    case 1:
        g->timer = 0x1E;
        obj->y -= g->returnStep;
        if (obj->y < obj->baseY) {
            obj->y = obj->baseY;

            if (D_80144630_liftLoopSE >= 0) {
                Sound_StopSE_80088144(0xB1, D_80144630_liftLoopSE);
                D_80144630_liftLoopSE = -1;
            }
        }
        break;
    case 2:
        g->timer = 0x1E;
        D_800EC2A0_player.moveY += g->rideStep;
        obj->y += g->rideStep;
        if (obj->baseY + g->rideLimit < obj->y) {
            obj->y = obj->baseY + g->rideLimit;

            if (D_80144630_liftLoopSE >= 0) {
                Sound_StopSE_80088144(0xB1, D_80144630_liftLoopSE);
                D_80144630_liftLoopSE = -1;
            }
        }
        break;
    case 3:
        g->timer--;
        if (g->timer < 0) {
            g->state = 4;
        }
        break;
    case 4:
        obj->y -= g->returnStep / 2;
        if (obj->y < obj->baseY) {
            obj->y = obj->baseY;

            if (D_80144630_liftLoopSE >= 0) {
                Sound_StopSE_80088144(0xB1, D_80144630_liftLoopSE);
                D_80144630_liftLoopSE = -1;
            }
        }
        break;
    }

    if (g->state == 0) {
        return 0;
    }

    if (obj->model >= 0) {
        D_800B4E24_roomModels[obj->model].posY = obj->y;
    }

    if (g->linked >= 0) {
        Mechanism_CarryLinked_80094C4C(g->linked, obj, g->prevPos);
    }

    return 0;
}

s32 Mechanism_PathAppearInit_8013EA44(Arg8013EA44 *g) {
    SVECTOR scale;
    RoomObj *obj;
    Mechanism *e;
    s32 idx;
    s32 slot;

    obj = &D_800EC410_game.roomObjs[g->roomObj];
    idx = obj->model;
    obj->flags = (obj->flags & 0xFFF0) | 1;

    if (idx >= 0) {
        D_800B4E24_roomModels[idx].areaMask = 0;
    }

    slot = g->watchEntry;
    g->unk6 = 0;

    if (slot < 0) {
        goto fail;
    }

    e = &D_800EC410_game.mechanisms[slot];
    if (e->state != 1) {
        goto fail;
    }

    idx = obj->model;
    if (idx >= 0) {
        D_800B4E24_roomModels[idx].areaMask = 0xFFFF;
    }

    g->state = 3;
    // tested at the top on every pass (a plain while loop gets rotated); needed for the byte match
    while (1) {
        if (obj->unk32 >= g->endStep) {
            break;
        }

        Mechanism_PathSkipNode_8013ED24((Entity *)obj);
    }

    if (obj->model >= 0) {
        scale.vx = 0x1000;
        scale.vy = 0x1000;
        scale.vz = 0x1000;
        Matrix_FromScale_800147F0(&scale, (MATRIX *)D_800B4E24_roomModels[obj->model].rotOrMtx);
    }

    return 0;
fail:
    g->state = 0;
    return 0;
}

s32 Mechanism_PathAppearUpdate_8013EB94(Obj8013EB94 *g) {
    RoomObj *obj;
    Mechanism *e;
    s32 state;
    s32 idx;

    obj = &D_800EC410_game.roomObjs[g->roomObj];

    switch (g->state) {
    case 0:
        if (g->watchEntry >= 0) {
            e = &D_800EC410_game.mechanisms[g->watchEntry];
            state = e->state;
            if (state == 1) {
                g->state = state;
                g->timer = 0;
            }
        }
        break;
    case 1:
        g->timer = g->timer + 1;
        if (g->timer >= 0xB) {
            idx = obj->model;
            if (idx >= 0) {
                D_800B4E24_roomModels[idx].areaMask = 0xFFFF;
            }

            obj->flags = (obj->flags & 0xFFF0) | 2;
            g->state = 2;

            if (g->useSE > 0) {
                g->loopSE = Sound_PlayLooped_800879B8(0, 0xB1);
                Sound_PlaySE_800878D0(0x9B);
            }
        }
        break;
    case 2:
        if (obj->unk32 >= g->endStep) {
            obj->flags = (obj->flags & 0xFFF0) | 1;
            g->state = 3;

            if (g->useSE > 0) {
                Sound_StopSE_80088144(0xB1, g->loopSE);
                Sound_PlaySE_800878D0(0x9B);
            }
        }
        break;
    }

    return 0;
}

s32 Mechanism_PathSkipNode_8013ED24(Entity *obj) {
    Frame *frame;
    s16 next;

    if (obj->unk22 < 0) {
        return 0;
    }

    frame = &((Frame *)D_800EC410_game.pathNodes)[obj->unk22];
    obj->sizeX = frame->unk6;
    obj->sizeY = frame->unk8;
    obj->sizeZ = frame->unkA;
    next = ((Frame *)D_800EC410_game.pathNodes)[obj->unk22].next;
    obj->unk32 = obj->unk32 + 1;
    obj->unk22 = next;
    return 0;
}

s32 Mechanism_TriggerOnCountInit_8013EDA0(Arg8013D08C *g) {
    Mechanism *e;

    e = D_800EC410_game.mechanisms + g->watchEntry;
    if (e->unk16 > g->threshold) {
        Mechanism_Trigger_8008FD10(g->target1, g);
        Mechanism_Trigger_8008FD10(g->target2, g);
        g->state = 2;
    } else {
        g->state = 0;
    }

    return 0;
}

s32 Mechanism_TriggerOnCountUpdate_8013EE2C(Arg8013D08C *g) {
    s16 t;

    t = g->state;
    if (t != 1) {
        if (t < 2) {
            if (t == 0) {
                Mechanism *e;

                e = (Mechanism *)((u8 *)D_800EC410_game.mechanisms + g->watchEntry * sizeof(Mechanism));
                if (e->unk16 > g->threshold) {
                    if (D_800EC410_game.playerMode == 8) {
                        g->state = 1;
                    }
                }
            }
        }
    } else {
        if (D_800EC410_game.playerMode == 0) {
            Mechanism_Trigger_8008FD10(g->target1, g);
            Mechanism_Trigger_8008FD10(g->target2, g);

            if (g->eventCam > 0) {
                EventCam_Start_8004D3BC(g->eventCam - 1);
                D_800EC410_game.freezeFlags = 7;
            }

            g->state = 2;
        }
    }

    return 0;
}

s32 Mechanism_CamOnTriggerInit_8013EF2C(CamOnTriggerInitObj *g) {
    Mechanism *e;
    s32 state;

    e = D_800EC410_game.mechanisms + g->watchEntry;
    state = e->state;
    if (state == 1) {
        g->state = state;
    } else {
        g->state = 0;
    }

    return 0;
}

s32 Mechanism_CamOnTriggerUpdate_8013EF7C(Arg *g) {
    s32 state;
    Mechanism *e;

    if (g->state == 0) {
        e = (Mechanism *)((u8 *)D_800EC410_game.mechanisms + g->watchEntry * sizeof(Mechanism));
        state = e->state;
        if (state == 1) {
            g->state = state;
            EventCam_Start_8004D3BC(3);
            g->unk6 = 0;
            D_800EC410_game.freezeFlags = 7;
        }
    }

    return 0;
}

// ---- TV Tower -------------------------------------------------------------

void TVTower_TankCamBoard_8013F000(void)
{
    D_80144638_boardDir = D_800EC2A0_player.dir;
    Camera_ExitLook_80048450();
    Camera_EndRadarView_80048768();
}

void TVTower_TankFirstPersonSprite_8013F058(void) {
    s32 idx;
    u32 bit;
    Prim24 *p;
    OtBuf *e;

    idx = D_800EC410_game.frame & 0x1F;
    bit = D_800EC410_game.frame & 8;

    if (idx >= 0x10) {
        idx = 0x1F - idx;
    }

    idx = idx * 8 + 0x60;
    p = D_800EC410_game.prim;
    e = (OtBuf *)D_800EC410_game.db[D_800EC410_game.bufIdx].ot;
    ((u8 *) p)[3] = 5;
    p->code[0] = 0xE100021B;
    p->code[1] = (idx << 16) | (idx << 8) | idx | 0x66000000;
    p->code[2] = 0x7000A4;
    p->code[4] = 0x200038;
    p->code[3] = (bit << 10) | 0x7CED00A0;
    p->tag = (p->tag & 0xFF000000) | (e->ot[1] & 0x00FFFFFF);
    e->ot[1] = (e->ot[1] & 0xFF000000) | ((u32) p & 0x00FFFFFF);
    D_800EC410_game.prim = p + 1;
}

void TVTower_TankCamFollow_8013F148(TankCamFollowEntity *a) {
    SVECTOR vec;
    MATRIX mtx;
    Spad *sp = (Spad *)0x1F800000;
    s32 x;
    s32 y;
    s32 t;
    s32 d;

    Camera_TrackFocus_80048DF0(a);
    a->dist = (a->dist * 3 + 0x400) / 4;
    Camera_ReadDpad_8004925C(a);

    if (!(D_800E5538_padHeld & 0xA000)) {
        a->yawDiff = (a->yawDiff * 3) / 4;
    }

    d = a->yawDiff + 0x1000;
    a->yaw = (a->facing + d) % 0x1000;
    a->swingTimer = 0;
    a->recenterTimer = 0;
    Matrix_FromDirYAxis_80014AA4((SVECTOR *)D_800EC300_playerDir, (SVECTOR *)(D_800EC300_playerDir + 8), (s32)&mtx, 0);
    vec.vx = 0;
    vec.vy = 0;
    vec.vz = -a->dist;
    ApplyMatrixSV(&mtx, &vec, &vec);
    x = (s16)sp->focusDirX / 16;
    y = (s16)sp->focusDirZ;
    sp->atTargetX = sp->focusX + x;
    sp->atTargetY = sp->focusY + (vec.vy - 0x3C);
    sp->atTargetZ = sp->focusZ + y / 16;
    t = rcos(a->yaw) * a->dist;
    sp->eyeTargetY = sp->focusY - (vec.vy + 0x140);
    sp->eyeTargetX = sp->atTargetX + (t >> 12);
    sp->eyeTargetZ = sp->atTargetZ + ((rsin(a->yaw) * a->dist) >> 12);
    Camera_EaseAt_80047578((s32)a, 2, 8, 2);
    Camera_EaseEye_80047484((s32)a, 2, 4, 2);
    a->eyeY += a->inputEyeY;
    Camera_KeepEyeAboveGround_80048F8C(a);
    a->prevYaw = a->yaw;
}

// Stage camera motion hook (D_800AF220_camMotionHooks entry 9 = 0x8013F37C): at = midpoint of Spike and the camera aim point in x/z, 0x190 above Spike; eye 0x800 to Spike's +x, 3/4 of the way from Spike to the aim point in z, another 0x190 up.
void TVTower_CameraHook_8013F37C(s32 cam) {
    ScratchPad *sp;
    LocalVec vec;

    sp = (ScratchPad *)0x1F800000;
    sp->focusX = D_800EC2A0_player.posX;
    sp->focusY = D_800EC2A0_player.posY;
    sp->focusZ = D_800EC2A0_player.posZ;
    Camera_GetAimPoint_8004B914(cam, 2, &vec);
    vec.y += D_800E698A_camZoneHalfY;
    sp->atTargetX = (vec.x + (s16)sp->focusX) / 2;
    sp->atTargetY = D_800EC2A0_player.posY - 0x190;
    sp->atTargetZ = (vec.z + (s16)sp->focusZ) / 2;
    Camera_EaseAt_80047578(cam, 6, 6, 6);
    sp->eyeTargetX = sp->focusX + 0x800;
    sp->eyeTargetZ = (vec.z * 3 + (s16)sp->focusZ) / 4;
    sp->eyeTargetY = sp->atTargetY - 0x190;
    Camera_EaseEye_80047484(cam, 6, 2, 6);
}

// ---- Zako type 0x42 -------------------------------------------------------

void ZakoAI_Type42_InitPart_8013F4B0(Zako *z, UnkD80144690 *part, s32 model) {
    Zako_SetTypeModel_80052058((Zako *)part, model);
    Zako_GetAnimTable_800520C8(part, model);
    part->animFrame = 0;
    *(s16 *)&part->dir.b[6] = 3;
    part->dir = *(UnkBytes8 *)&z->dir;
    part->posX = z->posX;
    part->posY = z->posY;
    part->posZ = z->posZ;
}

void ZakoAI_Type42_DrawPart_8013F550(s32 idx) {
    Obj70 *obj;

    obj = &((Obj70 *)&D_80144690_type42Parts)[idx];
    if (Obj_IsOffscreen_80051430(obj->pos, 0, 0) == 0) {
        Matrix_FromDir_8001486C(obj->dir, obj->boneMats);
        Model_PoseBones_800157A0(obj, 3);
        Model_ProjectVerts_80016A80((Vehicle *)obj);
        Model_DrawEnvOrLit_80016EDC((OtBuf *)D_800EC410_game.db[D_800EC410_game.bufIdx].ot, &D_800E7DC0_projVerts, obj);
    }
}

s32 ZakoAI_Type42_FindFreeShot_8013F5F4(void) {
    s32 i;

    for (i = 3; i >= 0; i--) {
        if (D_80144640_type42Shots[i].timer == 0) {
            return i;
        }
    }

    return -1;
}

void ZakoAI_Type42_FireShot_8013F630(Zako *o, s16 ox, s16 oy, s16 oz, s32 mode) {
    SVECTOR v;
    ZakoType42Shot *b;
    s32 idx;
    s32 ang;
    s16 cs, sn;
    s32 d;
    s32 t;
    s32 dy;
    s32 p1, p2, p3, p4;

    idx = ZakoAI_Type42_FindFreeShot_8013F5F4();
    if (idx == -1) {
        return;
    }

    b = &D_80144640_type42Shots[idx];
    { s32 _k = 0x1000; ang = (o->heading + (o->turnStep + _k)) % 0x1000; }
    cs = rcos(ang);
    sn = rsin(ang);
    p1 = cs * oz >> 12;
    p2 = sn * ox >> 12;
    b->x = p2 + (o->posX + p1);
    b->y = o->posY - oy;
    p3 = sn * oz >> 12;
    p4 = -(cs * ox) >> 12;
    b->z = p4 + (o->posZ + p3);
    b->timer++;
    d = Vec_Length_80046638(D_800EC2A0_player.posX - b->x, 0, D_800EC2A0_player.posZ - b->z);

    if (mode != 0) {
        if (d > 0x400) {
            v.vx = D_800EC2A0_player.posX - b->x;
            v.vy = 0;
            v.vz = D_800EC2A0_player.posZ - b->z;
            VectorNormalSS(&v, &v);
            b->vx = v.vx / 72;
            b->vz = v.vz / 72;
            b->gravity = 1;
            t = d / 56;
            if (t == 0) {
                b->vy = 0;
            } else {
                { s32 _k = 0x80; b->vy = (D_800EC2A0_player.posY - (b->y + _k)) / t - t / 2; }
            }
        } else {
            v.vx = D_800EC2A0_player.posX - b->x;
            { s32 _k = 0x80; v.vy = D_800EC2A0_player.posY - (b->y + _k); }
            v.vz = D_800EC2A0_player.posZ - b->z;
            VectorNormalSS(&v, &v);
            b->vx = v.vx / 72;
            b->vy = v.vy / 72;
            b->vz = v.vz / 72;
            b->gravity = 0;
        }
    } else {
        t = d / 85;
        b->gravity = 2;
        b->vx = cs / 48;
        b->vz = sn / 48;

        if (t == 0) {
            b->vy = 0;
        } else {
            { s32 _k = 0x80; dy = D_800EC2A0_player.posY - (b->y + _k); }
            if (dy < -0x64) {
                dy = -0x64;
            }

            b->vy = dy / t - t;
        }
    }

    b->owner = o->slot;
    Obj_PlaySE_80055424(o, 0x77);
}

s32 ZakoAI_Type42_ShotHitGround_8013FA7C(Vec3s *pos) {
    return Ground_GetHeight_80043420(pos->x, pos->y, pos->z) < pos->y;
}

void ZakoAI_Type42_ShotTrail_8013FAC0(short *shot) {
    short pos[3];

    pos[0] = shot[0];
    pos[1] = shot[1];
    pos[2] = shot[2];
    Effect_Spawn_80069918(4, pos);
}

void ZakoAI_Type42_ShotBurst_8013FB00(Unk8013FB00 *shot) {
    u16 pos[3];

    pos[0] = shot->x;
    pos[1] = shot->y;
    pos[2] = shot->z;
    Effect_Spawn_80069918(0x102, pos);
}

void ZakoAI_Type42_UpdateShots_8013FB40(void) {
    Vec3s pos;
    Vec3s tmp;
    ZakoType42Shot *p;
    Zako *owner;
    s32 i;
    s32 res;
    ShotTarget *g = &D_801447E0_type42ShellModel;

    for (i = 3; i >= 0; i--) {
        p = &D_80144640_type42Shots[i];
        if (p->timer != 0) {
            p->timer++;
            p->vy += p->gravity;
            owner = &D_800E6A20_zako[p->owner];
            ZakoAI_Type42_ShotTrail_8013FAC0((short *)p);
            p->x += p->vx;
            p->y += p->vy;
            p->z += p->vz;
            res = Zako_PopHitResult_8005830C(owner, 0);
            if (ZakoAI_Type42_ShotHitGround_8013FA7C((Vec3s *)p) != 0 || owner->posY + 0x600 < p->y || res == 6) {
                tmp.x = p->x;
                tmp.y = p->y;
                tmp.z = p->z;
                pos = tmp;
                Sound_PlaySEAt_80087AF8(0x4D, (RoomObj *)&pos);
                p->timer = 0;
                ZakoAI_Type42_ShotBurst_8013FB00((Unk8013FB00 *)p);
            } else {
                g->posX = p->x;
                g->posY = p->y;
                g->posZ = p->z;
                g->dir.vx = p->vx;
                g->dir.vy = p->vy;
                g->dir.vz = p->vz;
                VectorNormalSS(&g->dir, &g->dir);
                ZakoAI_Type42_DrawPart_8013F550(3);
                owner->hit[0] = Zako_AddHitSphere_8005815C(owner, 0x64, p->x, p->y, p->z, 0x201, 0x203);
            }
        }
    }
}

void ZakoAI_Type42_InitShots_8013FD48(void) {
    s32 i;

    for (i = 3; i >= 0; i--) {
        D_80144640_type42Shots[i].timer = 0;
    }

    Zako_AddFrameHook_800575A8(ZakoAI_Type42_UpdateShots_8013FB40);
}

void ZakoAI_Type42_LoadParts_8013FD8C(Zako *z) {
    ZakoAI_Type42_InitPart_8013F4B0(z, (UnkD80144690 *)&D_80144690_type42Parts[0], 0x85);
    ZakoAI_Type42_InitPart_8013F4B0(z, (UnkD80144690 *)&D_80144690_type42Parts[1], 0x86);
    ZakoAI_Type42_InitPart_8013F4B0(z, (UnkD80144690 *)&D_80144690_type42Parts[2], 0xB4);
    ZakoAI_Type42_InitPart_8013F4B0(z, (UnkD80144690 *)&D_80144690_type42Parts[3], 0x87);
    z->unk8F = 0;
    ZakoAI_Type42_InitShots_8013FD48();
}

void ZakoAI_Type42_EmergeEffect_8013FE00(Zako *z, s32 phase) {
    SVECTOR sp18;
    SVECTOR pos;

    if ((D_800EC410_game.frame & 3) == 0) {
        memset(&pos, 0, 8);
        pos.vx = z->homeX;
        pos.vy = z->homeY;
        pos.vz = z->homeZ;
        sp18 = pos;
        Effect_SpawnRings_800702E4(&sp18, &D_80144418_emergeRings[phase * 0xA8], 1, 0, 0);
        Effect_SpawnRings_800702E4(&sp18, &D_80144418_emergeRings[phase * 0xA8 + 0x54], 1, 0, 0);
    }
}

s32 ZakoAI_Type42_Emerge_8013FEE8(Zako *z) {
    Globals *g = ((Globals *)&D_80144690_type42Parts);

    switch (z->unk8F) {
    case 0:
        g->animFrame++;
        if (g->animFrame == 1) {
            z->loopSE = Sound_AddLoopEntry_8008850C(0x70AE, 0x1000, &z->posX);
        } else if (g->animFrame == 0x18) {
            Sound_FreeLoopSlot_800881F8(z->loopSE);
            Obj_PlaySE_80055424(z, 0x5C);
        }

        if (g->animFrame < 0x14) {
            ZakoAI_Type42_EmergeEffect_8013FE00(z, 0);
        } else {
            ZakoAI_Type42_EmergeEffect_8013FE00(z, 1);
        }

        if (g->animFrame >= 0x27) {
            z->size = 0xA;
            z->unk8F = 1;
            z->loopSE = Sound_AddLoopEntry_8008850C(0x70AE, 0x1000, &z->posX);
            Zako_EnableCollision_80051DEC(z);
            Obj_Countdown_800558AC(z, 0xD);
            return 0;
        }

        return 0;
    case 1:
        ZakoAI_Type42_EmergeEffect_8013FE00(z, 1);
        z->posY -= 8;

        if (Obj_Countdown_800558AC(z, -1) == 0) {
            Sound_FreeLoopSlot_800881F8(z->loopSE);
            z->unk8F = 2;
        }

        return 0;
    case 2:
        if (g->animFrame >= 0x37) {
            return 1;
        }

        g->animFrame++;
        if (g->animFrame == 0x18) {
            Obj_PlaySE_80055424(z, 0x5E);
        }

        return 0;
    }

    return 0;
}

void ZakoAI_Type42_DrawAnimPart_801400A4(Zako *z) {
    Type42DrawAnimPartThing *p = &D_80144770_type42AnimPart;
    u16 old;
    s32 nw;

    if ((z->size != 0) && (z->flags.w & 1) && ((u16)z->status != 1)) {
        p->posX = z->posX;
        p->posY = z->posY;
        p->posZ = z->posZ;
        p->dir = *(Blk8 *)&z->dir;
        old = p->animFrame;
        nw = old + 1;
        p->animFrame = nw;

        if (z->state == 5) {
            if ((u16)(old - 2) >= 0x10) {
                p->animFrame = 4;
            }
        } else if ((u16)nw >= 4) {
            p->animFrame = 0;
        }

        ZakoAI_Type42_DrawPart_8013F550(2);
    }
}

s32 ZakoAI_Type42_CheckValidHit_8014018C(Type42CheckValidHitEntity *z) {
    if (((z->contact >> 0x1C) == 0xB) && (Player_WithinXZ_80057114(z->posX, z->posZ, 0x1200) != 0)) {
        if ((Collision_GetShape_800721D0((u16)z->contact & 0xFFF)->unk24 & 0xFF00) == 0x800) {
            return 1;
        }

        Obj_PlaySE_80055424((Zako *)z, 0x67);
        return 0;
    }

    return 0;
}

void ZakoAI_Type42_HandleSignal_8014020C(Zako *z) {
    if (z->life != 0) {
        if (z->monkeySignal == 1) {
            if (!(z->flags.w & 1)) {
                z->flags.w |= 1;
                z->state = 2;
                z->anim = 0;
                z->animFrame = z->animTable[0];
            } else {
                z->flags.w &= ~1;
                z->state = 2;
                z->anim = 1;
                z->animFrame = z->animTable[2];
            }
        }
    } else {
        z->status = 2;
    }
}

s32 ZakoAI_Type42_TakeHit_80140298(Zako *self) {
    Vec3u sp18;
    Vec3u pos;
    s32 life;
    s32 left;

    // CheckValidHit takes the zako; self reaches it through a0
    if ((self->state != 5) && (self->state != 2) && (((s32 (*)(void))ZakoAI_Type42_CheckValidHit_8014018C)() != 0)) {
        memset(&pos, 0, 8);
        pos.x = self->posX;
        pos.y = self->posY;
        pos.z = self->posZ;
        sp18 = pos;
        Effect_Spawn_80069918(5, (short *)&sp18);
        Effect_Spawn_80069918(0x108, (short *)&sp18);
        life = self->life;
        self->status = 0;

        if (life != 0) {
            left = life - 1;
            self->life = left;

            if (((left & 0xFF) != 0) && ((self->flags.w & 1) != 0)) {
                self->state = 5;
                self->anim = 4;
                self->animFrame = self->animTable[8];
                Obj_PlaySE_80055424(self, 0x78);
            } else {
                self->life = 0;
                Zako_SpawnEffect_80057524(self, 0x102, 0, 0x12C, 0);
                Obj_PlaySE_80055424(self, 0x79);
                self->status = 2;
                self->velY = -0x5A;
                self->state = 6;
                self->rotZ = 0;
                self->rotX = 0;
                self->flags.w &= ~1;
                self->anim = 1;
                self->flags.w = (self->flags.w & 0xFF3FFFFF) | 0x400000;
                self->animFrame = self->animTable[2];
                Zako_SetTypeModel_80052058(self, 0x8D);
            }

            Obj_TurnToward_8005687C(self, D_800EC2A0_player.posX - self->posX, D_800EC2A0_player.posZ - self->posZ, 0, 0x1000);
            return 1;
        }

        Obj_PlaySE_80055424(self, 0x60);
        return 1;
    }

    return 0;
}

void ZakoAI_Type42_DrawGlow_801404A4(Zako *z, s32 flag) {
    u16 pos[3];
    SubA *p;

    p = (SubA *)z->attach0;
    pos[0] = z->posX;
    pos[1] = p->y + 0xF0;
    pos[2] = z->posZ;
    Effect_DrawGlow_8006AC50(pos, 2, flag != 0);
}

s32 ZakoAI_Type42_ReloadTime_801404EC(Zako *self) {
    s32 dist;
    s32 ret;

    dist = Vec_Length_80046638(D_800EC2A0_player.posX - self->posX, 0, D_800EC2A0_player.posZ - self->posZ);
    if (dist >= 0x400) {
        ret = (dist * 50) / 3584;
    } else {
        ret = 30;
    }

    return ret;
}

void ZakoAI_Type42_AddBodyHitSphere_80140578(Zako *z) {
    u8 cooldown;

    if (z->size != 0) {
        if (z->state != 7) {
            cooldown = z->unkDE;
            if (cooldown != 0) {
                z->unkDE = cooldown - 1;
                return;
            }

            if (Zako_PopHitResult_8005830C(z, 1) == 6) {
                z->unkDE = 0xA;
                return;
            }

            z->hit[1] = Zako_AddHitSphereNear_80058240(z, 0x96,
                (s16)(z->posX + ((z->dir.vx * 0x7D) >> 0xB)),
                (s16)(z->posY - 0xC8),
                (s16)(z->posZ + ((z->dir.vz * 0x7D) >> 0xB)),
                0, 0x100);
        }
    }
}

void ZakoAI_Type42_DeathBursts_80140670(Zako *self) {
    Vec3s pos;
    s32 base;
    s32 angle;

    if ((D_800EC410_game.frame == ((D_800EC410_game.frame / 5) * 5)) || (D_800EC410_game.frame == ((D_800EC410_game.frame / 17) * 17))) {
        base = self->heading + (((s32) ((u16) (D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1) >> 8) << 12) / 510);
        angle = (base + 0xC00) % 0x1000;
        pos.x = self->posX + ((rcos(angle) << 8) >> 12);
        pos.y = self->posY - (((u16) (D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1) >> 9) + 0xFA);
        pos.z = self->posZ + ((rsin(angle) << 8) >> 12);
        Effect_Spawn_80069918(0x102, (short *)&pos);
        Obj_PlaySE_80055424(self, 0x4D);
        Obj_PlaySE_80055424(self, 0x6C);
    }
}

void ZakoAI_Type42_Update_801407DC(Zako *a) {
    Vec3s v;

    if (((a->flags.w >> 3) & 1) == 0) {
        a->collFlags = -0x3EFF;
        a->life = 5;
        a->flags.bits.hittable = 0;
        a->flags.bits.b24 = 1;
        a->flags.bits.b15 = 0;
        a->flags.bits.b0 = 0;
        a->radius = 0xFA;
        a->flags.bits.b0 = 0;
        a->height = 0x1EA;
        a->attack = 0;
        a->size = 0;
        a->flags.bits.hasAttach = 1;
        a->attach0 = Zako_AllocAttachPoint_80057160(a, 7, 0xD9);
        Zako_DisableCollision_80051E54(a);
        a->unkDE = 0;

        if (a->pathLen != 0) {
            Zako_FacePathPoint_8005868C(a, 1);
        }

        a->anim = 2;
        a->posY = a->homeY;
        a->homeY -= 0x68;
        a->animFrame = ((Type06UpdateEntry *)a->animTable)[2].start;
        ZakoAI_Type42_LoadParts_8013FD8C(a);
        a->flags.w |= 8;
    }

    Zako_EmptyStub_80058154(a, a->radius);

    if (ZakoAI_Type42_TakeHit_80140298(a) == 0) {
        ZakoAI_Type42_HandleSignal_8014020C(a);
        a->monkeySignal = 0;

        switch (a->state) {
        case 5:
            if (a->animFrame >= ((Type06UpdateEntry *)a->animTable)[a->anim].end) {
                a->state = 3;
                a->anim = 0;
                a->animFrame = ((Type06UpdateEntry *)a->animTable)[0].start;
                Obj_Countdown_800558AC(a, 0);
            }
            break;
        case 6:
            a->status = 2;
            a->velY += 7;
            a->posY += a->velY;
            a->rotX += 5;
            a->rotZ += 5;
            ZakoAI_Type42_DeathBursts_80140670(a);
            Zako_ClampAnimFrame_800570F4(a, ((Type06UpdateEntry *)a->animTable)[a->anim].end);

            if (a->homeY + 100 < a->posY) {
                a->posY = a->homeY + 100;
                a->state = 7;
                Obj_PlaySE_80055424(a, 0x4D);
                Effect_Explosion_8006B450(a->posX, a->posY, a->posZ);
            }
            break;
        case 7:
            a->status = 2;
            Zako_ClampAnimFrame_800570F4(a, ((Type06UpdateEntry *)a->animTable)[a->anim].end);

            if (D_800EC410_game.frame % 20 < 5) {
                v.x = a->posX + ((((u16)(D_800AE9D2_rand2 = D_800AE9D2_rand2 * 5 + 1)) >> 8) - 0x80) * 2;
                v.y = a->posY - (((u16)(D_800AE9D2_rand2 = D_800AE9D2_rand2 * 5 + 1)) >> 8) - 0x12C;
                v.z = a->posZ + ((((u16)(D_800AE9D2_rand2 = D_800AE9D2_rand2 * 5 + 1)) >> 8) - 0x80) * 2;
                Effect_Spawn_80069918(7, (short *)&v);
                Effect_SpawnZigzag_80070BD0(&a->posX, 1, 0, 0x100);

                if ((((D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1) >> 8) & 0xF) == 0) {
                    Obj_PlaySE_80055424(a, 0x5B);
                }
            }
            break;
        case 2:
            if (!(a->flags.w & 1)) {
                a->size = 0;
                a->posY = a->homeY + 0x68;
                Zako_DisableCollision_80051E54(a);
                a->unkDE = 0;
                ZakoAI_Type42_LoadParts_8013FD8C(a);

                if (a->loopSE != -1) {
                    Sound_FreeLoopSlot_800881F8(a->loopSE);
                }

                a->loopSE = -1;
            } else if (ZakoAI_Type42_Emerge_8013FEE8(a) != 0) {
                a->state = 3;
                a->anim = 0;
                a->animFrame = ((Type06UpdateEntry *)a->animTable)[0].start;
                Obj_Countdown_800558AC(a, 0xF);
            }
            break;
        case 3:
            Obj_TurnToward_8005687C(a, D_800EC2A0_player.posX - a->posX, D_800EC2A0_player.posZ - a->posZ, 0, a->turnSpeed);
            ZakoAI_Type42_DrawGlow_801404A4(a, 0);

            if (Obj_Countdown_800558AC(a, -1) == 0) {
                if (Zako_SeesPlayer_800567D8(a, 0x5A, 0xB50, 0x1200) != 0) {
                    a->state = 4;
                    a->anim = 3;
                    a->animFrame = ((Type06UpdateEntry *)a->animTable)[3].start;
                }
            }
            break;
        case 4:
            Obj_TurnToward_8005687C(a, D_800EC2A0_player.posX - a->posX, D_800EC2A0_player.posZ - a->posZ, 0, a->turnSpeed);

            if (a->animFrame == ((Type06UpdateEntry *)a->animTable)[a->anim].start + 15) {
                ZakoAI_Type42_FireShot_8013F630(a, 0, 0xC8, 0x1C2, 0);
            }

            ZakoAI_Type42_DrawGlow_801404A4(a, 1);

            if (a->animFrame >= ((Type06UpdateEntry *)a->animTable)[a->anim].end) {
                a->state = 3;
                a->anim = 0;
                a->animFrame = ((Type06UpdateEntry *)a->animTable)[0].start;
                Obj_Countdown_800558AC(a, ZakoAI_Type42_ReloadTime_801404EC(a));
            }
            break;
        }

        ZakoAI_Type42_AddBodyHitSphere_80140578(a);
    }

    ZakoAI_Type42_DrawPart_8013F550(0);
    ZakoAI_Type42_DrawPart_8013F550(1);
    ZakoAI_Type42_DrawAnimPart_801400A4(a);
}

// ---- Zako type 0x48 -------------------------------------------------------

void ZakoAI_Type48_CheckHit_80140DAC(Zako *z) {
    EntityB *shape;

    if ((z->contact >> 28) == 0xB) {
        shape = (EntityB *)Collision_GetShape_800721D0(((u16) z->contact) & 0xFFF);
        if ((shape->unk24 & 0xFF00) == 0x800) {
            z->prevAnim = z->anim;
            z->anim = z->hitAnim;
            z->animFrame = ((AnimEntry *)z->animTable)[z->anim].start;
            Zako_TakeHit_80052600(z);
            Zako_PlayHitEffect_80052884(z);
            return;
        }

        Obj_PlaySE_80055424(z, 0x67);
        Zako_SpawnDeflectSparks_8005746C(z, (s16) (shape->x - z->posX), (s16) (z->posY - shape->y), (s16) (shape->z - z->posZ));
    }
}

// ZAKO type 0x48 (D_800AF430_zakoHandlers direct): follows its path with 30 life; only hits whose shape has unk24 & 0xFF00 == 0x800 hurt it, others play SE 0x67 and spawn deflect sparks.
void ZakoAI_Type48_Update_80140E94(Zako *z) {
    if (!((z->flags.w >> 3) & 1)) {
        z->turnSpeed = 0x5B;
        z->shadowSize = 0xDC;
        z->radius = 0xDC;
        z->height = 0x1AE;
        z->size = 0xD;
        z->life = 0x1E;
        z->hitAnim = 1;
        z->drops = 1;
        z->collFlags = -0x7EFF;
        z->weight = 0xA;
        z->attack = 0;
        z->anim = 0;
        z->flags.w &= ~0x1000;
        z->animFrame = *z->animTable;
        z->flags.w |= 8;
    }

    Zako_EmptyStub_80058154(z, z->radius);

    if (z->state == 1) {
        Zako_FollowPath_800585F0(z, Zako_AnimPhaseWave_80056030(z, 0x12, 2, 0), 0, 0);

        if (z->turnLeft == 0) {
            Obj_ApplyVelocity_80055510(z);
        }
    }

    ZakoAI_Type48_CheckHit_80140DAC(z);
}

// ---- Zako type 0x06 -------------------------------------------------------

s32 ZakoAI_Type06_PlayerInRange_80140FA0(Zako *z) {
    return Zako_IsPlayerOutOfRange_8005656C(z, z->homeX, z->posY, z->homeZ, z->searchRadius) == 0;
}

s32 ZakoAI_Type06_CheckAlert_80140FD4(Zako *z) {
    if (ZakoAI_Type06_PlayerInRange_80140FA0(z) != 0) {
        z->state = 3;
        z->unk8F = 0;
        Obj_Countdown_800558AC(z, 0x1E);
        Obj_PlaySE_80055424(z, 0x9E);
    } else {
        return 0;
    }

    return 1;
}

void ZakoAI_Type06_SetFlashModel_8014102C(s32 z, s32 flash) {
    if (flash != 0) {
        Zako_SetTypeModel_80052058((Zako *)z, 0xC);
    } else {
        Zako_SetTypeModel_80052058((Zako *)z, 6);
    }
}

void ZakoAI_Type06_ShootAtPlayer_8014105C(Type06ShootAtPlayerThing *z, s32 yOfs, s32 fwd) {
    SVECTOR pos;
    SVECTOR dir;
    SVECTOR *p;
    s32 speed;
    s32 dx;
    s32 dz;

    speed = 0x20;

    if (D_800E78AC_zakoValue2 != 0) {
        speed = D_800E78AC_zakoValue2;
    }

    dir.vx = D_800EC2A0_player.posX - z->posX;
    p = &dir;
    dir.vy = yOfs + (D_800EC2A0_player.posY - (z->posY + 0x80));
    dir.vz = D_800EC2A0_player.posZ - z->posZ;
    VectorNormalSS(p, p);
    dir.vx = dir.vx / speed;
    dir.vy = dir.vy / speed;
    dir.vz = dir.vz / speed;
    dx = z->dirX * (s16)fwd;
    dz = z->dirZ * (s16)fwd;
    pos.vx = z->posX + (dx >> 12);
    pos.vy = z->posY - yOfs;
    pos.vz = z->posZ + (dz >> 12);
    EnemyShot_Spawn_80059324(&pos, z, 2, p);
}

void ZakoAI_Type06_Fire_80141214(s32 z) {
    ZakoAI_Type06_ShootAtPlayer_8014105C((Type06ShootAtPlayerThing *)z, 0, 0);
    Obj_PlaySE_80055424((Zako *)z, 0xA0);
}

void ZakoAI_Type06_CheckHit_8014124C(Zako *actor) {
    if ((actor->contact >> 0x1C) == 0xB) {
        ((void (*)(void))Zako_TakeHit_80052600)();
        Zako_PlayHitEffect_80052884(actor);
    }
}

void ZakoAI_Type06_ResetModel_80141290(Zako *z) {
    Zako_SetTypeModel_80052058(z, 6);
    z->unk8F = 0;
}

s32 ZakoAI_Type06_CheckPlayerLeft_801412BC(Zako *z) {
    if (ZakoAI_Type06_PlayerInRange_80140FA0(z) == 0) {
        ZakoAI_Type06_ResetModel_80141290(z);
        z->state = 1;
        return 1;
    }

    return 0;
}

// ZAKO type 6 (level 22 only): follows its path; at each path point it stops, turns toward Spike, sweeps its heading back and forth and turns to the next point (states 2/4/5/6). Only while stopped, if Spike is within searchRadius of its home (SE 0x9E), it turns to him, flashes between models 6 and 0xC for 30 frames and fires one EnemyShot_Spawn kind-2 shot (SE 0xA0).
void ZakoAI_Type06_Update_801412FC(Zako *self) {
    Point *p;
    s16 d;

    if (((self->flags.w >> 3) & 1) == 0) {
        self->shadowSize = 0x64;
        self->turnSpeed = 0x5B;
        self->radius = 0x96;
        self->size = 0xA;
        self->weight = 0xA;
        self->attack = 0x201;
        self->collFlags = -0x7DFD;
        self->drops = 3;
        self->loopSE = -1;
        self->height = 0;
        self->unkA8 = 0;
        self->pathIdx = 0;
        self->flags.w &= ~0x1000;
        self->flags.w &= ~0x3000000;
        self->flags.w |= 0x2000000;
        Zako_WarpToPathPoint_80058658(self, 0);
        self->anim = 0;
        self->posY = self->homeY - 0x1A4;
        self->animFrame = ((Type06UpdateEntry *)self->animTable)[0].start;
        self->flags.w |= 8;
    }

    Zako_EmptyStub_80058154(self, self->radius);

    switch (self->state) {
    case 1:
        if (self->countdown != 0) {
            self->countdown--;
        }

        if (Zako_FollowPath_800585F0(self, 0x28, 1, 0) != 0 && self->countdown == 0) {
            self->state = 2;
            Obj_Countdown_800558AC(self, 0x28);
            self->turnLeft = 0;
        } else if (self->turnLeft == 0) {
            Obj_ApplyVelocity_80055510(self);
        }
        break;
    case 2:
        if (ZakoAI_Type06_CheckAlert_80140FD4(self) == 0 && Obj_Countdown_800558AC(self, -1) == 0) {
            self->state = 4;
            Obj_TurnToward_8005687C(self, D_800EC2A0_player.posX - self->posX, D_800EC2A0_player.posZ - self->posZ, 0, self->turnSpeed);
        }
        break;
    case 4:
        if (self->turnLeft == 0) {
            self->state = 5;
            self->orbitAngle = 0;
            self->turnStep = self->heading;
        }

        ZakoAI_Type06_CheckAlert_80140FD4(self);
        break;
    case 5:
        self->orbitAngle += 0x5B;
        if (self->orbitAngle > 0x1000) {
            self->orbitAngle = self->orbitAngle % 0x1000;
            self->state = 6;
            p = &((Point *)self->path)[self->pathIdx];
            Obj_TurnToward_8005687C(self, p->x - self->posX, p->z - self->posZ, 0, self->turnSpeed);
        } else {
            d = (((rsin(self->orbitAngle) << 10) >> 12) + 0x1000) % 0x1000;
            self->heading = (self->turnStep + d + 0x1000) % 0x1000;
            self->dir.vx = rcos(self->heading);
            self->dir.vz = rsin(self->heading);
            ZakoAI_Type06_CheckAlert_80140FD4(self);
        }
        break;
    case 6:
        if (self->turnLeft == 0) {
            self->state = 1;
        }

        ZakoAI_Type06_CheckAlert_80140FD4(self);
        break;
    case 3:
        self->unk8F ^= 1;
        ZakoAI_Type06_SetFlashModel_8014102C((s32)self, self->unk8F);
        Obj_TurnToward_8005687C(self, D_800EC2A0_player.posX - self->posX, D_800EC2A0_player.posZ - self->posZ, 0, 0xB6);

        if (ZakoAI_Type06_CheckPlayerLeft_801412BC(self) == 0 && Obj_Countdown_800558AC(self, -1) == 0) {
            self->state = 7;
            ZakoAI_Type06_Fire_80141214((s32)self);
            ZakoAI_Type06_ResetModel_80141290(self);
        }
        break;
    case 7:
        if ((self->contact >> 28) == 6) {
            self->state = 1;
            Obj_Countdown_800558AC(self, 0x2D);
        } else if (Zako_FollowPath_800585F0(self, 0x28, 1, 0) != 0) {
            self->state = 2;
            Obj_Countdown_800558AC(self, 0x28);
            self->turnLeft = 0;
        } else {
            Obj_ApplyVelocity_80055510(self);
        }
        break;
    }

    ZakoAI_Type06_CheckHit_8014124C(self);
}

// ---- Zako type 0x12 -------------------------------------------------------

void ZakoAI_Type12_Spark_8014173C(Zako *e, s32 mode) {
    u32 temp;

    switch (mode) {
    case 0:
        Zako_SetTypeModel_80052058(e, 0xA8);
        break;
    case 1:
        Zako_SetTypeModel_80052058(e, 0x17);
        break;
    case 2:
        Zako_SetTypeModel_80052058(e, 0xA9);
        break;
    }

    Effect_SpawnZigzag_80070BD0(&e->posX, 1, 0, 0xC8);

    if (Player_WithinXZ_80057114(e->posX, e->posZ, 0x600) != 0) {
        if (D_800EC410_game.frame % 5 != 0) {
            temp = D_800AE9D0_rand1 * 5 + 1;
            D_800AE9D0_rand1 = temp;

            if (((temp >> 8) & 3) != 0) {
                return;
            }
        }

        Obj_PlaySE_80055424(e, 0x5B);
    }
}

s32 ZakoAI_Type12_ShouldChase_80141840(Zako *z, s32 arg1) {
    u32 ret;
    u32 pastGate;
    u8 temp_s2;

    pastGate = (D_800EC2C8_playerPosY < D_80144850_type12HeightGate) ^ 1;
    temp_s2 = pastGate;

    if (arg1 != 0) {
        ret = 0;

        if (Zako_SeesPlayerFromHome_80056694(z, 0x5A, 0xB50) != 0) {
            ret = ret < pastGate;
        }

        return ret;
    }

    ret = 0;

    if (Zako_IsPlayerOutOfRange_8005656C(z, z->homeX, z->posY, z->homeZ, z->areaRadius) == 0) {
        ret = ret < temp_s2;
    }

    return ret;
}

s32 ZakoAI_Type12_PlayerInBox_801418D8(Zako *z, s32 range) {
    s32 ret = 0;

    if (((D_800EC2C4_playerPosX - z->posX) >= 0 ? (D_800EC2C4_playerPosX - z->posX) < range : (z->posX - D_800EC2C4_playerPosX) < range) &&
        ((D_800EC2C8_playerPosY - z->posY) >= 0 ? (D_800EC2C8_playerPosY - z->posY) < range : (z->posY - D_800EC2C8_playerPosY) < range) &&
        ((D_800EC2CC_playerPosZ - z->posZ) >= 0 ? (D_800EC2CC_playerPosZ - z->posZ) < range : (z->posZ - D_800EC2CC_playerPosZ) < range)) {
        ret = 1;
    }

    return ret;
}

void ZakoAI_Type12_Rest_80141998(Zako *actor) {
    u16 random;
    actor->state = 1;
    actor->anim = 0;
    D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1;
    random = D_800AE9D0_rand1;
    actor->animFrame = ((Animation *)actor->animTable)[0].start;
    Obj_Countdown_800558AC(actor, (random >> 9) + 0x40);
}

void ZakoAI_Type12_StartChase_801419F0(Zako *z) {
    z->state = 3;
    z->anim = 0;
    z->animFrame = *z->animTable;
    z->unkA8 = 0;
    z->flags.w |= 0x10000;
}

int ZakoAI_Type12_Sign_80141A20(int value)
{
    if (value == 0) {
        return 0;
    }

    if (value > 0) {
        return 1;
    }

    return -1;
}

void ZakoAI_Type12_EaseTilt_80141A40(s16 *p, s32 a) {
    if (*p > 0) {
        *p -= 5;
        if (*p > a) {
            *p = a;
        }
    } else if (*p < 0) {
        *p += 5;
        if (*p < -a) {
            *p = -a;
        }
    }
}

// scaleX (0xC2) is reused here to hold last frame's unkA8, not a scale.
void ZakoAI_Type12_Tilt_80141A98(Zako *z) {
    z->rotX += ZakoAI_Type12_Sign_80141A20(z->unkA8 - z->scaleX) * 20;
    ZakoAI_Type12_EaseTilt_80141A40(&z->rotX, 0x17C);
    z->scaleX = z->unkA8;
}

void ZakoAI_Type12_MoveTo_80141AF8(Zako *self, s16 x, s16 y, s16 z) {
    if (self->flags.h[1] & 1) {
        Zako_StepSpeedRamp_80056DE4(self, 0x1E, 0x14, 0);
    }

    Zako_MoveToPoint_80055738(self, x, y, z, (s32) ((u16)self->unkA8 << 0x10) >> 0x13);
    Zako_TurnToPlayer_8005698C(self);

    if (Zako_IsOutsideArea_80055390(self, 0) == 0) {
        Obj_ApplyVelocity_80055510(self);
    }
}

void ZakoAI_Type12_TurnStep_80141BB0(Zako *z) {
    s16 h;

    h = (z->heading + z->turnSpeed) % 0x1000;
    z->heading = h;
    z->dir.vx = rcos(h);
    z->dir.vz = rsin(z->heading);
    z->turnLeft = 0;
}

void ZakoAI_Type12_ReturnHome_80141C1C(Zako *z) {
    if (((int (*)(Zako *, s16, s16, s16, int))Zako_MoveToPoint_80055738)(z, z->homeX, z->homeY, z->homeZ, 0xA) == 0) {
        Obj_ApplyVelocity_80055510(z);
        return;
    }

    ZakoAI_Type12_TurnStep_80141BB0(z);
}

void ZakoAI_Type12_AddHitSphere_80141C74(Zako *z) {
    if (!(z->flags.w & 1)) {
        if (Zako_PopHitResult_8005830C(z, 0) == 6) {
            z->flags.w |= 1;
            return;
        }

        z->hit[0] = Zako_AddHitSphereNear_80058240(z, 0xC8, (s16)z->posX, (s16)z->posY, (s16)z->posZ, 0x401, 0x202);
    }
}

void ZakoAI_Type12_Update_80141CFC(Zako *z) {
    if (((z->flags.w >> 3) & 1) == 0) {
        z->turnSpeed = 0x5B;
        D_80144850_type12HeightGate = -0x365;
        z->shadowSize = 0;
        z->scaleX = 0;
        z->unkA8 = 0;
        z->anim = 0;
        z->flags.w = (z->flags.w & ~0xC00000) | 0x400000;
        z->animFrame = ((Type06UpdateEntry *)z->animTable)[0].start;
        z->animFrame = (((Type06UpdateEntry *)z->animTable)[z->anim].end * (RND() >> 8)) / 255;
        Zako_SetTypeModel_80052058(z, 0xA9);
        Obj_Countdown_800558AC(z, (RND() >> 9) + 0x40);
        z->flags.w |= 8;
    }

    switch (z->state) {
    case 1:
        if (ZakoAI_Type12_ShouldChase_80141840(z, 1) != 0) {
            ZakoAI_Type12_StartChase_801419F0(z);
        } else {
            ZakoAI_Type12_ReturnHome_80141C1C(z);
        }

        if (Obj_Countdown_800558AC(z, -1) == 0) {
            z->state = 2;
            z->anim = 1;
            z->animFrame = ((Type06UpdateEntry *)z->animTable)[1].start;
            Obj_Countdown_800558AC(z, 0xF);
        }
        break;
    case 2:
        if (ZakoAI_Type12_ShouldChase_80141840(z, 1) != 0) {
            ZakoAI_Type12_StartChase_801419F0(z);
            ZakoAI_Type12_Spark_8014173C(z, 2);
        } else {
            ZakoAI_Type12_Spark_8014173C(z, D_800EC410_game.frame & 1);
            ZakoAI_Type12_ReturnHome_80141C1C(z);
        }

        if (Obj_Countdown_800558AC(z, -1) == 0) {
            ZakoAI_Type12_Rest_80141998(z);
            ZakoAI_Type12_Spark_8014173C(z, 2);
        }
        break;
    case 3:
        if (ZakoAI_Type12_ShouldChase_80141840(z, 0) == 0) {
            z->state = 5;
            Obj_Countdown_800558AC(z, 0xA);
        } else {
            ((void (*)(Zako *, s32, s32, s32))ZakoAI_Type12_MoveTo_80141AF8)(z, D_800EC2A0_player.posX, D_800EC2A0_player.posY, D_800EC2A0_player.posZ);

            if (ZakoAI_Type12_PlayerInBox_801418D8(z, 0x96) != 0) {
                z->state = 4;
                z->anim = 1;
                z->animFrame = ((Type06UpdateEntry *)z->animTable)[1].start;
                z->flags.w &= ~1;
                Obj_Countdown_800558AC(z, 0x1E);
                z->unkA8 = 0;
            }
        }
        break;
    case 4:
        ZakoAI_Type12_Spark_8014173C(z, D_800EC410_game.frame & 1);
        ZakoAI_Type12_AddHitSphere_80141C74(z);

        if (Obj_Countdown_800558AC(z, -1) == 0) {
            z->state = 5;
            z->anim = 0;
            z->animFrame = ((Type06UpdateEntry *)z->animTable)[0].start;
            ZakoAI_Type12_Spark_8014173C(z, 2);
            Obj_Countdown_800558AC(z, 0x3C);
        }
        break;
    case 5:
        if (Obj_Countdown_800558AC(z, -1) == 0) {
            ZakoAI_Type12_Rest_80141998(z);
        }
        break;
    }

    ZakoAI_Type12_Tilt_80141A98(z);
}

// ---- Mechanisms -----------------------------------------------------------

s32 Mechanism_ShellShardsInit_80142058(void) {
    s32 i;

    for (i = 0x3F; i >= 0; i--) {
        D_80144858_shellShards[i].life = 0;
    }

    return 0;
}

// ---- TV Tower -------------------------------------------------------------

void TVTower_AddShards_80142080(u16 *pos, s32 count) {
    Particle *p;
    s32 i;
    u16 x;
    u16 y;
    u16 z;

    x = pos[0];
    y = pos[1];
    z = pos[2];

    for (i = 0x3F; i >= 0; i--) {
        p = &D_80144858_shellShards[i];
        if (p->life == 0) {
            D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1;
            p->life = ((D_800AE9D0_rand1 >> 8) & 0x1F) + 0x28;
            D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1;
            p->x = x + ((D_800AE9D0_rand1 >> 8) - 0x80);
            D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1;
            p->y = y - ((D_800AE9D0_rand1 >> 8) - 0x80);
            D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1;
            p->z = z + ((D_800AE9D0_rand1 >> 8) - 0x80);
            D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1;
            p->vx = ((s32)((D_800AE9D0_rand1 >> 8) - 0x80)) / 4;
            D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1;
            p->vy = -((D_800AE9D0_rand1 >> 8) & 0x3F) - 8;
            D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1;
            p->vz = ((s32)((D_800AE9D0_rand1 >> 8) - 0x80)) / 4;

            if (--count == 0) {
                break;
            }
        }
    }
}

// ---- Mechanisms -----------------------------------------------------------

s32 Mechanism_ShellShardsUpdate_80142200(void) {
    Scratch *sp = (Scratch *)0x1F800000;
    Particle *p;
    PolyG3 *prim;
    Tag *ot;
    s32 i;
    s32 v;

    sp->base = D_800E7980_viewMatrix;
    v = (((D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1) >> 8) & 0xF) + 8;
    sp->tri[0].v[0].vx = -v;
    sp->tri[0].v[0].vy = -v;
    sp->tri[0].v[0].vz = 0;
    sp->tri[0].v[1].vx = v;
    sp->tri[0].v[1].vy = -v;
    sp->tri[0].v[1].vz = 0;
    sp->tri[0].v[2].vx = 0;
    sp->tri[0].v[2].vy = v;
    sp->tri[0].v[2].vz = 0;
    sp->tri[1].v[0].vx = -v * 2;
    sp->tri[1].v[0].vy = -v * 2;
    sp->tri[1].v[0].vz = 0;
    sp->tri[1].v[1].vx = v * 2;
    sp->tri[1].v[1].vy = -v * 2;
    sp->tri[1].v[1].vz = 0;
    sp->tri[1].v[2].vx = 0;
    sp->tri[1].v[2].vy = v * 2;
    sp->tri[1].v[2].vz = 0;
    sp->tri[2].v[0].vx = -v / 3;
    sp->tri[2].v[0].vy = -v * 2;
    sp->tri[2].v[0].vz = 0;
    sp->tri[2].v[1].vx = v / 3;
    sp->tri[2].v[1].vy = -v * 2;
    sp->tri[2].v[1].vz = 0;
    sp->tri[2].v[2].vx = 0;
    sp->tri[2].v[2].vy = v * 3;
    sp->tri[2].v[2].vz = 0;
    sp->tri[3].v[0].vx = -v / 2;
    sp->tri[3].v[0].vy = -v / 2;
    sp->tri[3].v[0].vz = 0;
    sp->tri[3].v[1].vx = v / 2;
    sp->tri[3].v[1].vy = -v / 2;
    sp->tri[3].v[1].vz = 0;
    sp->tri[3].v[2].vx = 0;
    sp->tri[3].v[2].vy = v / 2;
    sp->tri[3].v[2].vz = 0;
    prim = (PolyG3 *)D_800EC410_game.prim;
    ot = (Tag *)D_800EC410_game.db[D_800EC410_game.bufIdx].ot;

    for (i = 63; i >= 0; i--) {
        p = &D_80144858_shellShards[i];
        if (p->life != 0) {
            p->life--;
            p->x += p->vx;
            p->y += p->vy;
            p->z += p->vz;
            p->vy += 3;
            sp->rot.vx = (p->life << 7) & 0xFFF;
            sp->rot.vy = (p->life << 7) & 0xFFF;
            sp->rot.vz = (p->life << 7) & 0xFFF;
            RotMatrixZYX(&sp->rot, &sp->m);
            sp->m.t[0] = p->x;
            sp->m.t[1] = p->y;
            sp->m.t[2] = p->z;
            CompMatrix(&sp->base, &sp->m, &sp->m);
            SetRotMatrix(&sp->m);
            SetTransMatrix(&sp->m);
            gte_ldv3c(&sp->tri[i & 3]);
            gte_rtpt();
            gte_stsxy3c(sp->sxy);
            gte_stszotz(&sp->otz);

            if ((u32)(sp->otz - 1) < 0xFFF) {
                prim->tag.len = 6;
                prim->c0 = 0x32648080;
                prim->c1 = 0x405050;
                prim->c2 = 0x182020;
                prim->xy0 = sp->sxy[0];
                prim->xy1 = sp->sxy[1];
                prim->xy2 = sp->sxy[2];
                prim->tag.addr = ot[sp->otz].addr;
                ot[sp->otz].addr = (u32)prim;
                prim++;
                ((Tpage *)prim)->tag.len = 1;
                ((Tpage *)prim)->code = 0xE1000220;
                ((Tpage *)prim)->tag.addr = ot[sp->otz].addr;
                ot[sp->otz].addr = (u32)prim;
                prim = (PolyG3 *)((Tpage *)prim + 1);
            }
        }
    }

    D_800EC414_gamePrim = (u8 *)prim;
    return 0;
}

// ---- TV Tower -------------------------------------------------------------

void TVTower_TankShellImpact_8014263C(s32 pos, s32 arg1) {
    TVTower_AddShards_80142080((u16 *)pos, 0x20);
    Effect_SpawnRings_800702E4((SVECTOR *)pos, (void *)&D_800B1D5C_ringTemplate2[0], 1, 0, arg1);
    Effect_SpawnRings_800702E4((SVECTOR *)pos, (void *)&D_800B1D5C_ringTemplate2[0x2A0], 1, 0, arg1);
}

// ---- Mechanisms -----------------------------------------------------------

// Called by Mechanism_SpinEaseUpdate every frame until signalled: spawns effect 0xC8 three times at x -0x1000 with random y/z; the y band depends on whether Spike is above y -0x794.
void Mechanism_SpinEaseEffects_801426B0(void) {
    SVECTOR v;
    s32 i;

    if (D_800EC2C8_playerPosY < -0x794) {
        for (i = 0; i < 3; i++) {
            v.vx = -0x1000;
            v.vy = (((D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1) >> 8) - 0x80) * 6 - 0xD5B;
            v.vz = (((D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1) >> 8) - 0x80) * 6 + 0x12C;
            Effect_SpawnFrom_8006974C(0xC8, &v, D_80144608_effectScripts, 0);
        }
    } else {
        for (i = 0; i < 3; i++) {
            v.vx = -0x1000;
            v.vy = (((D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1) >> 8) - 0x80) * 6 - 0x17F;
            v.vz = (((D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1) >> 8) - 0x80) * 6 + 0x12C;
            Effect_SpawnFrom_8006974C(0xC8, &v, D_80144608_effectScripts, 0);
        }
    }
}

// ---- TV Tower -------------------------------------------------------------

void TVTower_TankReset_8014283C(void) {
    Vehicle *p = D_800B4E84_vehicle;

    p->posX = (p->roomObj->x = p->savedX);
    p->posY = (p->roomObj->y = p->savedY);
    p->posZ = (p->roomObj->z = p->savedZ);
    p->roomObj->flags &= 0x7FFF;
    p->dir = p->savedDir;
    p->yAxis.vy = 0x1000;
    p->yAxis.vx = 0;
    p->yAxis.vz = 0;
    p->hp = 6;
}

// Kind-1 vehicle (tank) ridden callback, room 0x42; same code as Specter's Factory's tank.
void TVTower_TankRidden_801428E4(void) {
    SVECTOR v;
    SVECTOR w;
    MATRIX m;
    SVECTOR r;
    SVECTOR d;
    s32 flag[2];
    Vehicle *tank;
    s32 ang;
    s32 t0, t1, t2;
    s32 pressed;

    tank = D_800B4E84_vehicle;
    D_800EC2A0_player.groundY = (s16)Ground_HeightAt_800433D0(D_800EC2A0_player.posX, D_800EC2A0_player.posY, D_800EC2A0_player.posZ, &D_800EC2A0_player.slopeX);
    D_800EC2A0_player.prevVelX = (D_800EC2A0_player.moveX << 12) + D_800EC2A0_player.accelX;
    D_800EC2A0_player.prevVelZ = (D_800EC2A0_player.moveZ << 12) + D_800EC2A0_player.accelZ;
    D_800EC2A0_player.prevArea = D_800EC2A0_player.area;
    D_800EC2A0_player.area = Room_AreaAt_80079858(D_800EC2A0_player.posX, D_800EC2A0_player.posY, D_800EC2A0_player.posZ);
    D_800EC2A0_player.velZ = 0;
    D_800EC2A0_player.velX = 0;
    D_800EC2A0_player.stateFlags = 2;
    D_800EC2A0_player.accelY += 0x7000;
    D_800EC2A0_player.velY = D_800EC2A0_player.prevVelY = (D_800EC2A0_player.moveY << 12) + D_800EC2A0_player.accelY;
    D_800EC2A0_player.accelZ = 0;
    D_800EC2A0_player.accelY = 0;
    D_800EC2A0_player.accelX = 0;

    if (D_800E6990_cameraCtl.slingshotAim != 1 && D_800EC2A0_player.groundY <= D_800EC2A0_player.posY) {
        ang = (-D_800E53E0_pad.stick.b[3] + D_800E53E0_pad.stick.b[1]) / 4;
        m.m[0][0] = rcos(ang);
        m.m[0][1] = 0;
        m.m[0][2] = -rsin(ang);
        m.m[1][0] = 0;
        m.m[1][1] = 0x1000;
        m.m[1][2] = 0;
        m.m[2][0] = rsin(ang);
        m.m[2][1] = 0;
        m.m[2][2] = rcos(ang);

        if (D_800EC410_game.inputLock != 0xB) {
            ApplyMatrixSV(&m, &D_800EC2A0_player.dir, &D_800EC2A0_player.dir);
        }

        Matrix_FromDirXZ_80014824(&D_800EC2A0_player.dir, (s32)&m);
        v.vy = 0;
        v.vx = 0;
        v.vz = -(D_800E53E0_pad.stick.b[3] + D_800E53E0_pad.stick.b[1]) / 2;
        ApplyMatrixSV(&m, &v, &v);

        if (D_800EC410_game.inputLock != 0xB) {
            D_800EC2A0_player.accelX += v.vx << 10;
            D_800EC2A0_player.accelZ += v.vz << 10;
        }
    }

    v.vy = 0x200;
    v.vx = -D_800EC2A0_player.slopeX;
    v.vz = -D_800EC2A0_player.slopeZ;
    VectorNormalSS(&v, &v);
    v.vx = Math_StepToward_800463C4(D_800EC2A0_player.yAxis.vx, v.vx, 0x40);
    v.vy = Math_StepToward_800463C4(D_800EC2A0_player.yAxis.vy, v.vy, 0x40);
    v.vz = Math_StepToward_800463C4(D_800EC2A0_player.yAxis.vz, v.vz, 0x40);
    D_800EC2A0_player.velX += D_800EC2A0_player.accelX;
    D_800EC2A0_player.velY += D_800EC2A0_player.accelY;
    D_800EC2A0_player.velZ += D_800EC2A0_player.accelZ;
    D_800EC2A0_player.moveX = D_800EC2A0_player.velX / 4096;
    D_800EC2A0_player.moveY = D_800EC2A0_player.velY / 4096;
    D_800EC2A0_player.moveZ = D_800EC2A0_player.velZ / 4096;
    D_800EC2A0_player.accelX = D_800EC2A0_player.velX - (D_800EC2A0_player.moveX << 12);
    D_800EC2A0_player.accelY = D_800EC2A0_player.velY - (D_800EC2A0_player.moveY << 12);
    D_800EC2A0_player.accelZ = D_800EC2A0_player.velZ - (D_800EC2A0_player.moveZ << 12);
    D_800EC2A0_player.prevVelX = D_800EC2A0_player.moveX;
    D_800EC2A0_player.prevVelZ = D_800EC2A0_player.moveZ;
    D_800EC2A0_player.prevVelY = D_800EC2A0_player.moveY;
    VectorNormalSS(&v, &D_800EC2A0_player.yAxis);

    if (D_800E6990_cameraCtl.slingshotAim != 1) {
        Matrix_FromDirYAxis_80014AA4(&D_800EC2A0_player.dir, &D_800EC2A0_player.yAxis, tank->boneMats, 0);
        tank->posX = D_800EC2A0_player.posX;
        tank->posY = D_800EC2A0_player.posY;
        tank->posZ = D_800EC2A0_player.posZ;
        D_800EC2A0_player.rootTrans[0] = tank->rootTrans[0] = D_800EC2A0_player.posX;
        D_800EC2A0_player.rootTrans[1] = tank->rootTrans[1] = D_800EC2A0_player.posY - 0x80;
        D_800EC2A0_player.rootTrans[2] = tank->rootTrans[2] = D_800EC2A0_player.posZ;
        D_800F4BF0_boneAngles[0].vx = 0;
        D_800F4BF0_boneAngles[0].vy = 0;
        D_800F4BF0_boneAngles[0].vz = 0;
        D_800F4BF0_boneAngles[1].vx = 0;
        D_800F4BF0_boneAngles[1].vy = 0;
        D_800F4BF0_boneAngles[1].vz = 0;
        Model_BuildBoneMats_80015524(tank, 3);
        Model_ProjectVerts_80016A80(tank);
        Model_Draw_80017CF4((u8 *)D_800EC410_game.ot + 0x80, ((MATRIX *)&D_800E7DC0_projVerts), tank);
        Matrix_Identity_8004639C(&m);
        m.t[2] = 0x20;
        m.t[1] = -0xC8;
        CompMatrix(&D_800E9D20_boneMats, &m, &m);
        Model_ProjectRigid_800161E0(tank->extra.subModel, &m, ((MATRIX *)&D_800E7DC0_projVerts));
        Model_Draw_80017CF4(D_800EC410_game.ot, ((MATRIX *)&D_800E7DC0_projVerts), tank->extra.subModel);
    }

    if (tank->hp < 5 && D_800E6990_cameraCtl.slingshotAim != 1) {
        r.vx = tank->rootTrans[0] + ((RAND() >> 8) + 0xFF80); r.vy = tank->rootTrans[1] - (RAND() >> 9); r.vz = tank->rootTrans[2] + ((RAND() >> 8) + 0xFF80);
        Effect_Spawn_80069918(7, (short *)&r);

        if (tank->hp < 3) {
            Effect_SpawnPuff_8006D5A8(&r);
        }
    }

    if (D_800EC410_game.inputLock != 0xB) {
        if (D_800E6990_cameraCtl.slingshotAim != 1) {
            if ((D_800E5538_padHeld & 0x400) && tank->unk8C >= 0x1F) {
                SetRotMatrix(&D_800F47F0_poseMats);
                SetTransMatrix(&D_800F47F0_poseMats);
                RotTransSV(D_80144610_shellMuzzle, &v, flag);
                ApplyMatrixSV(&D_800F47F0_poseMats, &D_80144620_shotDir, &w);
                PlayerShot_Fire_80085700(&v, &w, 5);
                tank->unk8C = 0;
            } else {
                tank->unk8C++;
            }

            if ((D_800E5538_padHeld & 0x200) && tank->unk8D >= 6) {
                SetRotMatrix(&D_800F47F0_poseMats);
                SetTransMatrix(&D_800F47F0_poseMats);
                RotTransSV(D_80144618_gunMuzzle, &v, flag);
                ApplyMatrixSV(&D_800F47F0_poseMats, &D_80144620_shotDir, &w);
                PlayerShot_Fire_80085700(&v, &w, 4);
                tank->unk8D = 0;
            } else {
                tank->unk8D++;
            }
        } else {
            d.vx = D_800EC410_game.cameraAt.vx - D_800EC410_game.cameraEye.vx;
            d.vy = D_800EC410_game.cameraAt.vy - D_800EC410_game.cameraEye.vy;
            d.vz = D_800EC410_game.cameraAt.vz - D_800EC410_game.cameraEye.vz;
            VectorNormalSS(&d, &d);

            if ((D_800E5538_padHeld & 0x400) && tank->unk8C >= 0x1F) {
                PlayerShot_Fire_80085700(&tank->rootTrans[0], &d, 5);
                tank->unk8C = 0;
            } else {
                tank->unk8C++;
            }

            if ((D_800E5538_padHeld & 0x200) && tank->unk8D >= 6) {
                PlayerShot_Fire_80085700(&tank->rootTrans[0], &d, 4);
                tank->unk8D = 0;
            } else {
                tank->unk8D++;
            }
        }
    }

    if (D_800EC2A0_player.posY >= D_800EC2A0_player.groundY) {
        u16 h = *(u16 *)0x1F8003F8; u16 k;
        k = h >> 1; h &= 1; k &= 7; if (h && k == 0) {
            tank->hp = 0;
        }
    }

    if ((D_800EC2A0_player.contact >> 28) == 0xB) {
        { s32 n = Collision_GetShape_800721D0(*(u16 *)&D_800EC2A0_player.contact & 0xFFF)->unk24 & 0xF; tank->hp -= n; }
        Sound_PlaySE_800878D0(0x78);
    }

    if (tank->hp <= 0) {
        Player_SetMode_8007B3D4(0);
    } else if (D_800E6990_cameraCtl.slingshotAim != 1 && D_800EC410_game.inputLock != 0xB) {
        pressed = D_800E53E0_pad.held & D_800E53E0_pad.changed;
        if (pressed & 0xA) {
            Player_SetMode_8007B3D4(0);
            Camera_ClearFollowTimers_8004B85C();
        } else if (pressed & 1) {
            Camera_StartSlingshotAim_8004B4D8();
            Camera_EndRadarView_80048768();
        }
    } else {
        if (D_800E53E0_pad.held & D_800E53E0_pad.changed & 1) {
            Camera_EndSlingshotAim_8004B530();
        }
    }
}

void TVTower_TankIdle_801431B0(s32 mode) {
    s16 pos[3];
    Vehicle *e;
    s32 tgt;
    s32 cur;
    u32 hw;
    u32 tmp;

    e = D_800B4E84_vehicle;

    if (mode == 1) {
        TVTower_TankReset_8014283C();
        return;
    }

    D_800EC410_game.floorIgnoreObj = e->roomObjIdx;
    tgt = ((s16 (*)(s32, s32, s32))Ground_GetHeight_80043420)(e->posX, e->posY, e->posZ);
    cur = e->posY;
    if (cur < tgt) {
        if ((tgt - cur) > 0x20) {
            e->posY = cur + 0x20;
        } else {
            e->posY = tgt;
        }

        e->roomObj->y = e->posY;
    } else {
        hw = *(u16 *)0x1F8003F8;
        tmp = hw >> 1;
        hw &= 1;
        if (hw != 0) {
            tmp &= 7;
            if (tmp == 0) {
                e->hp = 0;
            }
        }

        e->posY = tgt;
        e->roomObj->y = e->posY;
    }

    e->rootTrans[0] = e->posX;
    e->rootTrans[1] = e->posY - 0x80;
    e->rootTrans[2] = e->posZ;
    Matrix_FromDirYAxis_80014AA4(&e->dir, &e->yAxis, e->boneMats, 0);
    ((s16 *)&D_800F4BF0_boneAngles)[0] = 0;
    ((s16 *)&D_800F4BF0_boneAngles)[1] = 0;
    ((s16 *)&D_800F4BF0_boneAngles)[2] = 0;
    Model_BuildBoneMats_80015524(e, 1);
    Model_ProjectVerts_80016A80(e);
    Model_Draw_80017CF4(D_800EC418_gameOt, (MATRIX *)((u8 *)&D_800E7DC0_projVerts), (void *)e);

    if (e->hp <= 0) {
        Sound_PlaySE_800878D0(0x79);
        Effect_Explosion_8006B450(e->rootTrans[0], e->rootTrans[1], e->rootTrans[2]);
        TVTower_TankReset_8014283C();
        return;
    }

    if (e->hp < 5) {
        pos[0] = e->rootTrans[0] + (((u16)(D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1) >> 8) - 0x80);
        pos[1] = e->rootTrans[1] - ((u16)(D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1) >> 9);
        pos[2] = e->rootTrans[2] + (((u16)(D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1) >> 8) - 0x80);
        Effect_Spawn_80069918(7, pos);

        if (e->hp < 3) {
            Effect_SpawnPuff_8006D5A8((SVECTOR *)pos);
        }
    }
}

// Kind-2 vehicle (boat) ridden callback; same code as Icicle Cave's and Jungle River's boat.
void TVTower_BoatRidden_801433F0(void) {
    Vehicle *a;
    s32 v;
    s32 ang;
    s32 dx;
    s32 dz;
    s32 saved;
    MATRIX m;
    PadSampleBytes *pad;
    s32 t;

    a = D_800B4E84_vehicle;
    D_800EC2A0_player.groundY = (s16)Ground_HeightAt_800433D0(D_800EC2A0_player.posX, D_800EC2A0_player.posY, D_800EC2A0_player.posZ, &D_800EC2A0_player.slopeX);
    pad = &D_800E5480_padStick;
    a->extra.oar.sticks = *pad;
    D_800EC2A0_player.prevArea = D_800EC2A0_player.area;
    D_800EC2A0_player.area = Room_AreaAt_80079858(D_800EC2A0_player.posX, D_800EC2A0_player.posY, D_800EC2A0_player.posZ);
    D_800EC2A0_player.velZ = 0;
    D_800EC2A0_player.velX = 0;
    D_800EC2A0_player.stateFlags = 1;

    if ((D_800EC2A0_player.area >> 12) == 1) {
        D_800EC2A0_player.waterBoxY = ((HwBlk *)0x1F8003D4)->y;
        D_800EC2A0_player.waterY = ((HwBlk *)0x1F8003D4)->y - ((HwBlk *)0x1F8003D4)->sizeY;
        if (D_800EC2A0_player.posY - D_800EC2A0_player.waterY > 0x20) {
            D_800EC2A0_player.accelY -= 0x3000;
        } else if (D_800EC2A0_player.moveY < 0) {
            D_800EC2A0_player.moveY = 0;
            D_800EC2A0_player.accelY = 0;
        }

        a->savedX = D_800EC2A0_player.posX;
        a->savedY = D_800EC2A0_player.posY;
        a->savedZ = D_800EC2A0_player.posZ;
    } else {
        if (D_800EC2A0_player.groundY <= D_800EC2A0_player.posY) {
            D_800EC2A0_player.posX = a->savedX;
            D_800EC2A0_player.posY = a->savedY;
            D_800EC2A0_player.posZ = a->savedZ;
            D_800EC2A0_player.moveX = -D_800EC2A0_player.prevVelX;
            D_800EC2A0_player.moveZ = -D_800EC2A0_player.prevVelZ;
            D_800EC2A0_player.moveY = 0;
        }

        D_800EC2A0_player.accelY += D_800EC0D4_gravt << 7;
    }

    D_800EC2A0_player.moveX = CLAMP(D_800EC2A0_player.moveX, -0x20, 0x20);
    D_800EC2A0_player.moveZ = CLAMP(D_800EC2A0_player.moveZ, -0x20, 0x20);
    D_800EC2A0_player.prevVelX = (D_800EC2A0_player.moveX << 12) + D_800EC2A0_player.accelX;
    D_800EC2A0_player.prevVelZ = (D_800EC2A0_player.moveZ << 12) + D_800EC2A0_player.accelZ;
    D_800EC2A0_player.velY = D_800EC2A0_player.prevVelY = (D_800EC2A0_player.moveY << 12) + D_800EC2A0_player.accelY;
    D_800EC2A0_player.accelZ = 0;
    D_800EC2A0_player.accelY = 0;
    D_800EC2A0_player.accelX = 0;
    D_800EC2A0_player.velY = CLAMP(D_800EC2A0_player.velY, -0x1E000, 0x1E000);

    dx = 0;

    if (D_800E69C2_camLookMode != 1) {
        dz = 0;

        if (pad->rightY > 100) {
            a->extra.oar.rightHold++;
        } else if (pad->rightY < -100) {
            a->extra.oar.rightHold--;
        } else {
            a->extra.oar.rightHold = 0;
            a->extra.oar.rightAngle = 0;
        }

        if (pad->leftY > 100) {
            a->extra.oar.leftHold++;
        } else if (pad->leftY < -100) {
            a->extra.oar.leftHold--;
        } else {
            a->extra.oar.leftHold = 0;
        }

        if ((a->extra.oar.rightHold >= 0x10 && a->extra.oar.leftHold >= 0x10) || (a->extra.oar.rightHold < -0xF && a->extra.oar.leftHold < -0xF)) {
            a->extra.oar.leftAngle = a->extra.oar.rightAngle;
        }

        if (a->extra.oar.rightHold >= 0xF) {
            a->extra.oar.rightHold = 0xF;
            ang = a->extra.oar.rightAngle + 0x100;
            v = -rsin(ang) >> 5;
            t = CLAMP(v, -0x7F, 0x7F);
            a->extra.oar.sticks.rightY = t;
            v = rcos(ang) >> 5;
            t = CLAMP(v, -0x7F, 0x7F);
            a->extra.oar.sticks.rightX = t;
            a->extra.oar.rightAngle = ang & 0xFFF;
        } else if (a->extra.oar.rightHold < -0xE) {
            a->extra.oar.rightHold = -0xF;
            ang = a->extra.oar.rightAngle + 0xF00;
            v = -rsin(ang) >> 5;
            t = CLAMP(v, -0x7F, 0x7F);
            a->extra.oar.sticks.rightY = t;
            v = rcos(ang) >> 5;
            t = CLAMP(v, -0x7F, 0x7F);
            a->extra.oar.sticks.rightX = t;
            a->extra.oar.rightAngle = ang & 0xFFF;
        }

        if (a->extra.oar.sticks.rightX > 0x50) {
            if (a->extra.oar.rightHold >= 0xF) {
                dx -= 0x20;
                dz += 0x100;
            } else if (a->extra.oar.rightHold < -0xE) {
                dx += 0x20;
                dz -= 0x100;
            } else {
                dx -= D_800E5584_padRightTurn >> 6;
                dz += D_800E5584_padRightTurn >> 4;
            }

            if (!(a->unk8C & 1)) {
                a->unk8C = 0x11;
                Sound_PlaySE_800878D0(0xB0);
            } else {
                a->unk8C = 1;
            }
        } else {
            if (a->unk8C & 1) {
                a->unk8C = 0x10;
            } else {
                a->unk8C = 0;
            }
        }

        if (a->extra.oar.leftHold >= 0xF) {
            a->extra.oar.leftHold = 0xF;
            ang = a->extra.oar.leftAngle + 0x100;
            v = -rsin(ang) >> 5;
            t = CLAMP(v, -0x7F, 0x7F);
            a->extra.oar.sticks.leftY = t;
            v = -rcos(ang) >> 5;
            t = CLAMP(v, -0x7F, 0x7F);
            a->extra.oar.sticks.leftX = t;
            a->extra.oar.leftAngle = ang & 0xFFF;
        } else if (a->extra.oar.leftHold < -0xE) {
            a->extra.oar.leftHold = -0xF;
            ang = a->extra.oar.leftAngle + 0xF00;
            v = -rsin(ang) >> 5;
            t = CLAMP(v, -0x7F, 0x7F);
            a->extra.oar.sticks.leftY = t;
            v = -rcos(ang) >> 5;
            t = CLAMP(v, -0x7F, 0x7F);
            a->extra.oar.sticks.leftX = t;
            a->extra.oar.leftAngle = ang & 0xFFF;
        }

        if (a->extra.oar.sticks.leftX < -0x50) {
            if (a->extra.oar.leftHold >= 0xF) {
                dx += 0x20;
                dz += 0x100;
            } else if (a->extra.oar.leftHold < -0xE) {
                dx -= 0x20;
                dz -= 0x100;
            } else {
                dx -= D_800E5588_padLeftTurn >> 6;
                dz -= D_800E5588_padLeftTurn >> 4;
            }

            if (!(a->unk8D & 1)) {
                a->unk8D = 0x11;
                Sound_PlaySE_800878D0(0xB0);
            } else {
                a->unk8D = 1;
            }
        } else {
            if (a->unk8D & 1) {
                a->unk8D = 0x10;
            } else {
                a->unk8D = 0;
            }
        }

        Matrix_Identity_8004639C(&m);
        RotMatrixY(dx, &m);
        ApplyMatrixSV(&m, &D_800EC2A0_player.dir, &D_800EC2A0_player.dir);
        D_800EC2A0_player.accelX += (D_800EC2A0_player.dir.vx * dz) >> 2;
        D_800EC2A0_player.accelZ += (D_800EC2A0_player.dir.vz * dz) >> 2;
    }

    D_800EC2A0_player.velX += D_800EC2A0_player.accelX;
    D_800EC2A0_player.velY += D_800EC2A0_player.accelY;
    D_800EC2A0_player.velZ += D_800EC2A0_player.accelZ;
    D_800EC2A0_player.velX = CLAMP(D_800EC2A0_player.velX, -0x14000, 0x14000);
    D_800EC2A0_player.velZ = CLAMP(D_800EC2A0_player.velZ, -0x14000, 0x14000);
    Player_LimitVelChangeXZ_800669FC(dz == 0 ? 0x2AA : 0x3000);
    D_800EC2A0_player.moveX = D_800EC2A0_player.velX / 4096;
    D_800EC2A0_player.moveY = D_800EC2A0_player.velY / 4096;
    D_800EC2A0_player.moveZ = D_800EC2A0_player.velZ / 4096;
    D_800EC2A0_player.accelX = D_800EC2A0_player.velX - (D_800EC2A0_player.moveX << 12);
    D_800EC2A0_player.accelY = D_800EC2A0_player.velY - (D_800EC2A0_player.moveY << 12);
    D_800EC2A0_player.accelZ = D_800EC2A0_player.velZ - (D_800EC2A0_player.moveZ << 12);
    D_800EC2A0_player.prevVelX = D_800EC2A0_player.moveX;
    D_800EC2A0_player.prevVelZ = D_800EC2A0_player.moveZ;
    D_800EC2A0_player.prevVelY = D_800EC2A0_player.moveY;
    Matrix_FromDirXZ_80014824(&D_800EC2A0_player.dir, a->boneMats);
    a->posX = D_800EC2A0_player.posX;
    a->posY = D_800EC2A0_player.posY + (rsin(D_800EC410_game.frame << 6) >> 9);
    a->posZ = D_800EC2A0_player.posZ;
    D_800F4BF0_boneAngles[0].vx = 0;
    D_800F4BF0_boneAngles[0].vy = 0x800;
    D_800F4BF0_boneAngles[0].vz = 0;
    D_800F4BF0_boneAngles[1].vx = 0x400 - (a->extra.oar.sticks.leftY << 2);
    D_800F4BF0_boneAngles[1].vy = 0;
    D_800F4BF0_boneAngles[1].vz = (a->extra.oar.sticks.leftX << 2) - 0x480;
    D_800F4BF0_boneAngles[2].vx = (a->extra.oar.sticks.rightY << 2) + 0x400;
    D_800F4BF0_boneAngles[2].vy = 0;
    D_800F4BF0_boneAngles[2].vz = (a->extra.oar.sticks.rightX << 2) - 0x380;
    Model_BuildBoneMats_80015524((Vehicle *)a, 3);
    Model_ProjectVerts_80016A80((Vehicle *)a);
    Model_Draw_80017CF4(D_800EC410_game.db[D_800EC410_game.bufIdx].ot, (MATRIX *)&D_800E7DC0_projVerts, a);

    if (++D_800EC2A0_player.animFrame >= 0x1E) {
        D_800EC2A0_player.animFrame = 0;
    }

    Matrix_FromDirXZ_80014824(&D_800EC2A0_player.dir, D_800EC2A0_player.boneMats);
    RotMatrixY(0x800, (MATRIX *)D_800EC2A0_player.boneMats);
    saved = D_800EC2A0_player.animData;
    D_800EC2A0_player.animData = a->animData;
    Anim_DecodeFrame_80014D90(&D_800EC2A0_player);
    D_800EC2A0_player.animData = saved;
    D_800F4BF0_boneAngles[4].vz -= a->extra.oar.sticks.leftX << 2;
    D_800F4BF0_boneAngles[5].vz += a->extra.oar.sticks.rightX << 2;
    D_800F4BF0_boneAngles[8].vz -= a->extra.oar.sticks.leftX << 1;
    D_800F4BF0_boneAngles[9].vz += a->extra.oar.sticks.rightX << 1;
    D_800F4BF0_boneAngles[8].vy += a->extra.oar.sticks.leftY << 2;
    D_800F4BF0_boneAngles[9].vy -= a->extra.oar.sticks.rightY << 2;
    Model_BuildBoneMats_80015524((Vehicle *)&D_800EC2A0_player, 1);
    Model_ProjectVerts_80016A80((Vehicle *)&D_800EC2A0_player);
    Model_Draw_80017CF4(D_800EC410_game.db[D_800EC410_game.bufIdx].ot, (MATRIX *)&D_800E7DC0_projVerts, &D_800EC2A0_player);

    if (D_800E53E0_pad.held & D_800E53E0_pad.changed & 0xA) {
        Player_SetMode_8007B3D4(0);
        Camera_ClearFollowTimers_8004B85C();
    }

    Boat_UpdateSplashes_8006C018();
}

void TVTower_BoatIdle_80143F38(void) {
    Vehicle *actor;
    s32 ground;
    s32 base;
    s32 newY;
    s32 savedY;
    HwStruct *hw;

    actor = D_800B4E84_vehicle;
    ground = (s16) ((s32 (*)(s32, s32, s32))Ground_GetHeight_80043420)(actor->posX, actor->posY, actor->posZ);

    if (((Room_AreaAt_80079858(actor->posX, actor->posY, actor->posZ) & 0xFFFF) >> 12) == 1) {
        hw = (HwStruct *) 0x1F8003D4;
        base = (s16) hw->y - hw->sizeY;
        if ((actor->posY - base) < 0x21) {
            newY = base + 0x20;
        } else {
            newY = actor->posY - 0xC;
        }

        actor->posY = newY;
        actor->savedX = actor->posX;
        actor->savedY = actor->posY;
        actor->savedZ = actor->posZ;
    } else if (actor->posY >= ground) {
        actor->posX = actor->savedX;
        actor->posY = actor->savedY;
        actor->posZ = actor->savedZ;
    }

    Matrix_FromDirXZ_80014824(&actor->dir, actor->boneMats);
    savedY = actor->posY;
    actor->posY += rsin(D_800EC410_game.frame << 6) >> 9;
    D_800F4BF0_boneAngles[0].vx = 0;
    D_800F4BF0_boneAngles[0].vy = 0x800;
    D_800F4BF0_boneAngles[0].vz = 0;
    D_800F4BF0_boneAngles[1].vx = 0x400;
    D_800F4BF0_boneAngles[1].vy = 0;
    D_800F4BF0_boneAngles[1].vz = -0x480;
    D_800F4BF0_boneAngles[2].vx = 0x400;
    D_800F4BF0_boneAngles[2].vy = 0;
    D_800F4BF0_boneAngles[2].vz = -0x380;
    Model_BuildBoneMats_80015524(actor, 1);
    Model_ProjectVerts_80016A80(actor);
    Model_Draw_80017CF4((void *)((s32)D_800EC410_game.ot), (MATRIX *)&D_800E7DC0_projVerts, (void *)actor);
    actor->posY = savedY;
}
