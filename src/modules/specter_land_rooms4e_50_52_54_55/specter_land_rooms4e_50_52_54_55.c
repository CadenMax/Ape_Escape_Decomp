// specter_land_rooms4e_50_52_54_55.c: Specter Land rooms 0x4E-0x50, 0x52, 0x54, 0x55: their enemies and mechanisms,
// 0x8013D000-0x80143FF4, Mechanism_DebrisInit_8013D000 .. Mechanism_TriggerLiftUpdate_80143E54 in address order
// (107 functions). One of the developers' original files, recovered from the link layout: it opens the module, at
// its load address; it runs to the end of the module's code, where the data begins (build/tu-map/bns.tsv). Every
// object starts 16-aligned here, so only 28 of its function starts could begin an object unseen (16-aligned, no
// padding before them); none of them shows anything either way, so it is one file as far as the layout shows. The
// file name is ours: no string in the module names a source file. It builds in 2 parts (docs/build.md), because no
// single setting of this build reproduces the whole file: most of it with GCC 2.8.1 -O2 -G0 -mhard-float and gas;
// ZakoAI_Type6B_SetAnim_8013F1F4: GCC 2.8.1 -O2 -G0 with maspsx.
#include "ctx.h"
#include "inline_n.h"
#include "game.h"
#include "zako.h"
#include "player.h"
#include "zakoshots.h"
#include "roomobj.h"
#include "roommodel.h"
#include "rccar.h"

#define RAND0() (t = D_800AE9D0_rand1 * 5 + 1, D_800AE9D0_rand1 = t, t >> 8)

#define RAND1() (t = D_800AE9D2_rand2 * 5 + 1, D_800AE9D2_rand2 = t, t >> 8)

#define ABS(x) ((x) >= 0 ? (x) : -(x))

typedef struct Unk80144590 {
    u8 pad0[0xB];
    u8 life;                            // frames left, 0 = free slot
} Unk80144590;

typedef struct {
    s16 x;                              // debris position
    s16 y;                              // debris position y
    s16 z;                              // debris position z
    s16 floor;                          // ground height the piece bounces on
    s8 vx;                              // x velocity (s8)
    s8 vy;                              // y velocity (s8)
    s8 vz;                              // z velocity (s8)
    u8 life;                            // frames left, 0 = free slot
} Debris;

typedef struct {
    s16 x;                              // spawn position x; burst position x
    s16 y;                              // spawn position y; burst position y
    s16 z;                              // spawn position z; burst position z
    s16 unk6;
} Struct8013D6B8;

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

typedef struct Entry88 {
    u16 start;                          // first frame of the animation
    u16 unk2;
} Entry88;

typedef struct {
    u16 start;                          // first frame of the animation
    u16 end;                            // last frame of the animation
} Type10UpdateEntry;

typedef struct {
    s16 vx, vy, vz, pad;
} Type19StartColumnEffectVec3s;

typedef struct AnimEntry {
    u16 start;                          // first frame of the animation
    u16 end;                            // last frame of the animation
} AnimEntry;

typedef struct Vec3s {
    s16 x;
    s16 y;
    s16 z;
} Vec3s;

typedef struct {
    u8 pad0[0x14];                      // 0x00
    s32 boneMats;                       // 0x14 object header boneMats; passed with &rx to RotMatrixYXZ before Model_PoseBones_800157A0
    u8 pad18[0xC];                      // 0x18
    s32 x;                              // 0x24
    s32 y;                              // 0x28
    s32 z;                              // 0x2C
    u8 pad30[0x2C];                     // 0x30
    s16 animFrame;                      // 0x5C object header animFrame
    u8 pad5E[0x2];
    s16 unk60;
    s16 unk62;
    s16 unk64;
    s16 unk66;
    u8 pad68[0x8];
    s16 vx;                             // 0x70; x velocity
    s16 vy;                             // 0x72; y velocity
    s16 vz;                             // 0x74; z velocity
    s16 spinX;                          // added to rx each frame (mod 4096)
    s16 spinY;                          // added to ry each frame
    s16 spinZ;                          // added to rz each frame
    s16 rx;                             // 0x7C; rotation x
    s16 ry;                             // 0x7E; rotation y
    s16 rz;                             // 0x80; rotation z
    s16 flag;                           // 0x82; 1 = live part, 0 = done
} Deb;

typedef struct Type6BScatterPartsObj {
    u8 pad0[0x24];
    s32 x;
    s32 y;
    s32 z;
} Type6BScatterPartsObj;

typedef struct {
    u8 pad[8];
    s16 mode, id;
} Type6BSetAnimEntry;

typedef struct {
    u16 a, b;
} Key;

typedef struct {
    u16 x;                              // 0x00 CollisionShape.x (low half)
    u16 unk2;
    u16 y;                              // 0x04 CollisionShape.y (low half)
    u16 unk6;
    u16 z;                              // 0x08 CollisionShape.z (low half)
    u8 padA[0x1A];
    s16 unk24;
} Ent80140730;

typedef struct Part {
    char pad0[8];
    s16 bone;                           // attach point bone
    s16 vertex;                         // attach point vertex
} Part;

typedef struct SubThing {
    u8 pad0[8];
    s16 bone;                           // attach point bone
    s16 vertex;                         // attach point vertex
} SubThing;

typedef struct Type6BInitThing {
    SubThing attach0;                   // record the zako's attach0 points at
    SubThing attach1;                   // record the zako's attach1 points at
} Type6BInitThing;

typedef struct {
    s32 unk00;
    s32 unk04;
    s32 unk08;
    s32 unk0C;
    s32 timer;                          // frames left to draw, 0 = free slot
} Type08FindFreeBoltEntry;

typedef struct Blk8 {
    u8 unk0[8];
} Blk8;

typedef struct Ent {
    Blk8 start;                         // bolt start point
    Blk8 end;                           // bolt end point
    s32 timer;                          // frames left to draw
} Ent;

typedef struct {
    SVECTOR start;
    SVECTOR end;
    s32 timer;
} Type08DrawBoltsEntry;

typedef struct Unk80140380 {
    s32 unk00;
    s32 unk04;
} Unk80140380;

typedef struct {
    s16 unk0;
    s16 state;                          // 0x02 Mechanism.state
    s16 unk4;
    s16 unk6;
    s16 unk8;
    s16 unkA;                           // nonzero starts in state 1 with the target triggered (that it holds a saved state is unverified)
    s16 target;                         // spawn entry triggered; spawn entry triggered on each change
} Unk80140AA0;

typedef struct AllListedOnEntry {
    s16 unk0;
    s16 state;                          // 0x02 Mechanism.state
    s8 pad[0x14];
} AllListedOnEntry;

typedef struct AllListedOnObj {
    s8 pad0[0xE];
    s16 count;
    s16 ids[1];
} AllListedOnObj;

typedef struct {
    short field0;
    short state;
    short index;
    short counter;
    short entry;
    short other;
    short value;
    unsigned char padE[4];
    short field12;
    short field14;
    short field16;
} Task;

typedef struct Arg0 {
    s16 unk0;
    s16 unk2;
    s16 roomObj;                        // 0x04 Mechanism.roomObj
    s16 unk6;
    s16 plusEntry;                      // spawn entry whose count pushes the object toward -z (-1 = none)
    s16 minusEntry;                     // spawn entry whose count is subtracted (-1 = none)
    s16 limit;                          // largest offset either way
    s16 unkE;
    s16 unk10;
    s16 unk12;
    s16 unk14;
    s16 loopSE;                         // handle of loop SE 0x7F while moved, -1 = none (the Mechanism.unk16 slot)
} Arg0;

typedef struct WorkArg {
    s16 unk0;
    s16 state;                          // 0x02 Mechanism.state
    s16 roomObj;                        // 0x04 Mechanism.roomObj
    s16 unk6;
    s16 bounceEntry;                    // spawn entry whose room object ends the drift: on overlap SE 0xB6 and the platform goes back (-1 = none)
    s16 unkA;
    s16 unkC;
    s16 unkE;
    s16 endX;                           // x at which the drift restarts: the bounce object's baseX
    s16 unk12;
    u16 moveZ;                          // state 0: z = baseZ - moveZ by the time x reaches endX (random each drift); after a hit: z step per frame (state 2 z += moveZ)
} WorkArg;

typedef struct {
    s16 unk0;
    s16 state;                          // 0x02 Mechanism.state
    s16 roomObj;                        // 0x04 Mechanism.roomObj
    s16 unk6;
    s16 bounceEntry;                    // spawn entry whose room object ends the drift: on overlap SE 0xB6 and the platform goes back (-1 = none)
    s16 padA;
    s16 speed;                          // x distance per frame while drifting, also the return speed after an off-centre hit
    s16 speedCentre;                    // return x speed after a centre hit
    s16 endX;                           // x at which the drift restarts (the bounce object's baseX, Init)
    s16 pad12;
    s16 moveZ;                          // state 0: z = baseZ - moveZ by the time x reaches endX (random each drift); after a hit: z step per frame (state 2 z += moveZ)
    s16 moveX;                          // x step per frame in state 2 (the Mechanism.unk16 slot)
} Ctrl;

typedef struct CountStretchInitArg0 {
    s16 unk0; // 0x00
    s16 state;                          // 0x02 Mechanism.state
    s16 roomObj;                        // 0x04 Mechanism.roomObj
    s16 unk6; // 0x06
    s16 countEntry;                     // spawn entry whose count drives the z scale (-1 = none)
    s16 scaleMax;                       // largest z scale; reaching it starts the hold
    s16 scaleMin;                       // smallest (rest) z scale
    s16 unkE; // 0x0E
    s16 unk10; // 0x10
    s16 scaleZ;                         // current z scale (0x1000 = 1)
    s16 baseSizeZ;                      // the object's sizeZ at scale 1
    s16 loopSE;                         // handle of loop SE 0x7F, -1 = none (the Mechanism.unk16 slot)
} CountStretchInitArg0;

typedef struct SndA {
    s16 unk0[5];
    s16 sizeZ;                          // 0x0A RoomObj.sizeZ
    s16 unkC;
    s16 model;                          // 0x0E RoomObj.model
    s16 unk10[20];
} SndA;

typedef struct SndB {
    s16 unk0[11];
    s16 count;                          // 0x16 Mechanism.unk16
} SndB;

typedef struct Ctl {
    s16 unk0;
    s16 state;                          // 0x02 Mechanism.state
    s16 roomObj;                        // 0x04 Mechanism.roomObj
    s16 timer;                          // hold countdown in state 1
    s16 countEntry;                     // spawn entry whose count drives the z scale (-1 = none)
    s16 scaleMax;                       // largest z scale; reaching it starts the hold
    s16 scaleMin;                       // smallest (rest) z scale
    s16 shrinkStep;                     // subtracted from the scale per frame in state 2
    s16 holdFrames;                     // loaded into timer on reaching scaleMax from state 0; the hold (state 1) lasts holdFrames + 1 frames
    s16 scaleZ;                         // current z scale
    s16 baseSizeZ;                      // the object's sizeZ at scale 1
    s16 loopSE;                         // handle of loop SE 0x7F, -1 = none
} Ctl;

typedef struct SVec3 {
    s16 x;
    s16 y;
    s16 z;
} SVec3;

struct Glob {
    u8 pad0[0x8214];
    SndA *roomObjs;                     // Game.roomObjs (0x8214)
    u8 pad1[0x10];
    SndB *mechanisms;                 // Game.mechanisms (0x8228)
};

typedef struct Entry38 {
    char pad0[0xE];
    s16 model;                          // 0x0E RoomObj.model
    char pad10[8];
    u16 flags;                          // 0x18 RoomObj.flags
    char pad1A[0x1E];
} Entry38;

typedef struct S800F4410 {
    char pad0[0x214];
    Entry38 *roomObjs;                  // Game.roomObjs
} S800F4410;

typedef struct Struct8014 {
    s16 unk0;
    s16 state;                          // 0x02 Mechanism.state
    s16 unk4;
    s16 timer;                          // frame counter of the sequence
    s16 unk8;
    s16 duration;                       // length of the sequence in 2-frame units
    u16 objIds01;                       // room objects 0 (high byte) and 1 (low byte) to reveal, 0xFF = none
    u16 objIds23;                       // room objects 2 and 3 to reveal (high / low byte)
    u16 objIds45;                       // room objects 4 and 5 to reveal (high / low byte)
    u16 objIds67;                       // room objects 6 and 7 to reveal (high / low byte)
    s16 interval;                       // frames between reveals / 2: duration / object count
} Struct8014;

typedef struct Anim801418DC {
    u8 pad0[0x06]; // 0x00
    s16 timer;                          // frame counter of the sequence
    s16 unk8; // 0x08
    s16 duration;                       // length of the sequence in 2-frame units
    u16 objIds01;                       // room objects 0 (high byte) and 1 (low byte) to reveal, 0xFF = none
    u16 objIds23;                       // room objects 2 and 3 to reveal (high / low byte)
    u16 objIds45;                       // room objects 4 and 5 to reveal (high / low byte)
    u16 objIds67;                       // room objects 6 and 7 to reveal (high / low byte)
    s16 interval;                       // frames between reveals / 2: duration / object count
} Anim801418DC;

typedef struct AppearOnTriggerInitCtrl {
    s16 unk0;
    s16 state;                          // 0x02 Mechanism.state
    s16 roomObj;                        // 0x04 Mechanism.roomObj
    s16 unk6;
    s16 unk8;
    s16 watchEntry;                     // spawn entry whose state 1 makes the object appear (-1 = none)
    s16 unkC;
    s16 unkE;
    s16 unk10;
    s16 unk12;
    s16 unk14;
    s16 count;                          // 0x16 Mechanism.unk16; set -1 here when the watched entry is not on, not read by this mechanism
} AppearOnTriggerInitCtrl;

typedef struct Msg {
    s16 unk0; // 0x00
    s16 state;                          // 0x02 Mechanism.state
    s16 roomObj;                        // 0x04 Mechanism.roomObj
    s16 unk6; // 0x06
    s16 unk8; // 0x08
    s16 watchEntry;                     // spawn entry whose state 1 makes the object appear
    s16 unkC; // 0x0C
    s16 seStep;                         // value of the room object's unk32 (path step counter on path kinds) at which SE 0x9B plays in state 1
} Msg;

typedef struct Anim {
    s16 unk0;
    s16 state;
    s16 id;
    s16 blocked;                        // set when the shrink ends with Spike still on the object; stepping on starts no growth while set; cleared when Spike stands on no room object
    s16 growFrames;                     // frames to full height
    s16 growHeight;                     // height added at full growth
    s16 holdFrames;                     // state 2 (held at full height) ends once holdTimer passes it: holdFrames + 1 frames
    s16 loopSE;                         // handle of loop SE 0xB1
    s16 unk10;
    s16 growFrame;                      // growth frame: up in state 1, down in state 3
    s16 prevSizeY;                      // last frame's sizeY; the difference moves Spike and the camera
    s16 holdTimer;                      // frames held at full height (state 2)
} Anim;

typedef struct Scale {
    s16 x;
    s16 y;
    s16 z;
} Scale;

typedef struct {
    s16 unk0;
    s16 state;                          // 0x02 Mechanism.state
    s16 roomObj;                        // 0x04 Mechanism.roomObj, -1 = use the passed object; 0x04 Mechanism.roomObj
    s16 unk6;
    s16 watchEntry;                     // spawn entry whose state 1 (or D_800AFB04_poweredRideFlag) applies the change; spawn entry whose state 1 sets D_800AFB02_barrierFlag; spawn entry whose state 1 starts the object running (flags mode 2)
    s16 mode;                           // 0 hide the model (and the object), 1 hidden until triggered then shown, 2 rebind the model from the table
    s16 model;                          // index into D_800B4E24_roomModels
    s16 mesh;                           // mesh bound to the model (RoomModel_BindFromTable_80015CE8 second argument, an index into Game.modelTable)
} BarrierFlagUpdateArg0;

typedef struct Arg8014205C {
    s16 unk0;
    s16 state;                          // 0x02 Mechanism.state
    s16 roomObj;                        // 0x04 Mechanism.roomObj
    s16 unk6;
    s16 watchEntry;                     // spawn entry whose state 1 starts the object (event camera, freezeFlags 7)
    s16 unkA;
    s16 stopStep;                       // half the room object's unk32 (path step counter on path kinds) at which it stops: flags mode 1, state 2
} Arg8014205C;

typedef struct ShrinkAwayUpdateCtl {
    s16 unk0;
    s16 state;                          // 0x02 Mechanism.state
    s16 roomObj;                        // 0x04 Mechanism.roomObj
    s16 timer;                          // shrink frame counter
    s16 watchEntry;                     // spawn entry whose state 1 starts the shrink (-1 = none)
    s16 unkA;
    s16 shrinkFrames;                   // frames to shrink to nothing
} ShrinkAwayUpdateCtl;

typedef struct Obj {
    s16 unk0;
    s16 state;                          // 0x02 Mechanism.state
    s16 unk4;
    s16 unk6;
    s16 watchEntry;                     // spawn entry whose state 1 sets D_800AFB02_barrierFlag; spawn entry whose state 1 starts the event camera
} Obj;

typedef struct Eff {
    VECTOR pos;
    u8 pad10[8];
    SVECTOR rot;
    s16 radius;                         // 0x20 CollisionShape.radius
    u8 pad22[2];
    s16 unk24;
    s16 flags;                          // 0x26 CollisionShape.flags
} Eff;

typedef struct {
    s16 unk0;
    s16 state;                          // 0x02 Mechanism.state; 3 when the watched entry is already 1, else 0
    s16 roomObj;                        // 0x04 Mechanism.roomObj
    s16 unk6;
    s16 watchEntry;                     // spawn entry whose state 1 powers the ride and sets D_800AFB04_poweredRideFlag
    s16 unkA;
    s16 unkC;
    s16 unkE;
    s16 hideEntry;                      // spawn entry whose room object is hidden (flag 0x8000, model areaMask 0) at init when already powered
} Arg;

typedef struct PoweredRideUpdateAnim {
    s16 unk0;
    s16 state;                          // 0x02 Mechanism.state
    s16 roomObj;                        // 0x04 Mechanism.roomObj
    s16 timer;                          // frame counter in states 1, 2 and 4
    s16 watchEntry;                     // spawn entry whose state 1 starts state 1 (event camera 0, target triggered, loop SE 0xC0)
    s16 powerFrames;                    // state 1 (loop SE 0xC0) ends, to state 3, once timer passes it: powerFrames + 1 frames
    s16 target;                         // spawn entry triggered when powered
    s16 runFrames;                      // frames the object runs (flags mode 2) after Spike steps on, then back to mode 1
    s16 unk10;
    s16 unk12;
    s16 unk14;
    s16 loopSE;                         // handle of loop SE 0xC0 (the Mechanism.unk16 slot)
} PoweredRideUpdateAnim;

typedef struct Unk38 {
    u16 x;                              // 0x00 RoomObj.x
    u8 pad2[0xC];
    s16 model;                          // 0x0E RoomObj.model
    u8 pad10[8];
    u16 flags;                          // 0x18 RoomObj.flags
    u8 pad1A[0x1E];
} Unk38;

typedef struct ShowByFlagInitArg0 {
    u8 pad0[4];
    s16 roomObj;                        // 0x04 Mechanism.roomObj
    u8 pad6[2];
    s16 mode;                           // 0 hidden unless the flag is 1, 1 hidden when the flag is set, else moved by shiftX when the flag is 1
    s16 shiftX;                         // x offset added to the object and its model when the flag is 1 (mode 2+)
} ShowByFlagInitArg0;

struct UnkBig {
    u8 pad0[0x812E];
    u16 room;                           // Game.room (0x812E)
    u8 pad8130[0xE4];
    Unk38 *roomObjs;                    // Game.roomObjs (0x8214)
};

typedef struct {
    s16 unk0;
    s16 state;                          // 0x02 Mechanism.state: 0 waiting for count > threshold with playerMode 8, 1 waiting for playerMode 0, 2 done
    s16 unk4;
    s16 unk6;
    s16 countEntry;                     // spawn entry whose count is tested
    s16 threshold;                      // count that must be exceeded
    s16 eventCam;                       // event camera number + 1, 0 = none
    s16 target;                         // first spawn entry triggered
    s16 target2;                        // second spawn entry triggered
} Actor;

typedef struct EnableOnCrossXInitActor {
    s16 unk0;
    s16 state;                          // 0x02 Mechanism.state
    s16 unk4;
    s16 unk6;
    s16 watchEntry;                     // spawn entry whose state 1 (or story byte 13 = 5) starts the mechanism finished
    s16 unkA;
    s16 enableEntry;                    // spawn entry held in state 3 until Spike passes x 0, then set to state 0; its room object gets flag 0x8000 at init
    s16 unkE;
} EnableOnCrossXInitActor;

typedef struct EnableOnCrossXUpdateArg {
    s16 unk0;
    s16 state;                          // 0x02 Mechanism.state
    s16 unk4;
    s16 unk6;
    s16 unk8;
    s16 eventCam;                       // event camera number + 1, 0 = none
    s16 enableEntry;                    // spawn entry set to state 0 when Spike passes x 0
} EnableOnCrossXUpdateArg;

typedef struct StepRideUpdateActor {
    s16 unk0;
    s16 state;                          // 0x02 Mechanism.state
    s16 roomObj;                        // 0x04 Mechanism.roomObj
    s16 timer;                          // frames since Spike stepped on
    s16 runFrames;                      // frames the object runs (flags mode 2), then back to mode 1
} StepRideUpdateActor;

typedef struct Entity801430B0 {
    s16 unk0;
    s16 state;                          // 0x02 Mechanism.state; 2 when the watched entry is already 1, else 0
    s16 roomObj;                        // 0x04 Mechanism.roomObj
    s16 unk6;
    s16 watchEntry;                     // spawn entry whose state 1 turns the barrier off (state 2 at init, fade in Update)
    s16 unkA;
    s16 unkC;
    s16 unkE;
    s16 unk10;
    s16 unk12;
    s16 unk14;
    s16 loopSE;                         // handle of loop SE 0x66 (the Mechanism.unk16 slot)
} Entity801430B0;

typedef struct {
    s16 unk0;
    s16 state;                          // 0x02 Mechanism.state
    s16 roomObj;                        // 0x04 Mechanism.roomObj
    s16 timer;                          // fade frame counter in state 1
    s16 watchEntry;                     // spawn entry whose state 1 starts the fade (event camera 0, loop SE 0x66 stopped)
    u8 padA[0xC];
    s16 loopSE;                         // handle of loop SE 0x66
} ZapBarrierUpdateCtrl;

typedef struct {
    SVECTOR rot;
    s32 x, y, z;
} Spawn;

typedef struct {
    s32 x, y, z;
    u8 padC[0xC];
    SVECTOR rot;
    s16 radius;                         // 0x20 CollisionShape.radius
    u8 pad22[2];
    s16 unk24;
    s16 flags;                          // 0x26 CollisionShape.flags
} ZapBarrierUpdateEff;

typedef struct SwapModelInitActor {
    s16 unk0;
    s16 state;                          // 0x02 Mechanism.state
    s16 unk4;
    s16 unk6;
    s16 watchEntry;                     // spawn entry whose state 1 swaps the model
    s16 unkA;
    s16 model;                          // index into D_800B4E24_roomModels
    s16 mesh;                           // mesh bound to the model (RoomModel_BindFromTable_80015CE8 second argument, an index into Game.modelTable)
} SwapModelInitActor;

typedef struct Entity {
    s16 unk0;
    s16 state;                          // 0x02 Mechanism.state
    s16 unk4;
    s16 timer;                          // countdown from 300 after the swap: the BGM starts at 90 and SE 0xB9 fades below it
    s16 watchEntry;                     // spawn entry whose state 1 swaps the model
    s16 unkA;
    s16 model;                          // index into D_800B4E24_roomModels
    s16 mesh;                           // mesh bound to the model (RoomModel_BindFromTable_80015CE8 second argument, an index into Game.modelTable)
    s16 unk10;
    s16 unk12;
    s16 loopSE;                         // handle of loop SE 0xB9
} Entity;

typedef struct Cmd {
    s16 unk0;
    s16 state;                          // 0x02 Mechanism.state
    s16 roomObj;                        // 0x04 Mechanism.roomObj, -1 = use the passed object
    s16 unk6;
    s16 watchEntry;                     // spawn entry whose state 1 (or D_800AFB04_poweredRideFlag) applies the change
    s16 mode;                           // 0 hide the model (and the object), 1 hidden until triggered then shown, 2 rebind the model from the table
    s16 model;                          // index into D_800B4E24_roomModels
    s16 mesh;                           // mesh bound to the model (RoomModel_BindFromTable_80015CE8 second argument, an index into Game.modelTable)
} Cmd;

typedef struct AmbientSEInitActor {
    u8 unk00[8]; // 0x00
    s16 loopSE91;                       // handle of loop SE 0x91, -1 = none
    s16 loopSEB7;                       // handle of loop SE 0xB7
    s16 loopSEB8;                       // handle of loop SE 0xB8
    s16 watchEntry;                     // spawn entry whose state gates SE 0x91 in room 0x4E
} AmbientSEInitActor;

typedef struct AmbientSEUpdateObj {
    s32 unk0;
    s32 unk4;
    s16 loopSE91;                       // handle of loop SE 0x91, <0 = none
    s16 loopSEB7;                       // handle of loop SE 0xB7
    s16 loopSEB8;                       // handle of loop SE 0xB8
    s16 watchEntry;                     // spawn entry whose state gates SE 0x91 in room 0x4E
} AmbientSEUpdateObj;

typedef struct EventCamOnTriggerUpdateActor {
    s16 unk0;
    s16 state;                          // 0x02 Mechanism.state
    s16 unk4;
    s16 unk6;
    s16 watchEntry;                     // spawn entry whose state 1 starts event camera 0
} EventCamOnTriggerUpdateActor;

typedef struct Unk80143D80 {
    s16 unk0; // 0x00
    s16 state;                          // 0x02 Mechanism.state
    s16 unk4; // 0x04
    s16 unk6; // 0x06
    u16 startState;                     // the state the entry starts in
} Unk80143D80;

typedef struct FinishOnTriggerUpdateActor {
    s16 unk0;
    s16 state;                          // 0x02 Mechanism.state
    s8  unk4[8];
    s16 watchEntry;                     // spawn entry whose state 1 moves this one to state 5
} FinishOnTriggerUpdateActor;

extern Debris D_80144590_debris[];
extern u16 D_800AE9D0_rand1;
extern Game D_800EC410_game;
extern u8 *D_800EC414_gamePrim;
extern MATRIX D_800E7980_viewMatrix;
extern unsigned short D_800AE9D2_rand2;
extern void *D_801440C4_chargeStartRing;
extern s32 D_80144070_chargeTrailRing;
extern Player D_800EC2A0_player;
extern u8 D_80144118_landingRing[];
extern Deb D_80144688_type6BParts[7];
extern s32 D_800E7DC0_projVerts;
extern ZakoType6BPuff D_80144A28_type6BPuffs[];
extern Zako D_800E6A20_zako[];
extern s32 D_800EC2C8_playerPosY;
extern s32 D_80144650_type6BDropCount;
extern ZakoGen D_800E7860_zakoGen;
extern Type6BInitThing D_80144658_type6BLauncherPorts[];
extern u8 D_800E7861_zakoGenLive;
extern Type08FindFreeBoltEntry D_80144AD0_type08Bolts[];
extern u8 D_8014416C_fireRing[];
extern u8 *D_800F4638_mechanisms;
extern RoomModel *D_800B4E24_roomModels;
extern RCCar D_800F5AE0_rcCar;
extern S800F4410 D_800F4410_gameHi;
extern s16 D_800EC2F8_playerFloorObj;
extern s16 D_800AFB02_barrierFlag;
extern s32 D_800EC2C4_playerPosX;
extern s32 D_800EC2CC_playerPosZ;
extern s16 D_800AFB04_poweredRideFlag;

extern s16 Ground_GetHeight_80043420(s16, s16, s16);
extern void RotMatrixZYX(SVECTOR *, MATRIX *);
extern void CompMatrix(MATRIX *, MATRIX *, MATRIX *);
extern void SetRotMatrix(MATRIX *);
extern void SetTransMatrix(MATRIX *);
extern void Effect_Spawn_80069918(int, SVECTOR *);
extern void Sound_PlaySE_800878D0(s32);
extern void *memset(void *dst, s32 c, s32 n);
extern void Effect_SpawnGlow_8006EDD8(Struct8013D6B8 *, s32, s32, s32);
extern int rcos(int);
extern int rsin(int);
extern void Effect_SpawnZigzag_80070BD0(void *, int, int, int);
extern void Obj_PlaySE_80055424(Zako *arg0, s32 arg1);
extern void Effect_SpawnPuff_8006D5A8(SVECTOR *);
extern void Effect_SpawnRings_800702E4(s32 arg0, s32 *arg1, s32 arg2, s32 arg3, SVECTOR *arg4);
extern void Effect_DrawGlow_8006AC50(SVECTOR *, int, int);
extern s32 Math_AngleXZ_80046360(s32 x, s32 y);
extern s32 Obj_Countdown_800558AC(Zako *, s32);
extern void Zako_MoveAboveGround_80056400(int a, int b);
extern s32 Zako_MoveToPoint_80055738(Zako *, s16, s16, s16, s32);
extern void Zako_ReturnToHomeY_80055BBC(Zako *, s32);
extern s32 Zako_PopHitResult_8005830C(Zako *, s32);
extern void Zako_StepSpeedRamp_80056DE4(Zako *, s32, s32, s32);
extern void VectorNormalSS(SVECTOR *a, SVECTOR *b);
extern void Obj_ApplyVelocity_80055510(Zako *);
extern s32 Zako_AddHitSphereNear_80058240(Zako *, s32, s32, s32, s32, s32, s32);
extern s16 Zako_GetGroundY_80056C78(Zako *, s32, s32, s32);
extern void Zako_TakeHit_80052600(Zako *);
extern void Zako_PlayHitEffect_80052884(Zako *);
extern void Zako_InitOrbit_80055F3C(Zako *, s32);
extern void Zako_EmptyStub_80058154(Zako *, s32);
extern s32 Zako_AllocAttachPoint_80057160(Zako *, s32, s32);
extern void Zako_OrbitHome_80055E8C(Zako *, s32);
extern s32 Zako_SeesPlayer_800567D8(Zako *, s32, s32, s32);
extern void Zako_ClampAnimFrame_800570F4(Zako *, s32);
extern void Obj_TurnToward_8005687C(Zako *, s16, s16, s32, s32);
extern s32 Player_WithinXZ_80057114(s32, s32, s32);
extern void Shadow_Draw_8001F624(VECTOR *, s32, s32, s32);
extern s32 Sound_AddLoopEntry_8008850C(s32 arg0, s32 arg1, void *arg2);
extern void Sound_FreeLoopSlot_800881F8(s32 arg0);
extern void Effect_StartLightColumn_8006B37C(Type19StartColumnEffectVec3s *v);
extern void Zako_DisableCollision_80051E54(Zako *);
extern void Zako_EnableCollision_80051DEC(Zako *);
extern void Zako_SetTypeModel_80052058(Zako *, s32);
extern void Zako_GetAnimTable_800520C8(Deb *, s32);
extern s32 Obj_IsOffscreen_80051430(s32 *, s32, s32);
extern void RotMatrixYXZ(s16 *, s32);
extern void Model_PoseBones_800157A0(Deb *, s32);
extern void Model_ProjectVerts_80016A80(Deb *);
extern void Model_DrawEnvOrLit_80016EDC(void *, void *, Deb *);
extern void Zako_AddFrameHook_800575A8(void (*arg0)(void));
extern void Zako_AddHitSphere_8005815C(Zako *, s32, s32, s32, s32, s32, s32);
extern void Effect_SpawnPuffStill_8006D5C8(ZakoType6BPuff *);
extern s32 Zako_IsPlayerOutOfRangeY_8005650C(Zako *, s32);
extern s32 Vec_Length_80046638(s32, s32, s32);
extern void EnemyShot_Spawn_80059324(void *a, Zako *b, int c, SVECTOR *d);
extern void Mechanism_Signal_8005B8A0(s32, s32, s32);
extern void Zako_Kill_80051EB8(s32, s32);
extern void Zako_DropItems_8005218C(Zako *);
extern void Effect_Explosion_8006B450(s32, s32, s32);
extern Ent80140730 *Collision_GetShape_800721D0(s32);
extern s32 Collision_GetType_80072214(s32);
extern void Zako_TurnToPlayer_8005698C(Zako *);
extern s32 Zako_FallToGround_800564AC(Zako *);
extern void Effect_DrawBolt_8006F2D4(SVECTOR *, SVECTOR *, s32);
extern void Effect_DrawTexturedSphere_8006E614(void *, s32, s32, s32);
extern s32 Zako_IsPlayerOutOfRange_8005656C(Zako *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4);
extern void Zako_SpawnDeflectSparks_8005746C(Zako *, s16, s16, s16);
extern void Mechanism_Trigger_8008FD10(s32, Actor *);
extern s16 Sound_PlayLooped_800879B8(s32 arg0, s32 arg1);
extern void Sound_SetSEPosVolume_80087C0C(s32, s32, s32, s16 *);
extern void Sound_StopSE_80088144(s32, s32);
extern void Sound_PlaySEAt_80087AF8(s32, void *);
extern void Matrix_FromScale_800147F0(SVECTOR *, void *);
extern void Camera_MoveCurrent_800476B0(s32, s32, s32);
extern void EventCam_Start_8004D3BC(s32);
extern ZapBarrierUpdateEff *Collision_AllocShape_80072280(void);
extern void Collision_Set_80071EA4(s32, ZapBarrierUpdateEff *, s32);
extern void Player_SetMode_8007B3D4(s32);
extern s32 Save_ProgressByte_8009648C(s32);
extern void RoomModel_BindFromTable_80015CE8(RoomModel *, s16, RoomObj *);
extern void Sound_StartBGM_80087534(void);
extern void Sound_ScaleSEVolume_80087C7C(s32, s32, s32, s32);
extern s32 Sound_GetStartedBGMSeq_800864F0(void);
extern void Snd_SetSEVolScale_800A3650(s32, s32, s32);
extern void Mechanism_CarryLinked_80094C4C(s32, RoomObj *, s16 *);

void ZakoAI_Type6B_UpdatePuffs_8013F0CC(void);
void ZakoAI_Type08_DrawBolts_80140310(void);
s32 Mechanism_AllListedOn_80140B7C(AllListedOnObj *self);

// ---- Mechanisms -----------------------------------------------------------

s32 Mechanism_DebrisInit_8013D000(void) {
    s32 i;

    for (i = 15; i >= 0; i--) {
        D_80144590_debris[i].life = 0;
    }

    return 0;
}

// ---- Specter Land ---------------------------------------------------------

void SpecterLand_AddDebris_8013D028(Struct8013D6B8 *pos, s32 n) {
    s32 i;
    s32 count;
    u16 x;
    u16 y;
    u16 z;
    s16 groundY;

    count = n;
    x = pos->x;
    y = pos->y;
    z = pos->z;
    groundY = Ground_GetHeight_80043420(pos->x, pos->y, pos->z);

    for (i = 15; i >= 0; i--) {
        if (D_80144590_debris[i].life == 0) {
            D_80144590_debris[i].life = (((D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1) >> 8) & 0x1F) + 0x28;
            D_80144590_debris[i].floor = groundY;
            D_80144590_debris[i].x = x + ((s32) (((D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1) >> 8) - 0x80) / 4);
            D_80144590_debris[i].y = y - ((s32) (((D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1) >> 8) - 0x80) / 4);
            D_80144590_debris[i].z = z + ((s32) (((D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1) >> 8) - 0x80) / 4);
            D_80144590_debris[i].vx = (s32) (((D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1) >> 8) - 0x80) / 8;
            D_80144590_debris[i].vy = -((s32) (((D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1) >> 8) & 0x1F)) - 0x18;
            D_80144590_debris[i].vz = (s32) (((D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1) >> 8) - 0x80) / 8;
            count--;
            if (count == 0) {
                break;
            }
        }
    }
}

// ---- Mechanisms -----------------------------------------------------------

s32 Mechanism_DebrisUpdate_8013D218(void) {
    Scratch *sp = (Scratch *)0x1F800000;
    Debris *p;
    PolyG3 *prim;
    Tag *ot;
    s32 i;
    s32 v;

    sp->base = D_800E7980_viewMatrix;
    v = 0x1C;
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

    for (i = 15; i >= 0; i--) {
        p = &D_80144590_debris[i];
        if (p->life != 0) {
            p->life--;
            p->x += p->vx;
            p->y += p->vy;
            p->z += p->vz;
            p->vy += 4;

            if (p->y > p->floor) {
                p->y = p->floor;
                p->vy = -p->vy / 3;
                Effect_Spawn_80069918(4, (SVECTOR *)p);

                if ((((D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1) >> 8) & 3) == 0) {
                    Sound_PlaySE_800878D0(0x67);
                }

                if (p->vy >= -0xB) {
                    p->life = 0;
                    continue;
                }
            }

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
                prim->c0 = 0x323C8028;
                prim->c1 = 0x1E4014;
                prim->c2 = 0xA1C00;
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

// ---- Zako type 0x3A -------------------------------------------------------

// Main's handler for types 0x3A and 0x43 (ZakoAI_Type3A_43) calls 0x8013D6B8 in rooms 0x51 and 0x52 and 0x80141418 in other rooms; this module's copy runs in room 0x52. bns.0B9000 (room 0x51) has the same function at the same address, and bns.0AB000 has it at 0x80141418.
void ZakoAI_Type3A_DefeatBurst_8013D6B8(s16 x, s32 y, s16 z) {
    Struct8013D6B8 pos;

    memset(&pos, 0, 8);
    pos.x = x;
    pos.y = y - 0x60;
    pos.z = z;
    SpecterLand_AddDebris_8013D028(&pos, 0x10);
    Effect_Spawn_80069918(0x112, (SVECTOR *)&pos);
    Effect_SpawnGlow_8006EDD8(&pos, 5, 0x80, 0);
}

// ---- Zako type 0x6B -------------------------------------------------------

void ZakoAI_Type6B_DamageSmoke_8013D73C(Zako *actor)
{
    int angle;
    SVECTOR position;
    angle = (actor->heading + (((D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1) >> 8) * 4096) / 510 + 3072) % 4096;
    position.vx = actor->posX + ((rcos(angle) * 256) >> 12);
    position.vy = actor->posY - ((D_800AE9D2_rand2 = D_800AE9D2_rand2 * 5 + 1) >> 8) - 300;
    position.vz = actor->posZ + ((rsin(angle) * 256) >> 12);
    Effect_Spawn_80069918(7, &position);
}

void ZakoAI_Type6B_DamageZigzag_8013D840(u8 *z) {
    u16 r;

    Effect_SpawnZigzag_80070BD0(z + 0x24, 1, 0, 0x12C);
    r = (D_800AE9D0_rand1 * 5) + 1;
    D_800AE9D0_rand1 = r;

    if (((r >> 8) & 0xF) == 0) {
        Obj_PlaySE_80055424((Zako *)z, 0x5B);
    }
}

// One puff per call (DamageEffects calls it once or twice).
void ZakoAI_Type6B_DamagePuffs_8013D8A8(Zako *actor)
{
    int angle;
    SVECTOR position;
    angle = (actor->heading + (((D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1) >> 8) * 4096) / 510 + 3072) % 4096;
    position.vx = actor->posX + ((rcos(angle) * 256) >> 12);
    position.vy = actor->posY - ((D_800AE9D2_rand2 = D_800AE9D2_rand2 * 5 + 1) >> 9) - 200;
    position.vz = actor->posZ + ((rsin(angle) * 256) >> 12);
    Effect_SpawnPuff_8006D5A8(&position);
}

void ZakoAI_Type6B_DyingBlast_8013D9A8(Zako *z) {
    s16 pos[3];
    s32 angle;

    D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1;
    angle = (z->heading + (s32) (((D_800AE9D0_rand1 & 0xFFFF) >> 8) << 12) / 510 + 0xC00) % 0x1000;
    pos[0] = z->posX + ((rcos(angle) << 8) >> 12);
    D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1;
    pos[1] = z->posY - (((D_800AE9D0_rand1 & 0xFFFF) >> 9) + 0xFA);
    pos[2] = z->posZ + ((rsin(angle) << 8) >> 12);
    Effect_Spawn_80069918(0x102, (SVECTOR *)pos);
    Obj_PlaySE_80055424(z, 0x6C);
    Obj_PlaySE_80055424(z, 0x4D);
}

void ZakoAI_Type6B_DyingBlasts_8013DAC8(Zako *z, u8 unused1, void *unused2) {
    if (((D_800EC410_game.frame % 5) == 0) || ((D_800EC410_game.frame % 17) == 0)) {
        ZakoAI_Type6B_DyingBlast_8013D9A8(z);
    }
}

// ---- Zako type 0x10 -------------------------------------------------------

void ZakoAI_Type10_ChargeStartEffect_8013DB34(Zako *z) {
    void *attach = (void *)z->attach1;
    Effect_SpawnRings_800702E4((s32)attach, (s32 *)&D_801440C4_chargeStartRing, 1, 0, &z->dir);
}

void ZakoAI_Type10_ChargeTrailEffect_8013DB70(Zako *self) {
    Zako *z = self;
    s32 attach = z->attach1;

    if (D_800EC410_game.frame & 1) {
        Effect_SpawnRings_800702E4(attach, &D_80144070_chargeTrailRing, 1, 0, &z->dir);
    }
}

void ZakoAI_Type10_Sparks_8013DBBC(Zako *z) {
    u32 r;

    if (((z->flags.w >> 2) & 1) == 0) {
        Effect_SpawnZigzag_80070BD0(&z->posX, 1, 0, 0x64);
    }

    r = D_800AE9D0_rand1 * 5 + 1;
    D_800AE9D0_rand1 = r;

    if (((r >> 8) & 0xF) == 0) {
        Obj_PlaySE_80055424(z, 0x5B);
    }
}

void ZakoAI_Type10_DrawGlow_8013DC3C(Zako *z) {
    SVECTOR pos;
    SVECTOR *src;

    src = (SVECTOR *)z->attach0;
    pos.vx = src->vx;
    pos.vy = src->vy + 0xDC;
    pos.vz = src->vz;
    Effect_DrawGlow_8006AC50(&pos, 2, 1);
}

void ZakoAI_Type10_StartReturn_8013DC88(Zako *z) {
    s32 angle;

    z->state = 4;
    z->anim = 0;
    z->animFrame = *z->animTable;
    z->flags.w = z->flags.w & 0xFF3FFFFF;
    angle = Math_AngleXZ_80046360(z->homeX - z->posX, z->homeZ - z->posZ) + 0x1000;
    z->orbitAngle = angle % 0x1000;
}

void ZakoAI_Type10_StartWindup_8013DD14(Zako *z) {
    z->state = 2;
    Obj_PlaySE_80055424(z, 0x6F);
    z->flags.w &= ~1;
    Obj_Countdown_800558AC(z, 0xA);
}

// The local is never set: the zako passes through in a0 from the caller.
void ZakoAI_Type10_KeepAboveGround_8013DD60(void) {
    int a;
    Zako_MoveAboveGround_80056400(a, 0x14);
}

void ZakoAI_Type10_Return_8013DD80(Zako *z) {
    s16 tx;
    s16 tz;

    tx = z->homeX + ((rcos(z->orbitAngle) * z->areaRadius) >> 12);
    tz = z->homeZ + ((rsin(z->orbitAngle) * z->areaRadius) >> 12);
    if (Zako_MoveToPoint_80055738(z, tx, z->posY, tz, 0x14) != 0) {
        z->state = 1;
        Obj_Countdown_800558AC(z, 0x1E);
    }

    Zako_ReturnToHomeY_80055BBC(z, 8);
    ((void (*)(Zako *))ZakoAI_Type10_KeepAboveGround_8013DD60)(z);
}

void ZakoAI_Type10_Charge_8013DE44(Zako *z) {
    SVECTOR *dir;

    if (Zako_PopHitResult_8005830C(z, 0) == 6) {
        Obj_PlaySE_80055424(z, 0x5F);
        ZakoAI_Type10_StartReturn_8013DC88(z);
        return;
    }

    if (z->flags.h[1] & 1) {
        Zako_StepSpeedRamp_80056DE4(z, 0x53, 0x37, 0);
    }

    if (Zako_MoveToPoint_80055738(z, z->unkBC, z->unkBE, z->unkC0, (s32) ((u16) z->unkA8 << 0x10) >> 0x13) != 0) {
        ZakoAI_Type10_StartReturn_8013DC88(z);
    } else {
        z->dir.vx = z->velX;
        dir = &z->dir;
        dir->vy = z->velY;
        dir->vz = z->velZ;
        z->flags.w = (z->flags.w & 0xFF3FFFFF) | 0x800000;
        VectorNormalSS(dir, dir);
        Obj_ApplyVelocity_80055510(z);
        z->hit[0] = Zako_AddHitSphereNear_80058240(z, (s16) (z->radius + 0x32), (s16) z->posX, (s16) (z->posY - 0x1E), (s16) z->posZ, 0x401, 0x103);
    }

    if (Zako_GetGroundY_80056C78(z, 0, 0, 0) < z->posY) {
        ZakoAI_Type10_StartReturn_8013DC88(z);
    }
}

s32 ZakoAI_Type10_CheckHit_8013DFA8(Zako *z) {
    if ((z->contact >> 0x1C) == 0xB) {
        z->flags.w &= 0xFF3FFFFF;
        z->prevAnim = z->anim;
        z->anim = z->hitAnim;
        z->animFrame = ((Entry88 *)z->animTable)[z->anim].start;
        Zako_TakeHit_80052600(z);
        Zako_PlayHitEffect_80052884(z);
        return 1;
    }

    return 0;
}

// Main's ZakoAI_Type10_4B runs this for types 0x10 and 0x4B at level 29.
void ZakoAI_Type10_Update_8013E02C(Zako *z) {
    s16 y;

    if (z->flags.bits.init == 0) {
        z->turnSpeed = 0x5B;
        y = z->homeY - 0xC8;
        z->homeY = y;
        z->posY = y;
        z->shadowSize = 0x64;
        z->flags.bits.hittable = 0;
        z->flags.bits.b24 = 2;
        z->radius = 0x3C;
        z->attack = 0x201;
        z->collFlags = -0x7EFD;
        z->height = 0x64;
        z->anim = 0;
        z->hitAnim = 1;
        z->drops = 1;
        z->animFrame = z->animTable[0];
        z->flags.bits.hasAttach = 1;
        z->attach0 = Zako_AllocAttachPoint_80057160(z, 0xA, 0x9C);
        z->attach1 = Zako_AllocAttachPoint_80057160(z, 6, 0x70);
        Zako_InitOrbit_80055F3C(z, 8);
        z->flags.bits.init = 1;
    }

    Zako_EmptyStub_80058154(z, z->radius);

    if (ZakoAI_Type10_CheckHit_8013DFA8(z) != 0) {
        return;
    }

    switch (z->state) {
    case 1:
        Zako_OrbitHome_80055E8C(z, 8);
        Zako_ReturnToHomeY_80055BBC(z, 8);
        ((void (*)(Zako *))ZakoAI_Type10_KeepAboveGround_8013DD60)(z);

        if (Obj_Countdown_800558AC(z, -1) == 0) {
            if (Zako_SeesPlayer_800567D8(z, 0x168, -0x1000, 0x400) != 0) {
                ZakoAI_Type10_StartWindup_8013DD14(z);
            }
        }
        break;
    case 2:
        Zako_ClampAnimFrame_800570F4(z, ((Type10UpdateEntry *)z->animTable)[z->anim].end);
        Obj_TurnToward_8005687C(z, D_800EC2A0_player.posX - z->posX, D_800EC2A0_player.posZ - z->posZ, 0, 0x1000);
        ZakoAI_Type10_DrawGlow_8013DC3C(z);
        ZakoAI_Type10_Sparks_8013DBBC(z);

        if (Obj_Countdown_800558AC(z, -1) == 0) {
            z->state = 3;
            z->unkA8 = 0;
            z->flags.bits.b16 = 1;
            z->unkBC = D_800EC2A0_player.posX;
            z->unkC0 = D_800EC2A0_player.posZ;
            z->unkBE = D_800EC2A0_player.posY - 0xC8;
            z->unk8F = 0;
            ZakoAI_Type10_ChargeStartEffect_8013DB34(z);
        }
        break;
    case 3:
        Zako_ClampAnimFrame_800570F4(z, ((Type10UpdateEntry *)z->animTable)[z->anim].end);

        if (z->unk8F < 3) {
            z->unk8F++;
            if (z->unk8F == 3) {
                Obj_PlaySE_80055424(z, 0xA6);
            }
        }

        ZakoAI_Type10_Charge_8013DE44(z);
        ZakoAI_Type10_DrawGlow_8013DC3C(z);
        ZakoAI_Type10_Sparks_8013DBBC(z);
        ZakoAI_Type10_ChargeTrailEffect_8013DB70(z);
        break;
    case 4:
        ZakoAI_Type10_Return_8013DD80(z);
        break;
    }
}

// ---- Zako type 0x59 -------------------------------------------------------

// The zako model itself is not drawn here: only a hit sphere and a shadow that circle it, 797 units out, in step with its animation.
// Main's ZakoAI_Type59to5E runs this for types 0x59-0x5E at level 29; types 0x59-0x5B take the branch below.
void ZakoAI_Type59_Update_8013E340(Zako *obj) {
    VECTOR v;
    Type10UpdateEntry *e;
    s32 a;
    s32 s;
    s32 c;
    s32 t;

    if (!((obj->flags.w >> 3) & 1)) {
        obj->shadowSize = 0x3C;
        obj->turnSpeed = 0x5B;
        obj->radius = 100;
        obj->collFlags = -0x3EFF;
        obj->attack = 0;
        obj->posY = obj->homeY - 0xD7;
        obj->flags.w |= 0x200;
        obj->anim = 0;
        obj->flags.w &= ~0x1000;
        obj->animFrame = ((Type10UpdateEntry *)obj->animTable)[0].start;

        if ((u8)(obj->type - 0x59) < 3) {
            obj->flags.w |= 0x80000;
            obj->animFrame = (((Type10UpdateEntry *)obj->animTable)[obj->anim].start + ((Type10UpdateEntry *)obj->animTable)[obj->anim].end) >> 1;
        } else {
            obj->flags.w &= ~0x80000;
        }

        Obj_Countdown_800558AC(obj, 0);
        obj->flags.w |= 8;
    }

    Zako_EmptyStub_80058154(obj, obj->radius);

    if (obj->countdown != 0) {
        obj->countdown--;
    } else {
        Obj_Countdown_800558AC(obj, 0x16);

        if (Player_WithinXZ_80057114(obj->homeX, obj->homeZ, 0x800) != 0) {
            Obj_PlaySE_80055424(obj, 0x81);
        }
    }

    if ((obj->flags.w >> 19) & 1) {
        t = obj->animFrame - 2;
        if (t < obj->animTable[obj->anim * 2]) {
            s32 d = obj->animTable[obj->anim * 2] - t;
            s32 n = obj->animTable[obj->anim * 2 + 1] + 1;
            t = n - d;
        }

        obj->animFrame = t;
    }

    if (!((obj->flags.w >> 2) & 1)) {
        a = ((obj->animFrame - obj->animTable[obj->anim * 2]) << 12) / (obj->animTable[obj->anim * 2 + 1] - obj->animTable[obj->anim * 2] + 1);
        a = (a + 0x5FA) % 4096;
        s = (rcos(a) * 797) >> 12;
        c = (rsin(a) * 797) >> 12;
        ((s32 (*)(Zako *, s32, s16, s16, s16, s32, s32))Zako_AddHitSphereNear_80058240)(obj, 0x78, obj->posX + s, obj->posY, obj->posZ + c, 1, 0x203);
        v.vx = obj->posX + s;
        v.vy = obj->posY;
        v.vz = obj->posZ + c;
        Shadow_Draw_8001F624(&v, ((s16 (*)(s32, s32, s32))Ground_GetHeight_80043420)(v.vx, v.vy, v.vz), 100, *(s32 *)0x1F8003FC);
    }
}

// ---- Zako type 0x19 -------------------------------------------------------

void ZakoAI_Type19_StartLoopSE_8013E674(Zako *obj) {
    if (obj->loopSE == -1) {
        obj->loopSE = Sound_AddLoopEntry_8008850C(0x705D, 0x1000, &obj->posX);
    }
}

void ZakoAI_Type19_StopLoopSE_8013E6B4(Zako *z) {
    s8 slot;

    slot = z->loopSE;
    if (slot != -1) {
        Sound_FreeLoopSlot_800881F8(slot);
    }

    z->loopSE = -1;
}

void ZakoAI_Type19_StartColumnEffect_8013E6F8(Zako *z) {
    Type19StartColumnEffectVec3s pos;
    Type19StartColumnEffectVec3s base;

    memset(&base, 0, 8);
    base.vx = z->posX;
    base.vy = z->posY;
    base.vz = z->posZ;
    pos = base;
    Effect_StartLightColumn_8006B37C(&pos);
}

void ZakoAI_Type19_Update_8013E774(Zako *z) {
    s32 state;

    if (!((z->flags.w >> 3) & 1)) {
        z->radius = 0xFA;
        z->height = 0x200;
        z->loopSE = -1;
        z->state = 1;
        z->shadowSize = 0;
        z->anim = 0;
        z->flags.w &= ~0x1000;
        z->animFrame = ((AnimEntry *)z->animTable)[0].start;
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
        if ((u16) z->animFrame >= ((AnimEntry *)z->animTable)[z->anim].end) {
            z->state = 3;
            z->anim = state;
            z->animFrame = ((AnimEntry *)z->animTable)[2].start;
            z->scaleX = 0x12C;
            ZakoAI_Type19_StartLoopSE_8013E674(z);
            ZakoAI_Type19_StartColumnEffect_8013E6F8(z);
        }
        break;
    case 3:
        if (z->scaleX != 0) {
            z->scaleX--;
        } else {
            z->state = 4;
            z->anim = state;
            z->animFrame = ((AnimEntry *)z->animTable)[3].start;
            ZakoAI_Type19_StopLoopSE_8013E6B4(z);
            Obj_PlaySE_80055424(z, 0x5E);
        }
        break;
    case 4:
        if ((u16) z->animFrame >= ((AnimEntry *)z->animTable)[z->anim].end) {
            z->state = 1;
            z->anim = 0;
            z->animFrame = ((AnimEntry *)z->animTable)[0].start;
            Zako_SetTypeModel_80052058(z, 0x19);
            Zako_DisableCollision_80051E54(z);
        }
        break;
    }
}

// ---- Zako type 0x6B -------------------------------------------------------

void ZakoAI_Type6B_LandingRing_8013E990(Zako *z) {
    Vec3s pos;

    pos.x = z->posX;
    pos.y = z->posY - 0x1E;
    pos.z = z->posZ;
    Effect_SpawnRings_800702E4((s32)&pos, (s32 *)D_80144118_landingRing, 1, 0, (SVECTOR *)0);
}

void ZakoAI_Type6B_ScatterParts_8013E9E0(Type6BScatterPartsObj *obj) {
    Deb *p;
    s32 a;
    s32 i;
    u16 t;

    for (i = 0; i < 7; i++) {
        p = &D_80144688_type6BParts[i];
        ((s32 (*)(Deb *, s32))Zako_SetTypeModel_80052058)(p, i + 0x96);
        Zako_GetAnimTable_800520C8(p, i + 0x96);
        p->unk64 = 0x1000;
        p->animFrame = 0;
        p->unk62 = 0;
        p->unk60 = 0;
        p->unk66 = 3;
        p->x = obj->x + RAND1() - 0x80;
        p->y = obj->y - RAND1();
        p->z = obj->z + RAND1() - 0x80;
        a = RAND0() - 0x80;
        p->vx = a / 4;
        p->vz = (RAND0() - 0x80) / 4;
        p->vy = -RAND0() / 4 - 0x40;
        p->spinX = ((u16)(RAND0() % 6U) << 12) / 360;
        p->spinY = ((u16)(RAND0() % 6U) << 12) / 360;
        p->spinZ = ((u16)(RAND0() % 6U) << 12) / 360;
        p->rz = 0;
        p->ry = 0;
        p->rx = 0;
        p->flag = 1;
    }
}

void ZakoAI_Type6B_UpdateParts_8013ECCC(Zako *z) {
    SVECTOR pos;
    Deb *base;
    s32 i;

    base = D_80144688_type6BParts;

    for (i = 0; i < 7; i++) {
        Deb *p = &base[i];

        if (p->flag == 0) {
            continue;
        }

        p->x += p->vx;
        p->y += p->vy;
        p->z += p->vz;
        p->vy += 7;
        pos.vx = p->x;
        pos.vy = p->y;
        pos.vz = p->z;

        if (z->homeY < p->y) {
            p->flag = 0;
            pos.vy = z->homeY - 0x32;
            Effect_Spawn_80069918(0x102, &pos);
            Obj_PlaySE_80055424(z, 0x6E);
            continue;
        }

        p->rx = (p->rx + p->spinX) % 4096;
        p->ry = (p->ry + p->spinY) % 4096;
        p->rz = (p->rz + p->spinZ) % 4096;

        if (Obj_IsOffscreen_80051430(&p->x, 0, 0) == 0) {
            RotMatrixYXZ(&p->rx, p->boneMats);
            Model_PoseBones_800157A0(p, 3);
            Model_ProjectVerts_80016A80(p);
            Model_DrawEnvOrLit_80016EDC(D_800EC410_game.db[D_800EC410_game.bufIdx].ot, &D_800E7DC0_projVerts, p);
            Effect_Spawn_80069918(7, &pos);
            Effect_SpawnPuff_8006D5A8(&pos);
        }
    }
}

void ZakoAI_Type6B_ClearPuffs_8013EEDC(void) {
    s32 i;

    for (i = 7; i >= 0; i--) {
        D_80144A28_type6BPuffs[i].life = 0;
    }

    Zako_AddFrameHook_800575A8(&ZakoAI_Type6B_UpdatePuffs_8013F0CC);
}

s32 ZakoAI_Type6B_FindFreePuff_8013EF20(void) {
    s32 i;

    for (i = 7; i >= 0; i--) {
        if (D_80144A28_type6BPuffs[i].life == 0) {
            return i;
        }
    }

    return -1;
}

void ZakoAI_Type6B_SpawnPuff_8013EF5C(Vec3s *pos, Vec3s *vel, s8 slot, s8 kind) {
    s32 idx;
    ZakoType6BPuff *p;

    idx = ZakoAI_Type6B_FindFreePuff_8013EF20();
    if (idx != -1) {
        p = &D_80144A28_type6BPuffs[idx];
        p->x = pos->x;
        p->y = pos->y;
        p->z = pos->z;
        p->vx = vel->x;
        p->vy = vel->y;
        p->vz = vel->z;
        p->life = 8;
        p->owner = slot;
        p->hurts = kind;
    }
}

// ZakoType6BPuff (now ZakoType6BPuff): x = 0x00 ZakoType6BPuff.x; y = 0x02 ZakoType6BPuff.y; z = 0x04 ZakoType6BPuff.z; unk06 = 0x06; owner = 0x12 ZakoType6BPuff.owner: slot of the emitting zako
void ZakoAI_Type6B_PuffHitTest_8013F018(ZakoType6BPuff *puff) {
    Zako *owner;
    s16 y;
    s32 dy;

    owner = &D_800E6A20_zako[puff->owner];

    if (Player_WithinXZ_80057114(puff->x, puff->z, 0xC8) != 0) {
        y = puff->y;
        dy = (y - D_800EC2C8_playerPosY) + 0x7D;
        if (dy < 0) {
            dy = -dy;
        }

        if (dy < 0xC9) {
            Zako_AddHitSphere_8005815C(owner, 0x64, puff->x, y, puff->z, 0x201, 0x202);
        }
    }
}

void ZakoAI_Type6B_UpdatePuffs_8013F0CC(void) {
    s32 i;
    ZakoType6BPuff *p;

    for (i = 7; i >= 0; i--) {
        p = &D_80144A28_type6BPuffs[i];
        if (p->life != 0) {
            p->life = p->life - 1;
            p->x = p->x + p->vx;
            p->y = p->y + p->vy;
            p->z = p->z + p->vz;
            Effect_SpawnPuffStill_8006D5C8(p);

            if (p->hurts != 0) {
                ZakoAI_Type6B_PuffHitTest_8013F018(p);
            }
        }
    }
}

void ZakoAI_Type6B_StartLoopSE_8013F170(Zako *z, s32 se) {
    if (z->loopSE == -1) {
        z->loopSE = Sound_AddLoopEntry_8008850C(se | 0x7000, 0x1000, &z->posX);
    }
}

void ZakoAI_Type6B_StopLoopSE_8013F1B0(Zako *z) {
    s8 slot;

    slot = z->loopSE;
    if (slot != -1) {
        Sound_FreeLoopSlot_800881F8(slot);
    }

    z->loopSE = -1;
}

void ZakoAI_Type6B_SetAnim_8013F1F4(Zako *obj, s32 animation) {
    Type6BSetAnimEntry *att0, *att1;

    obj->anim = animation;
    obj->animFrame = obj->animTable[obj->anim * 2];
    att0 = (Type6BSetAnimEntry *)obj->attach0;
    att1 = (Type6BSetAnimEntry *)obj->attach1;

    switch (animation) {
    case 9:
        att1->mode = 7;
        att0->mode = 7;
        att0->id = 0x5D;
        att1->id = 0x5E;
        return;
    case 8:
        att1->mode = 0x11;
        att0->mode = 0x11;
        att0->id = 0xE5;
        att1->id = -1;
        return;
    case 5:
        att1->mode = 0x10;
        att0->mode = 0x10;
        att0->id = 0xCB;
        att1->id = 0xC5;
        return;
    }
}

s32 ZakoAI_Type6B_PlayerDistance_8013F2A4(Zako *z) {
    s32 dist;

    if (Zako_IsPlayerOutOfRangeY_8005650C(z, z->posY) != 0) {
        return -1;
    }

    dist = Vec_Length_80046638(D_800EC2A0_player.posX - z->posX, 0, D_800EC2A0_player.posZ - z->posZ);
    if (dist > 0x1400) {
        return -1;
    }

    return dist;
}

s32 ZakoAI_Type6B_ChooseAttack_8013F318(Zako *z) {
    if (ZakoAI_Type6B_PlayerDistance_8013F2A4(z) == -1) {
        return 0;
    }

    if (z->unk8F != 0) {
        z->state = 6;
        ZakoAI_Type6B_SetAnim_8013F1F4(z, 9);
    } else {
        z->state = 9;
        ZakoAI_Type6B_SetAnim_8013F1F4(z, 8);
    }

    z->unk8F ^= 1;
    return 1;
}

void ZakoAI_Type6B_FireMissile_8013F390(Zako *obj, s32 k, s32 frame) {
    SVECTOR v;
    s16 *a;
    s16 *b;
    s32 w;
    s32 dy;
    u16 t;

    frame++;
    if (obj->animFrame == ((Key *)obj->animTable)[obj->anim].a + frame) {
        a = (s16 *)obj->attach0;
        b = (s16 *)obj->attach1;
        w = -(k * 2) + 12;
        dy = (k & 1) * 14 + 10;
        v.vx = (a[0] * w + b[0] * (16 - w)) / 16;
        v.vy = a[1] + dy;
        v.vz = (a[2] * w + b[2] * (16 - w)) / 16;
        t = D_800AE9D0_rand1 * 5 + 1;
        D_800AE9D0_rand1 = t;
        ((s32 (*)(SVECTOR *, Zako *, s32, s32))EnemyShot_Spawn_80059324)(&v, obj, 6, (u16)((t >> 8) % 5));
    }
}

void ZakoAI_Type6B_FireShots_8013F4C8(Zako *obj) {
    SVECTOR v;
    s16 *a;
    s16 *b;
    s32 t;

    t = obj->animFrame - ((Key *)obj->animTable)[obj->anim].a;
    if (t >= 5 && t < 31) {
        t = (t - 5) % 5;
        if (t == 0) {
            a = (s16 *)obj->attach0;
            b = (s16 *)obj->attach1;
            v.vx = a[0] - b[0];
            v.vy = 0;
            v.vz = a[2] - b[2];
            VectorNormalSS(&v, &v);
            v.vx /= 48;
            v.vy /= 48;
            v.vz /= 48;
            Obj_PlaySE_80055424(obj, 0x58);
            EnemyShot_Spawn_80059324(a, obj, 1, &v);
        } else if (t == 2) {
            Obj_PlaySE_80055424(obj, 0x58);
        }
    }
}

void ZakoAI_Type6B_EmitPuff_8013F630(Zako *z) {
    SVECTOR dir;
    SVECTOR *a = (SVECTOR *)z->attach0;
    SVECTOR *b = (SVECTOR *)z->attach1;

    dir.vx = a->vx - b->vx;
    dir.vy = a->vy - b->vy;
    dir.vz = a->vz - b->vz;
    VectorNormalSS(&dir, &dir);
    dir.vx = dir.vx / 64;
    dir.vy = dir.vy / 64;
    dir.vz = dir.vz / 64;

    if (z->anim == 5) {
        ZakoAI_Type6B_SpawnPuff_8013EF5C((Vec3s *)a, (Vec3s *)&dir, (s8)z->slot, 0);
    } else {
        ZakoAI_Type6B_SpawnPuff_8013EF5C((Vec3s *)a, (Vec3s *)&dir, (s8)z->slot, 1);
    }
}

void ZakoAI_Type6B_DamageEffects_8013F718(Zako *z) {
    u8 life;

    if ((z->state != 0xD) && (D_800EC410_game.frame & 1)) {
        life = z->life;
        if (life < 5U) {
            ZakoAI_Type6B_DamageSmoke_8013D73C(z);
            ZakoAI_Type6B_DamageSmoke_8013D73C(z);
            ZakoAI_Type6B_DamageSmoke_8013D73C(z);
            ZakoAI_Type6B_DamagePuffs_8013D8A8(z);
            ZakoAI_Type6B_DamagePuffs_8013D8A8(z);
            ZakoAI_Type6B_DamageZigzag_8013D840((u8 *)z);
            ZakoAI_Type6B_DamageZigzag_8013D840((u8 *)z);
            return;
        }

        if (life < 0xAU) {
            ZakoAI_Type6B_DamageSmoke_8013D73C(z);
            ZakoAI_Type6B_DamageSmoke_8013D73C(z);
            ZakoAI_Type6B_DamagePuffs_8013D8A8(z);
            ZakoAI_Type6B_DamageZigzag_8013D840((u8 *)z);
            return;
        }

        if (life < 0xFU) {
            ZakoAI_Type6B_DamageSmoke_8013D73C(z);
            ZakoAI_Type6B_DamageZigzag_8013D840((u8 *)z);
            return;
        }

        if (life < 0x14U) {
            ZakoAI_Type6B_DamageSmoke_8013D73C(z);
        }
    }
}

void ZakoAI_Type6B_Remove_8013F800(s32 z) {
    s32 left;

    left = D_80144650_type6BDropCount - 1; // after the drop the count doubles as the number left
    D_80144650_type6BDropCount = left;

    if (left == 0) {
        Mechanism_Signal_8005B8A0(0xF, 0x1E, 0);
    }

    Zako_Kill_80051EB8(z, 1);
}

void ZakoAI_Type6B_Explode_8013F850(Zako *z) {
    z->state = 0xD;
    ((void (*)(void))ZakoAI_Type6B_ScatterParts_8013E9E0)(); // takes z; it arrives through a0
    Obj_Countdown_800558AC(z, 0x3C);
    z->size = 0;
    Zako_DisableCollision_80051E54(z);
    Zako_DropItems_8005218C(z);
    Obj_PlaySE_80055424(z, 0x4D);
    Effect_Explosion_8006B450((s16)z->posX, (s16)z->posY, (s16)z->posZ);
}

s32 ZakoAI_Type6B_CheckHit_8013F8BC(Zako *z) {
    u32 flags;
    Ent80140730 *obj;
    s32 kind;

    if (z->kbMode != 0) {
        ((void (*)())ZakoAI_Type6B_StopLoopSE_8013F1B0)();

        if (z->life != 0) {
            if (Player_WithinXZ_80057114(z->posX, z->posZ, 1000) != 0) {
                Part *a = (Part *)z->attach0;
                Part *b = (Part *)z->attach1;
                b->bone = 0x10;
                a->bone = 0x10;
                a->vertex = 0xCB;
                b->vertex = 0xC5;
                z->prevAnim = 5;
            } else {
                z->prevAnim = 8;
            }
        } else {
            z->prevAnim = 9;
        }

        if (z->homeY + 0x600 < z->posY) {
            ZakoAI_Type6B_Remove_8013F800((s32)z);
        }

        return 1;
    }

    flags = z->flags.w;
    if ((flags >> 20) & 1) {
        z->flags.w = flags & 0xFFEFFFFF;

        if (z->life != 0) {
            if (Player_WithinXZ_80057114(z->posX, z->posZ, 1000) != 0) {
                z->state = 0xA;
                ZakoAI_Type6B_SetAnim_8013F1F4(z, 5);
                ZakoAI_Type6B_StartLoopSE_8013F170(z, 0x65);
                return 0;
            }

            z->state = 9;
            ZakoAI_Type6B_SetAnim_8013F1F4(z, 8);
            z->unkDD = 0;
        } else {
            z->state = 0xC;
            z->anim = 9;
            z->animFrame = ((Type10UpdateEntry *)z->animTable)[9].start;
            Obj_Countdown_800558AC(z, 0x1E);
            z->unkDD = 0;
        }
    } else if (z->unkDD != 0) {
        if ((z->contact >> 28) == 0xB) {
            obj = Collision_GetShape_800721D0((u16) z->contact & 0xFFF);
            kind = Collision_GetType_80072214((u16) z->contact & 0xFFF);
            if (((obj->unk24 & 0xFF00) != 0xD00) && (kind != 2)) {
                z->prevAnim = z->anim;
                z->anim = z->hitAnim;
                z->animFrame = ((Type10UpdateEntry *)z->animTable)[z->anim].start;
                Zako_TakeHit_80052600(z);
                Zako_PlayHitEffect_80052884(z);
                return 1;
            }
        }
    }

    return 0;
}

s32 ZakoAI_Type6B_CheckPlayerClose_8013FAD4(Zako *z) {
    if (ZakoAI_Type6B_PlayerDistance_8013F2A4(z) < 0x4E3) {
        z->state = 0xB;
        z->anim = 0xB;
        z->animFrame = z->animTable[0x16];
        return 1;
    }

    return 0;
}

void ZakoAI_Type6B_AddBodyHitSphere_8013FB24(Zako *z) {
    u8 cooldown;
    u8 state;

    if (z->size == 0) {
        return;
    }

    state = z->state;
    if (state == 0xC) {
        return;
    }

    if (state == 0xD) {
        return;
    }

    cooldown = z->unkDE;
    if (cooldown != 0) {
        z->unkDE = cooldown - 1;
        return;
    }

    if (Zako_PopHitResult_8005830C(z, 1) == 6) {
        z->unkDE = 0xA;
        return;
    }

    z->hit[1] = Zako_AddHitSphereNear_80058240(z, 0x118, (s16)z->posX, (s16)(z->posY - 0xC8), (s16)z->posZ, 0, 0x100);
}

void ZakoAI_Type6B_Init_8013FBDC(Zako *a) {
    SubThing *p;

    a->shadowSize = 0x12C;
    a->turnSpeed = 0x5B;
    a->radius = 0xE6;
    a->height = 0x190;
    a->hitAnim = 4;
    a->weight = 7;
    a->drops = 6;
    a->loopSE = -1;
    a->flags.w &= 0xFCFFFFFF;
    a->flags.w |= 0x1000000;
    a->flags.w |= 0x200000;
    a->size = 0;
    a->unkDD = 1;
    a->flags.w &= ~0x1000;
    a->life = 0x14;
    a->flags.w |= 0x2000;

    p = &D_80144658_type6BLauncherPorts[D_800E7860_zakoGen.live].attach0;
    a->attach0 = (s32)p;
    p->bone = 7;
    ((SubThing *)a->attach0)->vertex = 0x5D;

    p = &D_80144658_type6BLauncherPorts[D_800E7860_zakoGen.live].attach1;
    a->attach1 = (s32)p;
    p->bone = 7;
    ((SubThing *)a->attach1)->vertex = 0x5E;

    ZakoAI_Type6B_ClearPuffs_8013EEDC();

    a->state = 1;
    a->unkDE = 0;
    a->unk8F = 0;
    a->posY -= 0xBB8;
    Zako_DisableCollision_80051E54(a);
    D_80144650_type6BDropCount = 0;
    D_800E7860_zakoGen.live++;
}

// A big shooter that waits high above its home (posY - 0xBB8). Each one counts itself into D_80144650_type6BDropCount when Spike comes near, and they all drop together once the count reaches D_800E7861_zakoGenLive. It fires missiles (state 7) or shots (state 9); when CheckHit sees flag bit 20 with Spike within 1000 it emits puffs instead (state 10). When the last one is removed, Mechanism_Signal(0xF, 0x1E, 0) advances spawn entry 0x1E.
void ZakoAI_Type6B_Update_8013FD38(Zako *z) {
    s32 d;

    if (((z->flags.w >> 3) & 1) == 0) {
        ZakoAI_Type6B_Init_8013FBDC(z);
        z->flags.w |= 8;
    }

    Zako_EmptyStub_80058154(z, z->radius);
    ZakoAI_Type6B_DamageEffects_8013F718(z);

    if (ZakoAI_Type6B_CheckHit_8013F8BC(z) != 0) {
        return;
    }

    Zako_TurnToPlayer_8005698C(z);

    switch (z->state) {
    case 12:
        if (((Type10UpdateEntry *)z->animTable)[z->anim].start + 3 < z->animFrame) {
            z->animFrame = ((Type10UpdateEntry *)z->animTable)[z->anim].start;
        }

        ((void (*)(Zako *))ZakoAI_Type6B_DyingBlasts_8013DAC8)(z);

        if (Obj_Countdown_800558AC(z, -1) == 0) {
            ZakoAI_Type6B_Explode_8013F850(z);
        }
        break;
    case 13:
        ZakoAI_Type6B_UpdateParts_8013ECCC(z);

        if (Obj_Countdown_800558AC(z, -1) == 0) {
            ZakoAI_Type6B_Remove_8013F800((s32)z);
        }
        break;
    case 1:
        if (Player_WithinXZ_80057114(z->homeX, z->homeZ, 0x800) != 0) {
            if (((z->homeY - D_800EC2C8_playerPosY) < 0 ? -(z->homeY - D_800EC2C8_playerPosY) : (z->homeY - D_800EC2C8_playerPosY)) < 200) {
                D_80144650_type6BDropCount++;
                z->state = 2;
            }
        }
        break;
    case 2:
        if (D_80144650_type6BDropCount == D_800E7861_zakoGenLive) {
            z->state = 3;
            z->anim = 12;
            z->animFrame = ((Type10UpdateEntry *)z->animTable)[z->anim].start;
            z->size = 12;
            z->velY = 0;
            Zako_EnableCollision_80051DEC(z);
        }
        break;
    case 3:
        Zako_TurnToPlayer_8005698C(z);
        z->velY += 7;
        Zako_ClampAnimFrame_800570F4(z, ((Type10UpdateEntry *)z->animTable)[z->anim].start + 0x28);

        if (Zako_FallToGround_800564AC(z) != 0) {
            z->state = 5;
            Obj_PlaySE_80055424(z, 0x4B);
            Obj_PlaySE_80055424(z, 0x8D);
            ZakoAI_Type6B_LandingRing_8013E990(z);
        }
        break;
    case 5:
        Zako_TurnToPlayer_8005698C(z);

        if (z->animFrame < ((Type10UpdateEntry *)z->animTable)[z->anim].end) {
            break;
        }

        z->state = 4;
        z->anim = 0;
        z->animFrame = ((Type10UpdateEntry *)z->animTable)[0].start;
        break;
    case 4:
        ZakoAI_Type6B_ChooseAttack_8013F318(z);
        break;
    case 11:
        if (z->animFrame >= ((Type10UpdateEntry *)z->animTable)[z->anim].end && ZakoAI_Type6B_ChooseAttack_8013F318(z) == 0) {
            z->state = 4;
            z->anim = 0;
            z->animFrame = ((Type10UpdateEntry *)z->animTable)[0].start;
        }
        break;
    case 6:
        if (z->animFrame >= ((Type10UpdateEntry *)z->animTable)[z->anim].end) {
            z->state = 7;
            z->anim = 10;
            z->animFrame = ((Type10UpdateEntry *)z->animTable)[10].start;
        }
        break;
    case 7:
        ZakoAI_Type6B_FireMissile_8013F390(z, 0, 0);
        ZakoAI_Type6B_FireMissile_8013F390(z, 4, 0);

        if (z->animFrame >= ((Type10UpdateEntry *)z->animTable)[z->anim].end && ZakoAI_Type6B_CheckPlayerClose_8013FAD4(z) == 0) {
            z->state = 8;
            Obj_Countdown_800558AC(z, 0x14);
        }
        break;
    case 8:
        Zako_ClampAnimFrame_800570F4(z, ((Type10UpdateEntry *)z->animTable)[z->anim].start);

        if (ZakoAI_Type6B_CheckPlayerClose_8013FAD4(z) == 0 && Obj_Countdown_800558AC(z, -1) == 0) {
            z->state = 11;
            z->anim = 11;
            z->animFrame = ((Type10UpdateEntry *)z->animTable)[11].start;
        }
        break;
    case 9:
        ZakoAI_Type6B_FireShots_8013F4C8(z);

        if (z->animFrame >= ((Type10UpdateEntry *)z->animTable)[z->anim].end - 1) {
            z->unkDD = 1;
            z->state = 11;
            z->anim = 0;
            z->animFrame = ((Type10UpdateEntry *)z->animTable)[0].start;
        }
        break;
    case 10:
        ZakoAI_Type6B_EmitPuff_8013F630(z);

        if (z->animFrame >= ((Type10UpdateEntry *)z->animTable)[z->anim].end) {
            if (z->anim == 5) {
                z->anim = 6;
                z->animFrame = ((Type10UpdateEntry *)z->animTable)[6].start;
            } else {
                z->state = 11;
                z->anim = 7;
                z->animFrame = ((Type10UpdateEntry *)z->animTable)[7].start;
                ZakoAI_Type6B_StopLoopSE_8013F1B0(z);
            }
        }
        break;
    }

    ZakoAI_Type6B_AddBodyHitSphere_8013FB24(z);
}

// ---- Zako type 0x08 -------------------------------------------------------

void ZakoAI_Type08_ClearBolts_801401F4(void) {
    s32 i;

    for (i = 5; i >= 0; i--) {
        D_80144AD0_type08Bolts[i].timer = 0;
    }

    Zako_AddFrameHook_800575A8(&ZakoAI_Type08_DrawBolts_80140310);
}

s32 ZakoAI_Type08_FindFreeBolt_80140238(void) {
    s32 i;

    for (i = 5; i >= 0; i--) {
        if (D_80144AD0_type08Bolts[i].timer == 0) {
            return i;
        }
    }

    return -1;
}

void ZakoAI_Type08_SpawnBolt_80140274(Blk8 *pos, Blk8 *end) {
    s32 idx;
    Ent *bolt;

    idx = ZakoAI_Type08_FindFreeBolt_80140238();
    if (idx != -1) {
        bolt = (Ent *)((u8 *)D_80144AD0_type08Bolts + idx * sizeof(Ent));
        bolt->start = *pos;
        bolt->end = *end;
        bolt->timer = 3;
    }
}

void ZakoAI_Type08_DrawBolts_80140310(void)
{
    s32 i;
    Type08DrawBoltsEntry *entry;

    for (i = 5; i >= 0; i--) {
        entry = (Type08DrawBoltsEntry *)((u8 *)D_80144AD0_type08Bolts + i * sizeof(Type08DrawBoltsEntry));
        if (entry->timer != 0) {
            entry->timer--;
            Effect_DrawBolt_8006F2D4(&entry->start, &entry->end, ((struct { u16 frame; } *)&D_800EC410_game)->frame);
        }
    }
}

void ZakoAI_Type08_MuzzlePos_80140380(Zako *z, SVECTOR *out, s32 dist) {
    out->vx = z->posX + ((z->dir.vx * dist) >> 12);
    out->vy = (z->posY + ((z->dir.vy * dist) >> 12)) - 0x4C;
    out->vz = z->posZ + ((z->dir.vz * dist) >> 12);
}

void ZakoAI_Type08_ChargeEffect_801403E8(Zako *z) {
    SVECTOR vel;
    Unk80140380 muzzle;
    u8 c;

    c = z->countdown;
    if (c >= 0x41) {
        if ((c & 3) == 0) {
            D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1;
            vel.vx = z->velX + ((D_800AE9D0_rand1 >> 8) - 0x80) * 2;
            D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1;
            vel.vy = z->velY - ((D_800AE9D0_rand1 >> 8) - 0x80) * 2;
            D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1;
            vel.vz = z->velZ + ((D_800AE9D0_rand1 >> 8) - 0x80) * 2;
            ZakoAI_Type08_MuzzlePos_80140380(z, (SVECTOR *)&muzzle, 0x72);
            ZakoAI_Type08_SpawnBolt_80140274((Blk8 *)&muzzle, (Blk8 *)&vel);
        }

        if (z->countdown >= 0x4B) {
            D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1;
            if (((D_800AE9D0_rand1 >> 8) & 3) == 0) {
                Obj_PlaySE_80055424(z, 0x5B);
            }
        }
    } else {
        u8 d;

        d = 0x40 - c;

        if (c == 0x40) {
            Obj_PlaySE_80055424(z, 0x8E);
        }

        Effect_DrawTexturedSphere_8006E614(&z->velX, z->countdown * 24, 4, (d << 16) | (d << 8) | d);
        z->countdown = z->countdown * 3 / 4;
    }
}

void ZakoAI_Type08_Fire_80140598(Zako *self) {
    SVECTOR dir;
    int x;
    int y;
    int z;
    int dy;
    void *vel;

    dir.vx = D_800EC2A0_player.posX - self->posX;
    dy = (u16)self->posY;
    dir.vy = D_800EC2A0_player.posY - dy - 0x34;
    dir.vz = D_800EC2A0_player.posZ - self->posZ;
    VectorNormalSS(&dir, &dir);
    x = dir.vx;
    if (x < 0) {
        x += 0xF;
    }

    y = dir.vy;
    dir.vx = x >> 4;

    if (y < 0) {
        y += 0xF;
    }

    z = dir.vz;
    dir.vy = y >> 4;

    if (z < 0) {
        z += 0xF;
    }

    vel = &self->velX;
    dir.vz = z >> 4;
    EnemyShot_Spawn_80059324(vel, self, 2, &dir);
    Effect_SpawnRings_800702E4((s32)vel, (s32 *)D_8014416C_fireRing, 1, 0, (SVECTOR *)&self->dir);
    Obj_PlaySE_80055424(self, 0xA0);
}

void ZakoAI_Type08_AimAtPlayer_80140694(Zako *z) {
    SVECTOR *dir;

    z->dir.vx = D_800EC2A0_player.posX - z->posX;
    z->dir.vy = D_800EC2A0_player.posY - z->posY;
    z->dir.vz = D_800EC2A0_player.posZ - z->posZ;
    dir = &z->dir;
    VectorNormalSS(dir, dir);
}

s32 ZakoAI_Type08_PlayerNearHome_801406FC(Zako *z) {
    return Zako_IsPlayerOutOfRange_8005656C(z, z->homeX, z->posY, z->homeZ, 0x800) == 0;
}

s32 ZakoAI_Type08_CheckHit_80140730(Zako *z) {
    Ent80140730 *shape;

    if ((z->contact >> 0x1C) == 0xB) {
        shape = Collision_GetShape_800721D0((u16)z->contact & 0xFFF);
        if ((z->state != 1) || ((shape->unk24 & 0xFF00) == 0x800)) {
            Zako_TakeHit_80052600(z);
            Zako_PlayHitEffect_80052884(z);
            return 1;
        }

        Zako_SpawnDeflectSparks_8005746C(z, (s16)(shape->x - z->posX), (s16)(z->posY - shape->y), (s16)(shape->z - z->posZ));
        Obj_PlaySE_80055424(z, 0x67);
        return 0;
    }

    return 0;
}

void ZakoAI_Type08_Update_80140800(Zako *obj) {
    if (!((obj->flags.w >> 3) & 1)) {
        obj->shadowSize = 100;
        obj->turnSpeed = 0x5B;
        obj->radius = 0xC8;
        obj->height = 0xC8;
        obj->flags.w = (obj->flags.w & 0xFF3FFFFF) | 0x800000;
        obj->drops = 4;
        obj->flags.w &= ~0x1000;
        obj->size = 6;
        obj->flags.w = (obj->flags.w & 0xFCFFFFFF) | 0x2000000;
        ZakoAI_Type08_ClearBolts_801401F4();
        obj->state = 1;
        obj->anim = 0;
        obj->animFrame = ((Type10UpdateEntry *)obj->animTable)[0].start;
        obj->flags.w |= 8;
    }

    Zako_EmptyStub_80058154(obj, obj->radius);

    if (ZakoAI_Type08_CheckHit_80140730(obj) != 0) {
        return;
    }

    ZakoAI_Type08_AimAtPlayer_80140694(obj);

    switch (obj->state) {
    case 1:
        if (ZakoAI_Type08_PlayerNearHome_801406FC(obj) != 0) {
            obj->state = 2;
            obj->anim = 1;
            obj->animFrame = ((Type10UpdateEntry *)obj->animTable)[1].start;
            Obj_PlaySE_80055424(obj, 0x5C);
        }
        break;
    case 2:
        if (obj->animFrame >= ((Type10UpdateEntry *)obj->animTable)[obj->anim].end) {
            obj->state = 3;
            obj->anim = 2;
            obj->animFrame = ((Type10UpdateEntry *)obj->animTable)[2].start;
            Obj_Countdown_800558AC(obj, 0x90);
        }
        break;
    case 3:
        ZakoAI_Type08_MuzzlePos_80140380(obj, (SVECTOR *)&obj->velX, 0xA2);
        ZakoAI_Type08_ChargeEffect_801403E8(obj);

        if (Obj_Countdown_800558AC(obj, -1) == 0) {
            ZakoAI_Type08_Fire_80140598(obj);
            obj->state = 4;
            Obj_Countdown_800558AC(obj, 0x1E);
        }
        break;
    case 4:
        if (Obj_Countdown_800558AC(obj, -1) == 0) {
            if (ZakoAI_Type08_PlayerNearHome_801406FC(obj) != 0) {
                obj->state = 3;
                Obj_Countdown_800558AC(obj, 0x90);
            } else {
                obj->state = 5;
                obj->anim = 3;
                obj->animFrame = ((Type10UpdateEntry *)obj->animTable)[3].start;
                Obj_PlaySE_80055424(obj, 0x5C);
            }
        }
        break;
    case 5:
        if (obj->animFrame >= ((Type10UpdateEntry *)obj->animTable)[obj->anim].end) {
            obj->state = 1;
            obj->anim = 0;
            obj->animFrame = ((Type10UpdateEntry *)obj->animTable)[0].start;
        }
        break;
    }
}

// ---- Mechanisms -----------------------------------------------------------

s32 Mechanism_AllOnTriggerInit_80140AA0(Unk80140AA0 *self) {
    if (self->unkA == 0) {
        self->state = 0;
    } else {
        Mechanism_Trigger_8008FD10((s32)self->target, (Actor *)self);
        self->state = 1;
    }

    return 0;
}

s32 Mechanism_AllOnTriggerUpdate_80140AF0(Unk80140AA0 *self) {
    switch (self->state) {
    case 0:
        if (Mechanism_AllListedOn_80140B7C((AllListedOnObj *)self) != 0) {
            Mechanism_Trigger_8008FD10((s32)self->target, (Actor *)self);
            self->state = 1;
        }
        break;
    case 1:
        if (Mechanism_AllListedOn_80140B7C((AllListedOnObj *)self) == 0) {
            Mechanism_Trigger_8008FD10((s32)self->target, (Actor *)self);
            self->state = 0;
        }
        break;
    }

    return 0;
}

s32 Mechanism_AllListedOn_80140B7C(AllListedOnObj *self) {
    s16 i;
    s16 n;
    AllListedOnEntry *e;

    n = self->count;
    if (n <= 0) {
        return 0;
    }

    for (i = 0; i < n; i++) {
        e = (AllListedOnEntry *) (D_800F4638_mechanisms + *(s16 *) (i * 2 + (s32) self + 0x10) * sizeof(AllListedOnEntry));
        if (e->state != 1) {
            return 0;
        }
    }

    return 1;
}

int Mechanism_CountSlideZInit_80140C00(Task *task)
{
    RoomObj *object = &D_800EC410_game.roomObjs[task->index];
    short x = object->x;
    short y = object->y;
    short z = object->z;
    Mechanism *entry;

    object->baseX = x;
    object->baseY = y;
    object->baseZ = z;
    object->flags |= 0x8000;
    task->state = 0;
    task->counter = 0;
    task->field16 = -1;

    if (task->entry >= 0) {
        entry = &D_800EC410_game.mechanisms[task->entry];
        entry->unk6 = task->value;
    }

    if (task->other >= 0) {
        entry = &D_800EC410_game.mechanisms[task->other];
        entry->unk6 = task->value;
    }

    return 0;
}

s32 Mechanism_CountSlideZUpdate_80140CB4(Arg0 *self) {
    RoomObj *obj;
    Mechanism *n;
    s32 val;
    s32 c;

    val = 0;
    obj = &D_800EC410_game.roomObjs[self->roomObj];

    if (self->plusEntry >= 0) {
        n = &D_800EC410_game.mechanisms[self->plusEntry];
        val = n->unk16;
    }

    if (self->minusEntry >= 0) {
        n = &D_800EC410_game.mechanisms[self->minusEntry];
        val -= n->unk16;
    }

    c = self->limit;
    if (val > c) {
        val = c;
    } else if (val < -c) {
        val = -c;
    }

    if (val != 0) {
        if (self->loopSE < 0) {
            self->loopSE = Sound_PlayLooped_800879B8(1, 0x7F);
        } else {
            Sound_SetSEPosVolume_80087C0C(0x7F, self->loopSE, 0x1000, (s16 *)obj);
        }
    } else if (self->loopSE >= 0) {
        Sound_StopSE_80088144(0x7F, self->loopSE);
        self->loopSE = -1;
    }

    obj->z = obj->baseZ - val;

    if (obj->model >= 0) {
        D_800B4E24_roomModels[obj->model].posZ = obj->baseZ - val;
    }

    return 0;
}

s32 Mechanism_DriftPlatformInit_80140E1C(WorkArg *self) {
    RoomObj *ent;
    Mechanism *node;
    s32 t;
    s32 v;

    ent = &D_800EC410_game.roomObjs[self->roomObj];
    ent->baseX = ent->x;
    ent->baseY = ent->y;
    ent->baseZ = ent->z;
    self->state = 0;
    self->unk6 = 0;

    if (self->bounceEntry >= 0) {
        node = D_800EC410_game.mechanisms + self->bounceEntry;
        ent = &D_800EC410_game.roomObjs[node->roomObj];
        D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1;
        self->endX = ent->baseX;
        self->unk12 = ent->baseY;
        t = ((s32) (D_800AE9D0_rand1 >> 8) * 0x740) / 256;
        v = t - 0x3A0;
        self->moveZ = v;

        if (v < 0) {
            self->moveZ = t - 0x520;
        } else {
            self->moveZ = t - 0x220;
        }

        self->moveZ += 0x80;
    }

    return 0;
}

// Carries Spike and the RC car only while returning (state 2).
s32 Mechanism_DriftPlatformUpdate_80140F24(Ctrl *p) {
    RoomObj *e;
    RoomObj *f;
    Mechanism *u;
    s32 half;
    s32 v;
    s32 ox;
    s32 oz;

    e = &D_800EC410_game.roomObjs[p->roomObj];

    switch (p->state) {
    case 0:
        p->unk6 += p->speed;
        e->x = e->baseX - p->unk6;
        e->z = e->baseZ - (p->unk6 * p->moveZ) / (e->baseX - p->endX);

        if (e->model >= 0) {
            D_800B4E24_roomModels[e->model].posX = e->x;
            D_800B4E24_roomModels[e->model].posZ = e->z;
        }

        if (p->bounceEntry >= 0) {
            u = &D_800EC410_game.mechanisms[p->bounceEntry];
            f = &D_800EC410_game.roomObjs[u->roomObj];
            if (e->z + e->sizeZ > f->z - f->sizeZ && e->z - e->sizeZ < f->z + f->sizeZ &&
                e->x - f->x < e->sizeX + f->sizeX) {
                half = f->sizeZ / 2;
                if ((e->z - f->z < 0 ? -(e->z - f->z) : (e->z - f->z)) < half) {
                    p->moveZ = (e->baseZ - e->z) / ((e->baseX - f->x) / p->speedCentre);
                    p->moveX = p->speedCentre;
                    p->state = 1;
                } else {
                    p->moveX = p->speed;

                    if (e->z < f->z) {
                        p->moveZ = -p->speed;
                    } else {
                        p->moveZ = p->speed;
                    }

                    p->state = 2;
                }

                Sound_PlaySEAt_80087AF8(0xB6, e);
                p->unk6 = 0;
                break;
            }
        }

        if (e->x < p->endX) {
            p->unk6 = 0;
            v = ((((u16)(D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1) >> 8) * 0x740) / 256);
            p->moveZ = v - 0x3A0;

            if (v - 0x3A0 < 0) {
                p->moveZ = v - 0x520;
            } else {
                p->moveZ = v - 0x220;
            }

            p->moveZ += 0x80;
            Sound_PlaySEAt_80087AF8(0xB5, &e->baseX);
        }
        break;
    case 1:
        if (++p->unk6 >= 0x1F) {
            p->state = 2;
            p->unk6 = 0;
        }
        break;
    case 2:
        ox = e->x;
        oz = e->z;
        e->x += p->moveX;
        e->z += p->moveZ;

        if (e->model >= 0) {
            D_800B4E24_roomModels[e->model].posX = e->x;
            D_800B4E24_roomModels[e->model].posZ = e->z;
        }

        if (D_800EC2A0_player.floorObj == p->roomObj) {
            D_800EC2A0_player.posX += e->x - ox;
            D_800EC2A0_player.posZ += e->z - oz;
        }

        if (D_800F5AE0_rcCar.floorObj == p->roomObj) {
            D_800F5AE0_rcCar.posX += e->x - ox;
            D_800F5AE0_rcCar.posZ += e->z - oz;
        }

        if (e->x > e->baseX) {
            p->unk6 = 0;
            v = ((((u16)(D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1) >> 8) * 0x740) / 256);
            p->moveZ = v - 0x3A0;

            if (v - 0x3A0 < 0) {
                p->moveZ = v - 0x520;
            } else {
                p->moveZ = v - 0x220;
            }

            p->state = 0;
            p->moveZ += 0x80;
            Sound_PlaySEAt_80087AF8(0xB5, &e->baseX);
        }
        break;
    }

    return 0;
}

s32 Mechanism_CountStretchInit_8014143C(CountStretchInitArg0 *self) {
    SVECTOR scale;
    RoomObj *obj;
    Mechanism *e;
    s32 idx;
    s32 size;

    obj = &D_800EC410_game.roomObjs[self->roomObj];
    self->state = 0;
    self->unk6 = 0;
    self->scaleZ = self->scaleMin;
    self->baseSizeZ = obj->sizeZ;
    idx = self->countEntry;
    self->loopSE = -1;

    if (idx >= 0) {
        e = (Mechanism *)((u8 *)D_800EC410_game.mechanisms + (idx * 0x18));
        e->unk6 = self->scaleMax;
    }

    if (obj->model > 0) {
        scale.vy = 0x1000;
        scale.vx = 0x1000;
        scale.vz = self->scaleZ;
        Matrix_FromScale_800147F0(&scale, (MATRIX *)D_800B4E24_roomModels[obj->model].rotOrMtx);
        size = self->baseSizeZ * self->scaleZ;
        if (size < 0) {
            size += 0xFFF;
        }

        obj->sizeZ = size >> 0xC;
    }

    return 0;
}

s32 Mechanism_CountStretchUpdate_8014153C(Ctl *self) {
    SVec3 scale;
    SndA *obj;
    SndB *e;
    s32 count;
    s32 prod;

    count = 0;
    obj = &((struct Glob *)&D_800EC410_game)->roomObjs[self->roomObj];

    if (self->countEntry >= 0) {
        e = self->countEntry + ((struct Glob *)&D_800EC410_game)->mechanisms;
        count = e->count;
    }

    switch (self->state) {
    case 0:
        if (count < self->scaleZ) {
            self->state = 2;
        } else {
            self->scaleZ = count;

            if (count >= self->scaleMax) {
                self->scaleZ = self->scaleMax;
                self->state = 1;
                self->timer = self->holdFrames;
            }
        }
        break;
    case 1:
        self->timer -= 1;
        if (self->timer < 0) {
            self->state = 2;
        }
        break;
    case 2:
        self->scaleZ -= self->shrinkStep;
        if (self->scaleZ < count) {
            self->scaleZ = count;

            if (count >= self->scaleMax) {
                self->scaleZ = self->scaleMax;
                self->state = 1;
                self->timer = self->scaleMin; // scaleMin, not holdFrames (true to the bytes)
            } else {
                self->state = 0;
            }
        } else if (self->scaleZ < self->scaleMin) {
            self->scaleZ = self->scaleMin;
            self->state = 0;
        }
        break;
    }

    if (self->scaleZ > self->scaleMin) {
        if (self->loopSE < 0) {
            self->loopSE = Sound_PlayLooped_800879B8(1, 0x7F);
        } else {
            Sound_SetSEPosVolume_80087C0C(0x7F, self->loopSE, 0x1800, (s16 *)obj);
        }
    } else if (self->loopSE >= 0) {
        Sound_StopSE_80088144(0x7F, self->loopSE);
        self->loopSE = -1;
    }

    if (obj->model > 0) {
        scale.x = scale.y = 0x1000;
        scale.z = self->scaleZ;
        Matrix_FromScale_800147F0((SVECTOR *)&scale, (void *)D_800B4E24_roomModels[obj->model].rotOrMtx);
        prod = self->baseSizeZ * self->scaleZ;
        if (prod < 0) {
            prod += 0xFFF;
        }

        obj->sizeZ = prod >> 12;
    }

    return 0;
}

s32 Mechanism_RevealSeqInit_80141790(Struct8014 *self) {
    s16 ids[8];
    s16 i;
    s16 count;
    Entry38 *e;
    s16 id;
    u16 t;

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
        id = ids[i];
        if (id >= 0 && id != 0xFF) {
            e = D_800F4410_gameHi.roomObjs + id;
            count++;
            e->flags = (e->flags & 0xFFF0) | 1;
            t = e->model + i;
            e->model = t;
            D_800B4E24_roomModels[(s16)t].areaMask = 0;
        }
    }

    self->state = 0;
    self->timer = 0;
    self->interval = self->duration / count;
    return 0;
}

s32 Mechanism_RevealSeqUpdate_801418DC(Anim801418DC *self) {
    s16 ids[8];
    s32 num;
    s32 den;
    RoomObj *obj;

    self->timer++;
    if (self->timer < self->duration * 2) {
        if (self->timer >= (self->interval / 2) * 2) {
            ids[0] = self->objIds01 >> 8;
            ids[1] = (u8)self->objIds01;
            ids[2] = self->objIds23 >> 8;
            ids[3] = (u8)self->objIds23;
            ids[4] = self->objIds45 >> 8;
            ids[5] = (u8)self->objIds45;
            ids[6] = self->objIds67 >> 8;
            ids[7] = (u8)self->objIds67;
            num = self->timer - (self->interval / 2) * 2;
            den = self->interval * 2;
            if ((num % den) == 0) {
                obj = &D_800EC410_game.roomObjs[ids[num / den]];
                obj->flags = (obj->flags & 0xFFF0) | 2;
                D_800B4E24_roomModels[obj->model].areaMask = 0xFFFF;
            }
        }
    }

    return 0;
}

s32 Mechanism_AppearOnTriggerInit_80141A6C(AppearOnTriggerInitCtrl *self) {
    s32 mdl;
    s32 st;
    s32 idx;
    RoomObj *obj;
    Mechanism *trig;

    obj = D_800EC410_game.roomObjs + self->roomObj;
    mdl = obj->model;
    obj->flags = (obj->flags & 0xFFF0) | 1;

    if (mdl >= 0) {
        D_800B4E24_roomModels[mdl].areaMask = 0;
    }

    idx = self->watchEntry;
    self->unk6 = 0;

    if (idx >= 0) {
        trig = D_800EC410_game.mechanisms + idx;
        st = trig->state;
        if (st == 1) {
            mdl = obj->model;
            if (mdl >= 0) {
                D_800B4E24_roomModels[mdl].areaMask = 0xFFFF;
            }

            obj->flags = (obj->flags & 0xFFF0) | 2;
            self->state = st;
            return 0;
        }
    }

    self->state = 0;
    self->count = -1;
    return 0;
}

s32 Mechanism_AppearOnTriggerUpdate_80141B4C(Msg *self) {
    RoomObj *obj;
    Mechanism *slot;
    int mode;
    int idx;
    int st;
    int mdl;

    obj = &D_800EC410_game.roomObjs[self->roomObj];
    mode = self->state;
    switch (mode) {
    case 0:
        idx = self->watchEntry;
        if (idx >= 0) {
            slot = (Mechanism *)((u8 *)D_800EC410_game.mechanisms + idx * 24);
            st = slot->state;
            if (st == 1) {
                mdl = obj->model;
                if (mdl >= 0) {
                    D_800B4E24_roomModels[mdl].areaMask = 0xFFFF;
                }

                obj->flags = (obj->flags & 0xFFF0) | 2;
                self->state = st;
            }
        }
        break;
    case 1:
        if (obj->unk32 == self->seStep) {
            ((void (*)(s32))Sound_PlaySEAt_80087AF8)(0x9B);
        }
        break;
    case 2:
        break;
    }

    return 0;
}

s32 Mechanism_GrowOnStepInit_80141C3C(Mechanism *e) {
    RoomObj *obj;
    int idx;
    unsigned short sizeY;

    obj = &D_800EC410_game.roomObjs[e->roomObj];
    sizeY = obj->sizeY;
    idx = obj->model;
    obj->baseY = sizeY;

    if (idx >= 0) {
        D_800B4E24_roomModels[idx].areaMask = 0;
    }

    e->unkE = -1;
    e->state = 0;
    e->unk6 = 0;
    e->unk12 = 0;
    e->unk14 = 0;
    e->unk16 = 0;
    return 0;
}

s32 Mechanism_GrowOnStepUpdate_80141CB4(Anim *self) {
    Scale scale;
    Game *bank;
    RoomObj *obj;
    s16 id;

    bank = &D_800EC410_game;
    id = self->id;
    obj = &bank->roomObjs[id];

    switch (self->state) {
    case 0:
        if (D_800EC2F8_playerFloorObj == id && self->blocked == 0) {
            self->state = 1;
            self->blocked = 0;

            if (obj->model >= 0) {
                D_800B4E24_roomModels[obj->model].areaMask = 0xFFFF;
            }

            self->loopSE = Sound_PlayLooped_800879B8(0, 0xB1);
        } else if (D_800EC2F8_playerFloorObj < 0 && self->blocked != 0) {
            self->blocked = 0;
        }
        break;
    case 1:
        self->growFrame++;
        if (self->growFrames < self->growFrame) {
            self->state = 2;
            self->holdTimer = 0;
            self->growFrame = self->growFrames;
        }
        break;
    case 2:
        self->holdTimer++;
        if (self->holdFrames < self->holdTimer) {
            self->state = 3;
            self->holdTimer = 0;
            Sound_PlaySE_800878D0(0xB2);
        }
        break;
    case 3:
        self->growFrame--;
        if (self->growFrame < 0) {
            self->state = 0;
            self->growFrame = 0;

            if (obj->model >= 0) {
                D_800B4E24_roomModels[obj->model].areaMask = 0;
            }

            self->blocked = (D_800EC2F8_playerFloorObj == self->id);
        }
        break;
    }

    obj->sizeY = obj->baseY + (self->growHeight * self->growFrame) / self->growFrames;

    if (D_800EC2A0_player.floorObj == self->id) {
        D_800EC2A0_player.posY += self->prevSizeY - obj->sizeY;
        Camera_MoveCurrent_800476B0(0, (s16)(self->prevSizeY - obj->sizeY), 0);
    }

    self->prevSizeY = obj->sizeY;

    scale.x = scale.z = 0x1000;
    scale.y = (self->growFrame << 12) / self->growFrames;

    if (obj->model >= 0) {
        Matrix_FromScale_800147F0((SVECTOR *)&scale, (MATRIX *)D_800B4E24_roomModels[obj->model].rotOrMtx);
    }

    return 0;
}

s32 Mechanism_RunOnTriggerInit_80141FCC(BarrierFlagUpdateArg0 *self) {
    RoomObj *obj;
    Mechanism *e;
    s32 state;

    obj = D_800EC410_game.roomObjs + self->roomObj;
    e = D_800EC410_game.mechanisms + self->watchEntry;
    state = e->state;
    if (state == 1) {
        self->state = state;
        obj->flags = (obj->flags & 0xFFF0) | 2;
    } else {
        self->state = 0;
        obj->flags = (obj->flags & 0xFFF0) | 1;
    }

    self->unk6 = 0;
    return 0;
}

s32 Mechanism_RunOnTriggerUpdate_8014205C(Arg8014205C *self) {
    RoomObj *obj;
    Mechanism *e;
    int state;

    obj = &D_800EC410_game.roomObjs[self->roomObj];

    switch (self->state) {
    case 0:
        e = &D_800EC410_game.mechanisms[self->watchEntry];
        state = e->state;
        if (state == 1) {
            self->state = state;
            obj->flags = (obj->flags & 0xFFF0) | 2;
            ((void (*)(s32, Arg8014205C *, s32))EventCam_Start_8004D3BC)(0, self, 1);
            D_800EC410_game.freezeFlags = 7;
        }
        break;
    case 1:
        if (obj->unk32 >= self->stopStep * 2) {
            obj->flags = (obj->flags & 0xFFF0) | 1;
            self->state = 2;
        }
        break;
    case 2:
        break;
    }

    return 0;
}

s32 Mechanism_ShrinkAwayInit_80142154(Mechanism *e) {
    RoomObj *obj;
    s16 idx;

    obj = &D_800EC410_game.roomObjs[e->roomObj];
    obj->unk34 = obj->sizeY;
    e->unk6 = 0;

    if (e->unk14 != 0) {
        idx = obj->model;
        if (idx >= 0) {
            D_800B4E24_roomModels[idx].areaMask = 0;
        }

        obj->flags |= 0x8000;
        e->state = 2;
    } else {
        e->state = 0;
    }

    return 0;
}

s32 Mechanism_ShrinkAwayUpdate_801421E4(ShrinkAwayUpdateCtl *self) {
    SVECTOR scale;
    RoomObj *obj;
    Mechanism *e;

    obj = &D_800EC410_game.roomObjs[self->roomObj];

    switch (self->state) {
    case 0:
        if (self->watchEntry >= 0) {
            e = &D_800EC410_game.mechanisms[self->watchEntry];
            if (e->state == 1) {
                self->state = 1;
                self->timer = 0;
                Sound_PlaySE_800878D0(0xAA);
                EventCam_Start_8004D3BC(0);
                D_800EC410_game.freezeFlags = 7;
            }
        }
        break;
    case 1:
        self->timer++;
        if (self->timer >= self->shrinkFrames) {
            if (obj->model >= 0) {
                D_800B4E24_roomModels[obj->model].areaMask = 0;
            }

            obj->flags |= 0x8000;
            self->state = 2;
        } else {
            scale.vz = 0x1000;
            scale.vx = 0x1000;
            scale.vy = ((self->shrinkFrames - self->timer) << 12) / self->shrinkFrames;
            obj->sizeY = (obj->unk34 * (self->shrinkFrames - self->timer)) / self->shrinkFrames;

            if (obj->model >= 0) {
                Matrix_FromScale_800147F0(&scale, (MATRIX *)D_800B4E24_roomModels[obj->model].rotOrMtx);
            }
        }
        break;
    case 2:
        break;
    }

    return 0;
}

s32 Mechanism_BarrierFlagInit_801423C8(Obj *self) {
    s32 st;
    Mechanism *e;

    e = (Mechanism *)((u32)D_800EC410_game.mechanisms + self->watchEntry * sizeof(Mechanism));
    st = e->state;
    if (st == 1) {
        self->state = st;
        D_800AFB02_barrierFlag = st;
    } else {
        self->state = 0;
        D_800AFB02_barrierFlag = 0;
    }

    self->unk6 = 0;
    return 0;
}

s32 Mechanism_BarrierFlagUpdate_80142424(BarrierFlagUpdateArg0 *self) {
    BarrierFlagUpdateArg0 *p = self;
    Mechanism *e;
    s32 st;

    if (p->state == 0) {
        e = D_800EC410_game.mechanisms + p->watchEntry;
        st = e->state;
        if (st == 1) {
            p->state = st;
            D_800AFB02_barrierFlag = st;
        }
    }

    return 0;
}

s32 Mechanism_FlagZapBarrierInit_8014247C(Mechanism *e) {
    s32 mode;
    RoomObj *obj;

    mode = D_800AFB02_barrierFlag;
    if (mode == 1) {
        e->state = mode;
        obj = &D_800EC410_game.roomObjs[e->roomObj];
        obj->flags |= 0x8000;
    } else {
        e->state = 0;
        e->unk16 = Sound_PlayLooped_800879B8(1, 0x66);
    }

    e->unk6 = 0;
    return 0;
}

// The barrier position is hard-coded (x -0x1400, z -0x1A00 to -0x1E00). Room 0x54's Mechanism_BarrierFlag turns it off through D_800AFB02_barrierFlag.
s32 Mechanism_FlagZapBarrierUpdate_80142508(Mechanism *self) {
    SVECTOR p0;
    SVECTOR p1;
    SVECTOR rot;
    VECTOR pos;
    Eff *e;
    s32 i;
    s32 j;
    s32 d;
    s32 c;
    SVECTOR *pp;
    u16 t;

    if (self->state == 0) {
        if (D_800AFB02_barrierFlag == 1) {
            RoomObj *e;
            self->state = 1;
            e = &D_800EC410_game.roomObjs[self->roomObj];
            e->flags |= 0x8000;
            Sound_StopSE_80088144(0x66, self->unk16);
        } else {
            for (i = 0; i < 8; i++) {
                p1.vx = -0x1400;
                d = ((i + 1) << 10) / 9;
                pp = &p1;
                p0.vx = -0x1400;
                p0.vz = -0x1A00;
                p1.vz = -0x1E00;
                p0.vy = p1.vy = -0x1800 - d;
                c = (u8)D_800EC410_game.frame;
                t = D_800AE9D0_rand1 * 5 + 1;
                D_800AE9D0_rand1 = t;
                Effect_DrawBolt_8006F2D4(&p0, pp, c * (t >> 8));
                D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1;
                Effect_DrawBolt_8006F2D4(&p0, pp, (u8)D_800EC410_game.frame * (D_800AE9D0_rand1 >> 8));
            }

            rot.vx = -0x1400;
            rot.vy = -0x1A00;
            rot.vz = -0x1C00;
            Sound_SetSEPosVolume_80087C0C(0x66, self->unk16, 0x1800, (s16 *)&rot);

            if (ABS(D_800EC2C4_playerPosX - -0x1400) < 0x81) {
                if (ABS(D_800EC2CC_playerPosZ - -0x1C00) < 0x201) {
                    if (ABS(D_800EC2C8_playerPosY - -0x1840) < 0x401) {
                        rot.vx = -0x1000;
                        rot.vy = 0;
                        rot.vz = 0;
                        pos.vx = D_800EC2A0_player.posX + 0x40;
                        pos.vy = D_800EC2A0_player.posY;
                        pos.vz = D_800EC2A0_player.posZ;
                        e = (Eff *)Collision_AllocShape_80072280();
                        if (e != 0) {
                            e->rot = rot;
                            e->pos.vx = pos.vx;
                            e->pos.vy = pos.vy;
                            e->pos.vz = pos.vz;
                            e->radius = 0x80;
                            e->unk24 = 0x401;
                            e->flags = 0x202;
                            Collision_Set_80071EA4(6, (ZapBarrierUpdateEff *)e, 0);
                        }
                    }
                }
            }
        }
    }

    return 0;
}

s32 Mechanism_PoweredRideInit_8014281C(Arg *self) {
    RoomObj *obj;
    RoomObj *switchObj;
    Mechanism *e;
    s32 state;
    s32 idx;

    obj = &D_800EC410_game.roomObjs[self->roomObj];
    obj->flags = (obj->flags & 0xFFF0) | 1;
    e = &D_800EC410_game.mechanisms[self->watchEntry];
    state = e->state;
    if (state == 1) {
        self->state = 3;
        D_800AFB04_poweredRideFlag = state;
        e = &D_800EC410_game.mechanisms[self->hideEntry];
        switchObj = &D_800EC410_game.roomObjs[e->roomObj];
        idx = switchObj->model;
        switchObj->flags |= 0x8000;

        if (idx >= 0) {
            D_800B4E24_roomModels[idx].areaMask = 0;
        }
    } else {
        self->state = 0;
        D_800AFB04_poweredRideFlag = 0;
    }

    self->unk6 = 0;
    return 0;
}

s32 Mechanism_PoweredRideUpdate_80142908(PoweredRideUpdateAnim *self) {
    RoomObj *obj;
    Mechanism *e;
    s32 state;

    obj = &D_800EC410_game.roomObjs[self->roomObj];

    switch (self->state) {
    case 0:
        e = &D_800EC410_game.mechanisms[self->watchEntry];
        state = e->state;
        if (state == 1) {
            self->state = state;
            self->timer = 0;
            D_800AFB04_poweredRideFlag = state;
            EventCam_Start_8004D3BC(0);
            Mechanism_Trigger_8008FD10(self->target, (Actor *)self);
            self->loopSE = Sound_PlayLooped_800879B8(0, 0xC0);
            D_800EC410_game.freezeFlags = 7;
        }
        break;
    case 1:
        self->timer++;
        if (self->powerFrames < self->timer) {
            self->state = 3;
            self->timer = 0;
            Sound_StopSE_80088144(0xC0, self->loopSE);
        }
        break;
    case 3:
        if (D_800EC2F8_playerFloorObj == self->roomObj) {
            self->state = 4;
            self->timer = 0;
            obj->flags = (obj->flags & 0xFFF0) | 2;
            Sound_PlaySE_800878D0(0x9C);
            Player_SetMode_8007B3D4(0xB);
            D_800EC410_game.freezeFlags = 0;
        }
        break;
    case 2:
    case 4:
        self->timer++;
        if (self->timer >= self->runFrames) {
            obj->flags = (obj->flags & 0xFFF0) | 1;
        }
        break;
    }

    return 0;
}

// D_800AFB04_poweredRideFlag is set by Mechanism_PoweredRide in room 0x52. Story byte 13 == 5 is the same test the room 0x4E/0x4F/0x55 mechanisms use.
s32 Mechanism_ShowByFlagInit_80142ACC(ShowByFlagInitArg0 *self) {
    s16 flag;
    Unk38 *obj;

    if (((struct UnkBig *)&D_800EC410_game)->room == 0x50) {
        flag = D_800AFB04_poweredRideFlag;
    } else {
        flag = Save_ProgressByte_8009648C(13) == 5;
    }

    obj = &((struct UnkBig *)&D_800EC410_game)->roomObjs[self->roomObj];

    if (self->mode == 0) {
        if (flag != 1) {
            obj->flags |= 0x8000;

            if (obj->model >= 0) {
                D_800B4E24_roomModels[obj->model].areaMask = 0;
            }
        }

        return 0;
    } else if (self->mode == 1) {
        if (flag != 0) {
            obj->flags |= 0x8000;

            if (obj->model >= 0) {
                D_800B4E24_roomModels[obj->model].areaMask = 0;
            }
        }

        return 0;
    } else if (flag == 1) {
        if (self->shiftX != 0) {
            obj->x += (u16)self->shiftX;
            D_800B4E24_roomModels[obj->model].posX += (u16)self->shiftX;
        }
    }

    return 0;
}

s32 Mechanism_TriggerOnCountInit_80142C10(Actor *self) {
    Mechanism *base;
    s32 off;

    base = D_800EC410_game.mechanisms;
    off = self->countEntry * sizeof(Mechanism);
    if (((Mechanism *)((u8 *)base + off))->unk16 > self->threshold) {
        Mechanism_Trigger_8008FD10(self->target, self);
        Mechanism_Trigger_8008FD10(self->target2, self);
        self->state = 2;
    } else {
        self->state = 0;
    }

    return 0;
}

s32 Mechanism_TriggerOnCountUpdate_80142C9C(Actor *self) {
    Mechanism *e;
    s16 cam;

    if (self->state != 1) {
        if (self->state < 2) {
            if (self->state == 0) {
                e = &D_800EC410_game.mechanisms[self->countEntry];
                if (e->unk16 > self->threshold) {
                    if (D_800EC410_game.playerMode == 8) {
                        self->state = 1;
                    }
                }
            }
        }
    } else {
        if (D_800EC410_game.playerMode == 0) {
            Mechanism_Trigger_8008FD10(self->target, self);
            Mechanism_Trigger_8008FD10(self->target2, self);
            cam = self->eventCam;
            if (cam > 0) {
                EventCam_Start_8004D3BC(cam - 1);
                D_800EC410_game.freezeFlags = 7;
            }

            self->state = 2;
        }
    }

    return 0;
}

s32 Mechanism_EnableOnCrossXInit_80142D9C(EnableOnCrossXInitActor *self) {
    Mechanism *e;
    RoomObj *obj;

    e = &D_800EC410_game.mechanisms[self->watchEntry];
    if ((e->state == 1) || (Save_ProgressByte_8009648C(0xD) == 5)) {
        self->state = 2;
        e = &D_800EC410_game.mechanisms[self->enableEntry];
        e->state = 0;
    } else {
        self->state = 0;
        e = &D_800EC410_game.mechanisms[self->enableEntry];
        e->state = 3;
    }

    obj = &D_800EC410_game.roomObjs[e->roomObj];
    obj->flags |= 0x8000;
    self->unk6 = -1;
    return 0;
}

s32 Mechanism_EnableOnCrossXUpdate_80142EA0(EnableOnCrossXUpdateArg *self) {
    s32 cam;
    Mechanism *e;

    if ((self->state == 0) && (D_800EC2C4_playerPosX > 0)) {
        cam = self->eventCam;
        self->state = 2;
        self->unk6 = 0;

        if (cam > 0) {
            EventCam_Start_8004D3BC(cam - 1);
            D_800EC410_game.freezeFlags = 5;
        }

        e = D_800EC410_game.mechanisms + self->enableEntry;
        e->state = 0;
    }

    return 0;
}

s32 Mechanism_StoryStateInit_80142F40(Mechanism *e) {
    RoomObj *obj;

    obj = &D_800EC410_game.roomObjs[e->roomObj];
    obj->flags |= 0x8000;

    if (Save_ProgressByte_8009648C(0xD) == 5) {
        e->state = 0;
    } else {
        e->state = 3;
    }

    return 0;
}

s32 Mechanism_StepRideUpdate_80142FB8(StepRideUpdateActor *self) {
    s16 idx;
    s16 state;
    RoomObj *obj;

    if (Save_ProgressByte_8009648C(3) == 5) {
        return 0;
    }

    idx = self->roomObj;
    state = self->state;
    obj = &D_800EC410_game.roomObjs[idx];

    switch (state) {
    case 0:
        if (D_800EC2F8_playerFloorObj == idx) {
            self->state = 1;
            self->timer = 0;
            obj->flags = (obj->flags & 0xFFF0) | 2;
            Player_SetMode_8007B3D4(0xB);
            D_800EC410_game.freezeFlags = 0;
        }

        return 0;
    case 1:
        self->timer = self->timer + 1;
        if (self->timer >= self->runFrames) {
            obj->flags = (obj->flags & 0xFFF0) | 1;
        }

        return 0;
    }

    return 0;
}

s32 Mechanism_ZapBarrierInit_801430B0(Entity801430B0 *self) {
    RoomObj *obj;
    Mechanism *e;

    obj = &D_800EC410_game.roomObjs[self->roomObj];
    obj->flags |= 0x8000;
    e = &D_800EC410_game.mechanisms[self->watchEntry];
    if (e->state == 1) {
        self->state = 2;
    } else {
        self->state = 0;
        self->loopSE = Sound_PlayLooped_800879B8(1, 0x66);
    }

    self->unk6 = 0;
    return 0;
}

s32 Mechanism_ZapBarrierUpdate_80143158(ZapBarrierUpdateCtrl *p) {
    SVECTOR a;
    SVECTOR b;
    Spawn s;
    RoomObj *sp;
    ZapBarrierUpdateEff *e;
    Mechanism *u;
    s32 i;

    sp = &D_800EC410_game.roomObjs[p->roomObj];

    switch (p->state) {
    case 0:
        u = &D_800EC410_game.mechanisms[p->watchEntry];
        if (u->state == 1) {
            p->state = 1;
            p->timer = 0;
            EventCam_Start_8004D3BC(0);
            D_800EC410_game.freezeFlags = 7;
            Sound_StopSE_80088144(0x66, p->loopSE);
        }

        a.vz = b.vz = sp->z;
        a.vy = b.vy = sp->y - sp->sizeY + 0x80;
        a.vx = sp->x + (sp->sizeX - 0xC0);
        b.vx = sp->x - (sp->sizeX - 0xC0);
        Effect_DrawBolt_8006F2D4(&a, &b, (u8)D_800EC410_game.frame * ((u16)(D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1) >> 8));
        Effect_DrawBolt_8006F2D4(&a, &b, (u8)D_800EC410_game.frame * ((u16)(D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1) >> 8));
        s.rot.vx = sp->x;
        s.rot.vy = sp->y - sp->sizeY + 0x80;
        s.rot.vz = sp->z;
        Sound_SetSEPosVolume_80087C0C(0x66, p->loopSE, 0x1800, (s16 *)&s);

        if (((D_800EC2C4_playerPosX - sp->x) < 0 ? -(D_800EC2C4_playerPosX - sp->x) : (D_800EC2C4_playerPosX - sp->x)) <= sp->sizeX &&
            ((D_800EC2CC_playerPosZ - sp->z) < 0 ? -(D_800EC2CC_playerPosZ - sp->z) : (D_800EC2CC_playerPosZ - sp->z)) <= sp->sizeZ) {
            s.rot.vy = 0;
            s.rot.vx = 0;
            s.rot.vz = -0x1000;
            s.x = D_800EC2A0_player.posX;
            s.y = D_800EC2A0_player.posY;
            s.z = D_800EC2A0_player.posZ + 0x40;
            e = Collision_AllocShape_80072280();
            if (e != 0) {
                e->rot = s.rot;
                e->x = s.x;
                e->y = s.y;
                e->z = s.z;
                e->radius = 0x80;
                e->unk24 = 0x401;
                e->flags = 0x202;
                Collision_Set_80071EA4(6, e, 0);
            }
        }
        break;
    case 1:
        if (++p->timer > 0x48) {
            p->timer = 0;
            p->state = 2;
            break;
        }

        if (p->timer % 9 == 0) {
            Sound_PlaySE_800878D0(0x75);
        }

        // fixed world spot (x 0x800, z -0x600..-0xA00), not this object's position as in state 0
        for (i = 0; i < 8 - p->timer / 9; i++) {
            a.vx = b.vx = 0x800;
            a.vz = -0x600;
            b.vz = -0xA00;
            a.vy = b.vy = -0x5A00 - ((i + 1) << 10) / 9;
            Effect_DrawBolt_8006F2D4(&a, &b, (u8)D_800EC410_game.frame * ((u16)(D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1) >> 8));
            Effect_DrawBolt_8006F2D4(&a, &b, (u8)D_800EC410_game.frame * ((u16)(D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1) >> 8));
        }
        break;
    case 2:
        break;
    }

    return 0;
}

s32 Mechanism_SwapModelInit_80143600(SwapModelInitActor *self) {
    Mechanism *e;

    e = &D_800EC410_game.mechanisms[self->watchEntry];
    if (e->state == 1 || Save_ProgressByte_8009648C(0xD) == 5) {
        self->state = 2;
        ((void (*)(void *, s32))RoomModel_BindFromTable_80015CE8)((*(u8 **)&D_800B4E24_roomModels) + (self->model << 5), self->mesh);
    } else {
        self->state = 0;
    }

    return 0;
}

s32 Mechanism_SwapModelUpdate_8014369C(Entity *self) {
    Mechanism *e;
    s32 trig;
    s16 timer;
    s16 state;

    state = self->state;
    switch (state) {
    case 0:
        e = D_800EC410_game.mechanisms + self->watchEntry;
        trig = e->state;
        if (trig == 1) {
            self->state = trig;
            self->timer = 0x12C;
            ((void (*)(RoomModel *, s32))RoomModel_BindFromTable_80015CE8)(&D_800B4E24_roomModels[self->model], self->mesh);
            self->loopSE = Sound_PlayLooped_800879B8(0, 0xB9);
        }
        break;
    case 1:
        timer = self->timer - 1;
        self->timer = timer;
        if (timer < 0) {
            Sound_StopSE_80088144(0xB9, self->loopSE);
            self->state = 2;
        } else if (timer == 0x5A) {
            Sound_StartBGM_80087534();
        } else if (timer < 0x5A) {
            Sound_ScaleSEVolume_80087C7C(0xB9, self->loopSE, timer, 0x5A);
        }
        break;
    case 2:
        break;
    }

    return 0;
}

s32 Mechanism_ModelOnTriggerInit_801437B4(BarrierFlagUpdateArg0 *self, s32 arg1, RoomObj *arg2) {
    s32 idx;
    s32 mode;
    RoomObj *obj;
    Mechanism *e;

    obj = arg2;
    idx = self->roomObj;
    if (idx >= 0) {
        obj = D_800EC410_game.roomObjs + idx;
    }

    e = D_800EC410_game.mechanisms + self->watchEntry;
    if ((e->state == 1) || (D_800AFB04_poweredRideFlag == 1)) {
        mode = self->mode;
        self->state = 1;

        if (mode == 0) {
            D_800B4E24_roomModels[self->model].areaMask = 0;

            if (self->roomObj >= 0) {
                obj->flags |= 0x8000;
            }
        } else if (mode == 2) {
            RoomModel_BindFromTable_80015CE8(&D_800B4E24_roomModels[self->model], self->mesh, obj);
        }
    } else {
        self->state = 0;

        if (self->mode == 1) {
            D_800B4E24_roomModels[self->model].areaMask = 0;
        }
    }

    return 0;
}

s32 Mechanism_ModelOnTriggerUpdate_801438E8(Cmd *self, s32 arg1, RoomObj *obj) {
    s32 mode;
    Mechanism *e;

    if (self->roomObj >= 0) {
        obj = &D_800EC410_game.roomObjs[self->roomObj];
    }

    if (self->state == 0) {
        e = &D_800EC410_game.mechanisms[self->watchEntry];
        if ((e->state == 1) || (D_800AFB04_poweredRideFlag == 1)) {
            mode = self->mode;
            self->state = 1;

            if (mode == 0) {
                D_800B4E24_roomModels[self->model].areaMask = 0;

                if (self->roomObj >= 0) {
                    obj->flags |= 0x8000;
                }
            } else if (mode == 2) {
                ((void (*)(RoomModel *, s16))RoomModel_BindFromTable_80015CE8)(&D_800B4E24_roomModels[self->model], self->mesh);
            } else {
                D_800B4E24_roomModels[self->model].areaMask = 0xFFFF;
            }
        }
    }

    return 0;
}

s32 Mechanism_AmbientSEInit_80143A1C(AmbientSEInitActor *self) {
    Mechanism *p;

    if ((D_800EC410_game.room != 0x4E) ||
        (self->loopSE91 = -1,
         p = (Mechanism *)((u8 *)D_800EC410_game.mechanisms + self->watchEntry * sizeof(Mechanism)),
         p->state != 0)) {
        self->loopSE91 = Sound_PlayLooped_800879B8(1, 0x91);
    }

    if (Save_ProgressByte_8009648C(0xD) == 5) {
        if (Sound_GetStartedBGMSeq_800864F0() < 0) {
            Sound_StartBGM_80087534();
        }
    } else {
        self->loopSEB7 = Sound_PlayLooped_800879B8(1, 0xB7);
        self->loopSEB8 = Sound_PlayLooped_800879B8(1, 0xB8);
    }

    return 0;
}

s32 Mechanism_AmbientSEUpdate_80143AEC(AmbientSEUpdateObj *self) {
    s16 pos[3];
    Mechanism *p;

    if (D_800EC410_game.room == 0x4E) {
        p = (Mechanism *)((s32)D_800EC410_game.mechanisms + self->watchEntry * sizeof(Mechanism));
        if (p->state != 0) {
            if (self->loopSE91 < 0) {
                self->loopSE91 = Sound_PlayLooped_800879B8(1, 0x91);
            } else {
                pos[1] = -0x140;
                pos[0] = 0;
                pos[2] = 0xE00;
                Sound_SetSEPosVolume_80087C0C(0x91, self->loopSE91, 0x1800, pos);
            }
        }
    } else {
        pos[1] = -0x2048;
        pos[0] = 0;
        pos[2] = -0x2600;
        Sound_SetSEPosVolume_80087C0C(0x91, self->loopSE91, 0x1800, pos);
    }

    if (Save_ProgressByte_8009648C(0xD) != 5) {
        Snd_SetSEVolScale_800A3650(self->loopSEB7, 0x1000, 0x1000);
        Snd_SetSEVolScale_800A3650(self->loopSEB8, 0x1000, 0x1000);
    }

    return 0;
}

s32 Mechanism_RiseOnActorAltInit_80143BE4(Mechanism *e) {
    RoomObj *obj;
    int state;
    int idx;
    int idx2;

    obj = &D_800EC410_game.roomObjs[e->roomObj];
    obj->baseX = obj->x;
    obj->baseY = obj->y;
    obj->baseZ = obj->z;
    state = e->unkA;
    if (state == 4) {
        e->state = state;
        e->unk6 = 0;
    } else {
        e->state = 1;
        e->unk6 = obj->sizeY;
        idx = obj->model;
        if (idx >= 0) {
            D_800B4E24_roomModels[idx].posY -= obj->sizeY;
        }

        idx2 = obj->model;
        obj->y -= obj->sizeY;

        if (idx2 >= 0) {
            D_800B4E24_roomModels[idx2].areaMask = 0;
        }
    }

    return 0;
}

s32 Mechanism_EventCamOnTriggerInit_80143CB8(Obj *self) {
    Mechanism *e;
    s32 state;

    e = D_800EC410_game.mechanisms + self->watchEntry;
    state = e->state;
    if (state == 1) {
        self->state = state;
    } else {
        self->state = 0;
    }

    return 0;
}

s32 Mechanism_EventCamOnTriggerUpdate_80143D08(EventCamOnTriggerUpdateActor *self) {
    Mechanism *e;

    if (self->state == 0) {
        e = D_800EC410_game.mechanisms;
        e += self->watchEntry;
        if (e->state == 1) {
            self->state = 1;
            ((void (*)(s32, EventCamOnTriggerUpdateActor *))EventCam_Start_8004D3BC)(0, self);
            D_800EC410_game.freezeFlags = 7;
        }
    }

    return 0;
}

// Room 0x55's last table entry lies at 0x80144574, the last words of the module file.
s32 Mechanism_StateFromArgInit_80143D80(Unk80143D80 *self) {
    self->unk6 = 0;
    self->state = self->startState;
    return 0;
}

s32 Mechanism_FinishOnTriggerUpdate_80143D94(FinishOnTriggerUpdateActor *self) {
    FinishOnTriggerUpdateActor *actor = self;
    Mechanism *e;

    if (actor->state == 0) {
        e = D_800EC410_game.mechanisms + actor->watchEntry;
        if (e->state == 1) {
            actor->state = 5;
        }
    }

    return 0;
}

s32 Mechanism_TriggerLiftInit_80143DE8(Mechanism *e) {
    RoomObj *obj;

    obj = &D_800EC410_game.roomObjs[e->roomObj];
    e->state = 0;
    e->unk6 = 0;
    e->unk10 = obj->x;
    e->unk12 = obj->y;
    e->unk14 = obj->z;
    e->unk16 = -1;
    obj->baseY = obj->y;
    return 0;
}

// The loop is started as SE 0xC1 but stopped as SE 0xBF.
s32 Mechanism_TriggerLiftUpdate_80143E54(Mechanism *e) {
    RoomObj *obj;
    s16 mode;

    obj = &D_800EC410_game.roomObjs[e->roomObj];
    mode = e->state;
    switch (mode) {
    case 0:
        break;
    case 1:
        obj->y -= e->unkC;
        if (obj->y < obj->baseY + e->unkA) {
            obj->y = obj->baseY + e->unkA;

            if (e->unk16 >= 0) {
                Sound_PlaySEAt_80087AF8(0xC1, obj);
                Sound_StopSE_80088144(0xBF, e->unk16);
                e->unk16 = -1;
            }
        } else if (e->unk16 < 0) {
            e->unk16 = Sound_PlayLooped_800879B8(0, 0xC1);
        }

        if (obj->model >= 0) {
            D_800B4E24_roomModels[obj->model].posY = obj->y;
        }

        if (e->unk8 >= 0) {
            Mechanism_CarryLinked_80094C4C(e->unk8, obj, &e->unk10);
        }
        break;
    case 2:
        obj->y += e->unkE;
        if (obj->baseY < obj->y) {
            obj->y = obj->baseY;

            if (e->unk16 >= 0) {
                Sound_PlaySEAt_80087AF8(0xC1, obj);
                Sound_StopSE_80088144(0xBF, e->unk16);
                e->unk16 = -1;
            }
        } else if (e->unk16 < 0) {
            e->unk16 = Sound_PlayLooped_800879B8(0, 0xC1);
        }

        if (obj->model >= 0) {
            D_800B4E24_roomModels[obj->model].posY = obj->y;
        }

        if (e->unk8 >= 0) {
            Mechanism_CarryLinked_80094C4C(e->unk8, obj, &e->unk10);
        }
        break;
    }

    return 0;
}
