#ifndef ROOMOBJ_H
#define ROOMOBJ_H

// The room's mechanism data, pointed to by the Game block (include/game.h) and set
// by Room_Enter_80031B80 from the room file. Evidence: docs/room-objects.md.

// A room object: one collision box (lift, door, platform, switch, camera area...)
// in D_800EC410_game.roomObjs[roomObjCount], 0x38 bytes each (Collision_PushOut_800734B0 steps
// `i * 56`, several stage overlays `idx * 0x38`). RoomObjs_Update_80088B98 runs
// D_800B3404_roomObjHandlers[kind & 0xFF](obj, i) on each one every frame, and the collision
// queries (Collision_QuerySurface_80078CFC, Collision_FindObjUnder_80079328, Collision_PushOut_800734B0) test them by `shape`.
// Fields 0x0C, 0x1C, 0x22 and 0x2A-0x36 are per-kind scratch; the kind x offset table is in docs/room-objects.md.
typedef struct RoomObj {
    s16 x;                  // 0x00 position: the box spans x +- sizeX, z +- sizeZ,
    s16 y;                  // 0x02 y - sizeY .. y (Collision_FindObjUnder_80079328)
    s16 z;                  // 0x04
    s16 sizeX;              // 0x06 half-width (radius for round shapes)
    s16 sizeY;              // 0x08 height
    s16 sizeZ;              // 0x0A half-depth
    s16 phase;              // 0x0C per kind (RoomObj_ResetToBase zeroes it):
                            //   2: frame within the current path segment, counts 0 .. node.unkC*2, then back to 0
                            //   3-5: orbit phase in frames, wraps mod unk1C (RoomObjs_Init converts the file value: phase * unk1C / 180)
                            //   6: frame offset added to (kind bits 12-15 set: taken from) the player's angle; +1 while the rider move is 0, else 1; same Init conversion
                            //   8/12/14: start step, copied to unk32 by RoomObjs_Init
                            //   13 (bns.09C000): copied to unk32 by SpecterLand_RideInit_8013FC00
                            //   bns/062800 spin mechanisms redo the Init conversion as phase * 2 / 360
    s16 model;              // 0x0E index into D_800B4E24_roomModels (RoomModel), -1 = none
    u16 shape;              // 0x10 collision shape: bits 12-15 pick the D_800B21E8_objShapeFns test, low byte the sub-shape
    u16 kind;               // 0x12 low byte indexes D_800B3404_roomObjHandlers: 0 fall, 1 push block, 2 path lerp, 3-5 orbit, 6 turntable, 7/11 none, 8/12/14 path step, 9 area box (pushes by unk2A..2E*unk1C and feeds Room_AreaAt), 10 externally moved, 13 stage-overlay handler (0x8013FE4C, an overlay-slot address overlays share; in bns.09C000 it is SpecterLand_RideUpdate_8013FE4C, the Specter Land ride; other users unverified); bits 8-11 motion axis/mode, bits 12-15 direction
    u16 colFlags;           // 0x14 collision flags (0x8000 to Collision_ShapeFilter_80079A88, 0x2000 = not for query mode 2)
    u16 surface;            // 0x16 surface code the collision query returns (Collision_QuerySurface_80078CFC); RoomObj_SurfaceSoundId_8005BBB8 maps it to a sound
    u16 flags;                  // 0x18 low nibble mode (1 = links only, 2 = running, 3 = off), bit 8 link latch, bit 15 collision off (skipped by the collision/floor queries, areaMask 0 at room start; doors set it while they move, hidden boxes keep it)
    s16 radius;             // 0x1A orbit radius (kinds 3-5, RoomObjKind03_Orbit_800896D0); no other user found
    s16 unk1C;              // 0x1C per kind:
                            //   0: fall speed, +8 per frame, 0 on landing; the 'M'/'T'/'S' links set it to 0x20
                            //   1: fall speed, +0x10 per frame, 0 on landing, 0x20 while pushed
                            //   3-5: orbit period in frames (RoomObjs_Init doubles the file value)
                            //   6: turn period in frames (same Init conversion)
                            //   9: push multiplier: the move is (unk2A, unk2C, unk2E) * unk1C; Room_AreaAt_80079858 copies it out
                            //   'Z' link (any kind, mode 2): a pulsing speed, on/off timed, ramped up and down for sub-kind 0x300 (0x300 is also the sub-kind kind 9 adds to the move vector)
                            //   mechanisms: TiltPanel_Update looping-SE handle (-1 = none), bns/03E000 Fan push strength, bns/062800 SpinRamp/SpinStart/SpinOnFlag set 2, bns/04B800 HitBreak adds 1
    s16 contact;            // 0x1E -1 each frame (Collision_Update_800724DC), else the query code of what touched it (Collision_QuerySurface_80078CFC)
    u16 areaMask;           // 0x20 OR of the area bits under the footprint corners (RoomObj_AreaMask_80088ACC)
    s16 unk22;              // 0x22 per kind:
                            //   2: target path node (index into Game.pathNodes), <0 = stopped
                            //   3-5: the room object the orbit circles, <0 = circles its own position
                            //   8/12/14: current path node, advanced to node.unkE every frame, <0 = stopped
                            //   13 (bns.09C000): current path node of the ride (SpecterLand_RideUpdate / RideStep)
    s16 baseX;              // 0x24 reference position: the rest position mechanisms move relative to and RoomObj_ResetToBase restores; kind 2 the current segment's start, kind 10 last frame's position, kind 14 moved with the object (&baseX to Player_SetSegment in playerMode 6)
    s16 baseY;              // 0x26
    s16 baseZ;              // 0x28
    s16 unk2A;              // 0x2A x/y/z triple with unk2C/unk2E, per kind:
                            //   2, 3-5 with shape 0x3000: spin period per axis in frames, sign = direction; only the first non-zero of 2C, 2A, 2E is used (RoomObj_StepSpin / SpinModel / RotateRiderPos); RoomObjs_Init doubles them for kinds 2 and 3 only
                            //   9: push direction, times unk1C; Room_AreaAt_80079858 copies it out times 0x1000
                            //   10: facing copied to the player's dir.vx/vy/vz while he stands on it (if any is non-zero)
                            //   12/14 with model type 3: per-axis divisor in the model scale (node.unk6/8/A << 12) / unk2A/2C/2E
                            //   Zako_PlaceRoomObjAtRidePoint_80051760 writes (cos, 0, sin) here and moves x/y/z itself
                            //   mechanisms: bns/062800 SpinRamp/SpinStart/SpinOnFlag/SlidePair, bns/082800 SpinEase, bns/04B800 SpinBar rewrite the spin periods
    s16 unk2C;              // 0x2C
    s16 unk2E;              // 0x2E
    s16 link;               // 0x30 first node in D_800EC410_game.links (RoomObj_RunLinks_8008B8D8), -1 = none
    s16 unk32;              // 0x32 per kind (RoomObj_ResetToBase zeroes it):
                            //   0: shake frames; while >0 it counts down and moves y +-32 alternately; set by the links ('M' node.unk4, 'S' node.unk6, 'T' 0)
                            //   1: Collision_PushOut stores the touching mover's node (shape+0x28, Collision_PushOut_800734B0 in collision.c), Collision_GatherNearby sets -1; the block follows the player only while >= 0
                            //   2, 8/12/14: path step counter, +1 per frame, 0 at a node with unkC <= 0; 8/12/14 start at phase (RoomObjs_Init); the 'M'/'T' links stop kinds 2/8/12 (not 14) when it is 0
                            //   5: second orbit phase, wraps mod unk34 (RoomObjs_Init: phase / 5); applied (to y only) only for axis 0x100 (kind bits 8-11), else stepped but unused
                            //   13 (bns.09C000): ride node counter, compared with marker values by the ride mechanisms
                            //   'Z' link (any kind): frames in the current on/off phase
                            //   mechanisms: sizeX backup (GrowBox_Init, TiltPanel_Init, BNS grow/sink/tilt inits); others compare it with step values
    s16 unk34;              // 0x34 per kind:
                            //   0: set to 1 when triggered (by the links, with the shake countdown), cleared on landing; 'M' puts a mode-2 object the player stands on back to mode 1 when it is 0
                            //   1: last frame's x move (push or slide); the block keeps sliding by it when not pushed and the ground ahead is lower
                            //   5: second orbit period (RoomObjs_Init: unk1C / 5)
                            //   13 (bns.09C000): zeroed by SpecterLand_RideInit_8013FC00; read by SpecterLand_RideCamFollow_8013D000 through the &unk32 pointer SpecterLand_RideGetNode returns
                            //   'Z' link (any kind): 0 = off phase, 1 = on phase
                            //   mechanisms: sizeY backup
    s16 unk36;              // 0x36 per kind:
                            //   1: last frame's z move (push or slide)
                            //   2, 3-5 with shape 0x3000: spin phase in frames, wraps mod the active unk2A/2C/2E (RoomObj_StepSpin); RoomObjs_Init zeroes it for kinds 2 and 3
                            //   13 (bns.09C000): ride mode: 0 ride, 1 falling (RideFall; ends in Game_Transition 0xA, the death exit reason 10 that costs a life, docs/game-modes.md), 2 fall step, 3 stopped, 4 runs without carrying the player (RideRunEmpty); SpecterLand_RideInit zeroes it
                            //   mechanisms: sizeZ backup; bns/062800 SpinRamp/SpinStart/SpinOnFlag (and SpinRamp's init) set it to 0
} RoomObj;

// A path node, D_800EC410_game.pathNodes[i] (a room-file section, set by Room_Enter_80031B80): the points room objects
// with a path kind move along (RoomObjKind08_PathStep_80089E4C / RoomObjKind02_PathLerp_800893A4 in src/game/rooms/room_obj.c).
typedef struct PathNode {
    s16 x;                  // 0x00 node position x
    s16 y;                  // 0x02 node position y
    s16 z;                  // 0x04 node position z
    s16 unk6;               // 0x06
    s16 unk8;               // 0x08
    s16 unkA;               // 0x0A
    s16 duration;           // 0x0C segment length in units of 2 frames: kind 2 lerps toward this node over duration * 2 frames; a node reached with duration <= 0 is passed at once (base set to it, target = its next)
    s16 next;               // 0x0E index of the next path node
} PathNode;

// A link node, D_800EC410_game.links[i] (a room-file section, set by Room_Enter_80031B80), chained by next.
typedef struct LinkNode {
    s16 type;               // 0x00 link node type: 3 = trigger letter (RoomObj_LinkTrigger), 5 = path switch
    s16 letter;             // 0x02 letter code: RoomObj_LinkTrigger_8008BA60 switches on 'A' (no-op), 'M', 'T', 'C', 'S', 'Z'; type 5 tests 'P' (0x50)
    s16 unk4;               // 0x04
    s16 unk6;               // 0x06
    u16 unk8;               // 0x08
    u16 unkA;               // 0x0A
    s16 unkC;               // 0x0C file data: no code reads it, in retail or the 1999 prototype
    s16 next;               // 0x0E index of the next link node, < 0 = end of chain
} LinkNode;

// A mechanism entry: D_800EC410_game.mechanisms, 0x18 bytes each (Mechanism_SaveState_8005B150 copies
// one as a 12-halfword struct). The entries come in groups (MechanismGroup); group i
// belongs to handler i of the room's table D_800AF948_mechanismTables[room], and Mechanisms_StartRoom_8005B558
// (room start) / Mechanisms_UpdateRoom_8005B6AC (each non-exit frame of Game_InGame) call that handler with each entry of
// the group. So the mechanism handlers in main and in the stage overlays take a
// Mechanism *. Mechanism_Trigger_8008FD10(idx, from) triggers entry idx. Fields 0x06-0x16 are per type.
typedef struct Mechanism {
    s16 type;               // 0x00 mechanism type (the switch in Mechanism_Trigger_8008FD10)
    s16 state;                  // 0x02 state machine value, 0-5 in the shared code (Mechanism_Signal / Mechanism_Trigger advance it); Mechanism_GetState returns it and Mechanism_SaveState derives the saved value from it
    s16 roomObj;            // 0x04 index into D_800EC410_game.roomObjs
    s16 unk6;                   // 0x06 the handler's running counter (a timer or a motion offset), zeroed on state changes (~70 sites); Mechanism_Signal cmd 2 loads it from unkA, cmd 14 zeroes it
    s16 unk8;                   // 0x08 per type: a direction 0-7 (doors, ReflectWall), a sub-type (type 2), or a loaded save value (type 0x22 = save flag unk12, type 0x32 = progress byte unkA)
    s16 unkA;                   // 0x0A per type: a threshold (CaughtTrigger, CamOnCount), the timer reload for Mechanism_Signal cmd 2, a save progress index (type 0x32); Mechanism_SaveState keeps the saved state here for most stateful types
    s16 unkC;                   // 0x0C per type: usually the entry this one triggers (Mechanism_Signal cmd 1, types 5/27, TouchSwitch, FloorSwitch, CaughtTrigger), elsewhere a count
    s16 unkE;                   // 0x0E per type: a trigger target or chained entry (Mechanism_EnableChain), the door trigger area (with unk10), set by Mechanism_Signal cmd 6
    s16 unk10;                  // 0x10 per type: a trigger target or chained entry, the door trigger area (with unkE), a mesh index (TouchSwitch), set by Mechanism_Signal cmd 5
    s16 unk12;                  // 0x12 per type: a chained entry (Mechanism_EnableChain), a save flag index (type 0x22)
    s16 unk14;                  // 0x14 per type; Mechanism_SaveState keeps the saved state here for types 10, 39, 41, 42, 45-48
    s16 unk16;              // 0x16 per-type slot (was `count`): the count other entries read (CountDisplay, TriggerOnCount and
                            //      CountMove thresholds, CountRise weights), but also a looped-SE handle, a z position, an entry
                            //      index or, in per-type views, a tilt angle / x step. Runtime values by handler: 2..20 (CaughtTrigger),
                            //      20..70 step 5 (PathMover), -1, -40, 64, 0xAB34 (runtime evidence/exp-spawnentry-slot16.json.gz)
} Mechanism;

// A Mechanism (above) with its per-type slots 0x08-0x16 as one array: the handlers that index those slots with a
// variable (a list of spawn entries, models or meshes) read their entry through this; the slots are Mechanism's
// unk8 .. unk16.
typedef struct MechanismList {
    s16 type;               // 0x00 Mechanism.type
    s16 state;              // 0x02 Mechanism.state
    s16 roomObj;            // 0x04 Mechanism.roomObj
    s16 unk6;               // 0x06 Mechanism.unk6
    s16 list[8];            // 0x08 Mechanism.unk8 .. unk16, indexed
} MechanismList;

// D_800EC410_game.mechanismGroups[mechanismGroupCount]: 8 bytes each (Mechanisms_SaveRoomStates_8005AE18, Mechanisms_LoadSaveProgress_8005B338, Mechanisms_StartRoom_8005B558).
typedef struct MechanismGroup {
    s16 count;              // 0x00 entries in the group
    s16 unk2;               // 0x02 cleared by Mechanisms_StartRoom_8005B558
    s16 first;              // 0x04 index of the first entry in mechanisms
    s16 unk6;               // 0x06 file data: no code reads it, in retail or the 1999 prototype
} MechanismGroup;

// One handler of a room's mechanism table (D_800AF948_mechanismTables[room], ends at init = 0): the main EXE's own table
// in mechanism_save.c, the stage overlays' at the end of their files.
typedef struct MechanismHandler {
    s32 (*init)(Mechanism *);           // run at room start for each entry of the group
    s32 (*update)(Mechanism *);         // run every frame for each entry of the group
    MechanismGroup *grp;                // the group, set at room start (0 = run once with no entry)
} MechanismHandler;

// A message object's model (0x70 bytes): the object header shared with the player and the RC Car
// (include/rccar.h). MessageObjs.models[0] = D_800BBD14_messageModel (room section 16, types 0/1),
// models[1] = D_800BBD84_messageModel2 (room section 17, type 2).
typedef struct MessageObjModel {
    s32 model;              // 0x00 model header
    u8 pad04[0x10];         // 0x04 same bytes as the model slots SkinnedModel.bones/colours/prims/verts
                            //      (Model_Bind_80015AE0, Model_DrawWithClut_80017DB4 get this object as its model)
    MATRIX *boneMats;           // 0x14 per-bone matrices (Matrix_FromDirXZ_80014824 writes the facing into it)
    s32 animData;           // 0x18 animation data (MessageObj_BindModel_8007169C)
    u8 pad1C[8];            // 0x1C the shared object layout's SkinnedModel slot (rootTrans); no access in retail or the
                            //      1999 prototype
    s32 posX;               // 0x24 position (Shadow_Draw_8001F624 takes &posX)
    s32 posY;               // 0x28
    s32 posZ;               // 0x2C
    u8 pad30[0x2C];         // 0x30 the shared object layout's CollisionShape slots (moveX .. floorObj); no access in
                            //      retail or the 1999 prototype
    s16 animFrame;          // 0x5C
    u8 pad5E[0x12];         // 0x5E the shared object layout's SkinnedModel slot (animId); no access in retail or the
                            //      1999 prototype
} MessageObjModel;

// MessageObjEntry.type 2: MessageObj_Activate_80071814 drops three item-1 pickups (cookies, Item_Collect_80078A78
// -> Player_AddCookies) and can be hit again after a 90-frame cooldown. The game's help text calls it a
// "cookie jar" to hit "as many times as you need" (PAL .bin 0x2C2E76 / 0x2C2E86). Types 0/1 open a message.
#define MSGOBJ_COOKIE_JAR 2

// One message object (0x18 bytes), added by MessageObj_Add_8007174C for the mechanism MessageObj_Init_80091140.
typedef struct MessageObjEntry {
    s16 type;               // 0x00 0/1 message (1 is drawn with flag 0x40), 2 cookie jar (MSGOBJ_COOKIE_JAR: drops three cookies)
    s16 angle;              // 0x02 facing
    SVECTOR pos;            // 0x04 position; pos.pad is the type-2 drop cooldown (90 frames, counted down by MessageObj_DrawAll_80071A58)
    SVECTOR dir;                // 0x0C facing direction (sin(angle), 0, cos(angle)): a unit vector, length 0x1000, in all 74 message objects of the room library (runtime evidence/exp-roommodel-rot-and-msgobj-dir.json.gz)
    u16 timer;              // 0x14 animation frame
    u16 state;              // 0x16 1 = activated (MessageObj_Activate_80071814), back to 0 when the animation ends
} MessageObjEntry;

// D_800BBD10_messageObjs: the message objects of the room (0x14C bytes; D_800BBE60_collisionNodes
// follows at +0x150). MessageObj_ClearAll_80071600 empties it on Room_Enter, MessageObj_DrawAll_80071A58
// animates and draws it every frame. Aliases kept as they are: D_800BBD14_messageModel = models[0],
// D_800BBD84_messageModel2 = models[1], D_800BBDF4_messageEntries = entries, D_800BBE59_messageReadState = readState.
typedef struct MessageObjs {
    s32 count;              // 0x000 entries in use (max 4, else exit(1))
    MessageObjModel models[2]; // 0x004
    MessageObjEntry entries[4]; // 0x0E4
    s32 text;               // 0x144 0x800-byte text buffer (Mem_Smalloc_8008C17C), freed by MessageObj_FreeText_80071614
    u8 unk148;              // 0x148 no store by name; MessageObj_DrawAll_80071A58's word test ((word & 0xFFFF00) == 0x10100) masks this byte out
    u8 readState;           // 0x149 0 idle, 1 text loading, 2 text shown (MessageObj_IsReadDone_8007165C)
    u8 textLoaded;          // 0x14A the CD read's done flag (Cd_Queue_80012360's last argument in MessageObj_Activate_80071814)
    u8 unk14B;              // 0x14B read only inside MessageObj_DrawAll_80071A58's word test ((word & 0xFFFF00) ==
                            //      0x10100), which masks it out
} MessageObjs;

// defined elsewhere; declared here for the prototypes below
struct HazardArea;
struct HazardBoxMech;
struct HazardSphereMech;
struct ModelSection;

extern void Obj_PlaySE_80055424(void *object, s32 se);

// src/game/mechanisms/bouncer.c
extern s32 Bouncer_Init_800939FC(Mechanism *e);
extern s32 Bouncer_Update_80093A6C(Mechanism *e);
extern s32 PushBox_Init_80093820(Mechanism *o);
extern s32 PushBox_Update_80093868(Mechanism *o);
extern s32 ReflectWall_Init_80093F54(Mechanism *e);
extern s32 ReflectWall_Update_80093FE4(Mechanism *ent);

// src/game/mechanisms/mechanism.c
extern s32 MessageObj_Init_80091140(Mechanism *e);
extern s32 MessageObj_Update_80091258(Mechanism *e);
extern s32 Mechanism_FallToGround_80091678(RoomObj *obj, Mechanism *entry);
extern s32 Mechanism_HazardBox_80091E04(s16 dirMode, struct HazardArea *box, s16 radius);
extern s32 TiltPanel_UpdateBox_80092404(Mechanism *a, RoomObj *t);
#ifndef DECLARES_Math_PointToLineXZ_800934D8
extern s32 Math_PointToLineXZ_800934D8(Vec2s *a, Vec2s *b, s16 ang, s32 *out);
#endif
extern s32 RoomModel_RotateByDir_80091CE4(s16 dir, s16 idx, s16 angle);
extern int Mechanism_EmptyInit_80090F90(void);
extern int Mechanism_EmptyUpdate_80090F98(void);
extern int Mechanism_EmptyUpdate_800917DC(void);
extern int Pendulum_Init_80092B48(Mechanism *task);
extern s32 Breakable_Init_80091438(Mechanism *e);
extern s32 Breakable_Update_800914CC(MechanismList *e);
extern s32 CamOnCount_Init_80093030(Mechanism *e);
extern s32 CamOnCount_Update_8009309C(Mechanism *e);
extern s32 CamOnTrigger_Init_80093184(Mechanism *e);
extern s32 CamOnTrigger_Update_800931F0(Mechanism *e);
extern s32 CountDisplay_Update_80092F54(Mechanism *self);
extern s32 GrowBox_Init_80091950(Mechanism *e);
extern s32 GrowBox_Update_800919DC(Mechanism *e);
extern s32 HazardBox_Update_80091DD8(struct HazardBoxMech *e);
extern s32 HazardSphere_Update_800936D0(struct HazardSphereMech *t);
extern s32 Mechanism_DefaultInit_80090FA0(void *entry);
extern s32 Mechanism_HideIfUnk8ZeroInit_80091768(Mechanism *e);
extern s32 Mechanism_MoveStepsInit_800917E4(Mechanism *e);
extern s32 Mechanism_MoveStepsUpdate_8009184C(Mechanism *e);
extern s32 Mechanism_VehiclePlaceInit_80090FEC(Mechanism *e);
extern s32 Mechanism_VehiclePlaceUpdate_80091060(Mechanism *e);
extern s32 Pendulum_Update_80092BEC(Mechanism *p);
extern s32 TiltPanel_Init_80092090(Mechanism *panel);
extern s32 TiltPanel_Update_8009218C(Mechanism *panel);

// src/game/mechanisms/mechanism_save.c
#ifndef DECLARES_Mechanism_GetInfo_8005B7DC
extern s32 Mechanism_GetInfo_8005B7DC(s16 idx, Mechanism *out);
#endif
// Mechanism_Signal_8005B8A0's `cmd`: code-proof from the switch (mechanism_save.c) and the senders, one effect per name;
// in the game, called directly by the test script (experiments/runtime/verify/2026-11-08-constants-round17/M1-signal-direct.json),
// cmd 1 ran Mechanism_Trigger_8008FD10 with state 0 -> 1 (room 0x55 entry 1); on type 0x2B (room 0x29 entry 11) it set
// state 4 -> 5 and played SE 0xB0 (Sound_PlaySEAt_80087AF8) with no Mechanism_Trigger_8008FD10 call; and
// cmd 2 called Camera_Shake_80048A20 and Zako_TriggerGenerator_80052D0C (rooms 0x29 and 0x33).
// Commands 0 (an empty case) and 10 (no case) have no effect; 3, 13, 15 and 14 stay numbers: 3 is the same case as 4, and 12/13/15
// are one case too (state 4 -> 5) with one sender each (13 seen sent every 2 VSyncs, 30 times in 60, by the Type71 handler in room 0x1B, exp-r17-sig-1b).
// 12 was named in round 29 from its one sender, seen in the game (below).
#define MECHANISM_SIGNAL_TRIGGER 1      // state 0 -> 1, trigger entry unkC, collision off, SE 0x75, bind mesh unk10 (type 0x2B: state 4 -> 5); sent by Monkey_EnterNode_80040DB0 at a node with flag 0x20000
#define MECHANISM_SIGNAL_SHAKE 2        // state 0 -> 1, timer unk6 = unkA, Camera_Shake_80048A20, Zako_TriggerGenerator_80052D0C; sent by Monkey_EnterNode_80040DB0 at a node with flag 0x40000
#define MECHANISM_SIGNAL_ADVANCE 4      // state 4 -> 5 or 1 -> 2; sent when the type 0x20 segments are all gone (dark_ruins)
#define MECHANISM_SIGNAL_SET_UNK10 5    // Mechanism.unk10 = 1; sent by ZakoAI_Type1E_SignalDefeat_80140F5C
#define MECHANISM_SIGNAL_SET_UNKE 6     // Mechanism.unkE = 1; sent by ZakoAI_Type39_SignalFightEnd_8013E7A0
#define MECHANISM_SIGNAL_EVENT_CAM 7    // state = 1, event camera 0 and the game frozen; sent with MECHANISM_SIGNAL_ADVANCE (dark_ruins)
#define MECHANISM_SIGNAL_SET_STATE_1 8  // state = 1; sent by ZakoAI_Type3C_SignalDefeat_8013E134
#define MECHANISM_SIGNAL_SET_STATE 9    // state = arg + 1; sent for each floor section by the room 0x56 boss
#define MECHANISM_SIGNAL_START 11       // state 0 -> 1; sent by ZakoAI_Type56_SignalDefeated_8013E864
// Round 29, exp-r29-z2c-sig12 (room 0x1C, the Dexter's Island column, zako slot 2: Spike placed at it + (180, 100, 0) at
// load and, from VSync 20 every 30 VSyncs, re-placed at its attach point 0 + (180, 100, 0) facing it, the Stun Club put in
// his hand by a RAM write and swung with the right stick up for 4 VSyncs; cookies held at 5; camera held at it +
// (900, -600, 0) while it was in 3 and 8-10; an exec watch on Mechanism_Signal_8005B8A0 and entry 2 recorded): the
// column's life went 12 -> 8 -> 4 -> 0 (188, 488, 548), and in ZAKO_T2C_STATE_RISE_AWAY the watch logged one call, at
// 823, with cmd 12, idx 2, arg 0 and ra 0x8013F76C (in ZakoAI_Type2C_Update_8013F2CC); from the next row the column read
// y -7938 and entry 2 (a Mechanism_RiseUpdate_80142164 entry, type 39) read 5 instead of 4, its unk6 rising by 32
// every second VSync to 1728, then 1 from 932 to the end (1304).
#define MECHANISM_SIGNAL_COLUMN_GONE 12 // state 4 -> 5 (the case shared with 13 and 15, from the code); seen sent once, by the
                                        // column (ZakoAI_Type2C_Update_8013F2CC) as it rose away; from the code it is sent
                                        // with Zako_Kill_80051EB8 once the column is more than 3,120 above its home (its slot still
                                        // read 10 to the record's end)

// Mechanism.state per handler, round 25 (records experiments/runtime/evidence/exp-r25-mech-*: one row per VSync, the
// game updates every second VSync; cookies held at 5, no pad input; the handler tables read from RAM). Values of other
// handlers stay numbers.
// FloorSwitch_Init_80090684 / FloorSwitch_Update_80090740 (main EXE). exp-r25-mech-0e (room 0x0E): Spike placed 100
// above entry 7's room object at VSync 10, above a falling floor (entry 13) at 150, above entry 10's at 450 (while the
// room was restarting after his fall, so nothing was seen there) and above entry 8's at 800.
#define FLOORSWITCH_UP 0                // at load; entry 7 again at 153, 3 VSyncs after Spike was placed elsewhere
#define FLOORSWITCH_PRESSED 1           // entry 7 from 27 (Spike on it from his landing), entry 8 from 814; the code
                                        // triggers entry unkC and swaps the mesh on each change
// Mechanism_FallingFloorUpdate_80140D4C (Dark Ruins, bns.03E000) and Mechanism_FallingFloorUpdate_80140730 (Monkey Hot
// Springs, bns.056000, the ice bridge of room 0x21). exp-r25-mech-0e: Spike placed 100 above Dark Ruins entry 13's
// room object at VSync 150; exp-r25-mech-21: placed above entry 4's at VSync 10 (he landed on entry 5's) and above
// entry 10's at 300. Ticks: Dark Ruins entry 13, then Monkey Hot Springs entry 5.
// Round 26 (exp-r26-mech-0e-sink, room 0x0E, one record row per VSync): Spike placed 100 above entry 10's room object
// at VSync 10 (a Dark Ruins floor with unk10 1, the kind that sinks into water, code), cookies held at 5, no pad input;
// screenshots every 6 VSyncs (camera not held; they show the room, not the floor). Entry 10: 1 at 25-46 (Spike on it
// from 23), 2 at 47-77 (its y from -1792 to -532), 3 from 78 to the end (602) with its y -512 throughout and its room
// object flags 0x1 (not 0x8001 as entry 13's in round 25: no collision-off, code); Spike in the water from 75 (player
// state 0x46) with the oxygen meter on the HUD from screenshot 84. The same values as the floors that vanish.
#define FALLINGFLOOR_WAIT 0             // at load; entry 5 again from 359, the VSync Spike, falling with entry 10, was
                                        // 6,678 from it (past its unkE, 6606: the code's re-arm distance)
#define FALLINGFLOOR_STOOD_ON 1         // 164-185 and 54-59, Spike on it (its unk8 + 1 game updates, from the code)
#define FALLINGFLOOR_FALL 2             // 186-203 (its y from -2432 to -2000, y grows downward) and 60-96 (a gap in the ice
                                        // bridge and a block below it in the screenshots at 78 and 90)
#define FALLINGFLOOR_GONE 3             // from 204 (collision off, flags 0x8001, y back to its base; Spike fell and the room
                                        // restarted after 372) and 97-358
// Round 27: the type-1 entries (the ones that move when an actor is in their unkE/unk10 area, code) of three door pairs,
// SwingDoor_Init_8008E6A0 / _Update_8008E9EC, RiseOnActor_Init_8008F040 / _Update_8008F19C and SlideDoor_Init_8008F800
// / _Update_8008F9B4 (main EXE; all three use the same numbers, from the code). One record row per VSync, cookies held at
// 5, no pad input, screenshots every 10 VSyncs (camera not held). In each record Spike was placed inside the entries'
// area at VSync 10 of the run (between record rows 12 and 13) and outside it at VSync 400 (between rows 402 and 403):
//  - exp-r27-door44, room 0x44, SlideDoor entries 2 and 3: placed at (0, -4096, -7300), then (0, -4096, -6144) (where
//    the scene has him); unk6 (how far it has slid, code) 0 -> 512 -> 0.
//  - exp-r27-rise31, room 0x31, RiseOnActor entry 11: placed at (1100, -3584, 7424), then (1792, -3584, 7424) (where the
//    scene has him); its room object's y -3584 -> -4096 -> -3584 (y grows downward). Entry 10 (type 1, Spike never in
//    its area) stayed 3, entry 9 (type 101) stayed 4. Screenshots: a grey band across the top of the picture at 412, a
//    wooden block filling most of it at 432 and 442; the earlier ones do not show it.
//  - exp-r27-swing3f, room 0x3F, SwingDoor entries 1 and 2: placed at (0, -4096, 5000), then (0, -3072, 2048) (where the
//    scene has him); unk6 (the swing angle, code) 0 -> 1056 -> 0, the room objects' flags 0x8001 while moving and 0x1
//    otherwise. The screenshots do not show the doors.
// Ticks below: SlideDoor and RiseOnActor (the same in both), then SwingDoor. From the code, a type-101 entry also
// passes through 5 and 2 when Mechanism_Trigger_8008FD10 moves it (5 toward its moved end, 2 back), so the shared case
// labels keep these meanings; round 28 saw one do so (below).
#define DOOR_MOVED 0                    // 47-402 and 85-402: held at the moved end (unk6 512, y -4096, unk6 1056) while
                                        // Spike stayed in the area
#define DOOR_RETURNING 2                // 403-436 and 403-469: from the first row after Spike was placed outside, back to
                                        // the start
#define DOOR_AT_REST 3                  // at load, until Spike was placed in the area, and again from 437 / 470 to the end (702)
#define DOOR_MOVING 5                   // 13-46 and 13-84: from the first row after Spike was placed in the area, unk6 0 -> 512
                                        // (y -3584 -> -4096) and 0 -> 1024 (1056 on the first row of 0)
// Round 28: the other types' resting states, seen on a type-101 entry (exp-r28-door0e: room 0x0E, RiseOnActor entry 1,
// whose unkC-linked floor switch is entry 7; one record row per VSync, rows 3-622 (the run stopped there on a
// controller timeout); Spike placed 100 above the switch's room object at VSync 10 and 400 to its side (+x) at VSync
// 300; cookies held at 5, no pad input, screenshots every 10 VSyncs, camera not held). Entry 1: 4 at load to 26; 5 from
// 27 (the row the switch read 1) to 95, its room object's y from -2048 to -3072 (reached at 94) and unk6 0 -> 1024; 1
// 96-302; 2 from 303 (the row the switch read 0 again) to 368, y back to -2048 (reached at 367); 4 from 369 to the end.
// Entry 2 (type 101, its switch never pressed) read 4 and entry 3 (type 101, 1 at load) read 1 throughout. From the code
// Mechanism_Trigger_8008FD10 (a switch or other entry naming it) moves them on, and so can Mechanism_Signal_8005B8A0's
// commands 3 / 4 (4 -> 5, 1 -> 2) and 12 / 13 / 15 (4 -> 5); only the switch was seen doing so.
#define DOOR_WAIT_AT_REST 4             // at the start position until triggered (entry 1 at y -2048, rows 3-26 and 369-622;
                                        // a doorway shut by a stone door in the screenshot at 402)
#define DOOR_WAIT_MOVED 1               // at the moved end until triggered again (entry 1 at y -3072, unk6 1024, 96-302; an
                                        // open doorway in the screenshot at 152, and a stone door part way down it at 342,
                                        // in DOOR_RETURNING)
// Bouncer_Update_80093A6C's Mechanism.state, round 29; cookies held at 5, no pad input, the handler's entries read from
// RAM. exp-r29-bounce32 (room 0x32, entry 0: unkC 0, unk12 1): Spike placed 100 above its room object at VSync 10.
// exp-r29-bounce19 (room 0x19, entries 0-3: unkC 1, unk12 0): Spike placed 100 above entry 0's room object at VSync 10
// and on the floor beside it at (-1990, -2048, 5888) at VSync 250. 2 (the side bump of an entry with unkC and unk12 both
// 0 or less, from the code) stays a number: no saved scene has such an entry.
#define BOUNCER_IDLE 0                  // at load in both; between bounces for 2 VSyncs each time (bounce32 130-131,
                                        // 236-237, 342-343; bounce19 entry 0 153-154, 283-284, 413-414)
#define BOUNCER_LANDED 1                // unkC 0: from 27, two rows after Spike's floor became its room object (25); 27-129,
                                        // 132-235, 238-341 (103, 104, 104 VSyncs), 344 to the end (402); Spike's y from
                                        // -1536 up to -2587, -2575 and -2585 in the first three (y grows downward)
#define BOUNCER_TOUCHED 3               // unkC 1: entry 0 from 25, two rows after Spike's floor became its room object (23),
                                        // 25-152 and 155-282 (128 each): he was thrown up from 26 and 156 (player state
                                        // 0x2C, his y from -3072 up to -3837 and -3836, y grows downward) and stood on it
                                        // 83-155; and from 285 with him on the ground beside it, no floor object (285-412,
                                        // 415 to the end, 502): from 286 his player state read 6 and, with no input, his x
                                        // went from -1983 to -1090 at 317 and back to -1983 by 349 (again 417-479; from
                                        // the code Player_SetPush_80066F4C); entry 2 from 317, his x then -1090 (317-444,
                                        // 447-502)
// Mechanism_ProximityRiseUpdate_801423F8's Mechanism.state (Dexter's Island, bns.06B800), round 30
// (exp-r30-prox1b): room 0x1B, entry 0 (room object 9 at (0, -2560, 2048), size (512, 1024, 64), 0 at load), the
// handler's entries read from RAM; Spike placed at (0, -2700, 1700) at VSync 20, (0, -2700, -1000) at 300, (0, -2700,
// 1700) at 600 and (0, -2700, 3500) at 900; cookies held at 5, no pad input, camera not held (the screenshots do not
// show it clearly). One record row per VSync, 3-1202. y grows downward; unk6 counts the rise, 64 each second VSync.
#define PROXIMITYRISE_WAIT 0            // y -2560: 3-23 and 337-603 (Spike at z -1000 from 303)
#define PROXIMITYRISE_RISING 1          // 24-57 and 604-637 (34 each), from the row after Spike was first at z 1700: y
                                        // -2560 -> -3584, unk6 0 -> 1024
#define PROXIMITYRISE_RAISED 2          // 58-302 and 638-903 at y -3584, while Spike stayed at z 1700
#define PROXIMITYRISE_LOWERING 3        // 303-336 and 904-936 (Spike first at z -1000 on 303, at z 3500 on 903): y -3584 ->
                                        // -2560; then
                                        // PROXIMITYRISE_WAIT with him at z -1000, PROXIMITYRISE_PASSED with him at z 3500
                                        // (from the code: whether his z is past its room object's z, 2048)
#define PROXIMITYRISE_PASSED 4          // 937-938 at y -2560, Spike at z 3500
#define PROXIMITYRISE_RISING_AGAIN 5    // 939-970: y -2560 -> -3584 as in PROXIMITYRISE_RISING, then
                                        // PROXIMITYRISE_RAISED_FINAL. The record does not show what moved it from 4 (the
                                        // column's state and the signal calls were not recorded). From the code this
                                        // handler never sets 5; Mechanism_Signal_8005B8A0's commands 12 / 13 / 15 move the
                                        // entry they name from 4 to 5, and the only call naming entry 0 in this overlay is
                                        // type 0x71's (13, 0, 0), each update in its ZAKO_T71_STATE_DEFEATED. In the saved
                                        // scene of the same name (room-1B) exp-r17-sig-1b (loaded and run 60 VSyncs, no forced setup, an exec
                                        // watch on Mechanism_Signal_8005B8A0) saw (13, 0, 0) sent every 2 VSyncs, 30 times
                                        // in 60, from ra 0x801401C8 (in ZakoAI_Type71_Update_8013FFA8)
#define PROXIMITYRISE_RAISED_FINAL 6    // 971 to the end (1202) at y -3584 with Spike at z 3500; from the code nothing in
                                        // the handler leaves 6, and its init sets 6 when the entry's unkA is not 0
extern s32 Mechanism_Signal_8005B8A0(s32 cmd, s32 idx, s32 arg);
#ifndef DECLARES_Mechanism_GetState_8005BB7C
extern s16 Mechanism_GetState_8005BB7C(s32 idx);
#endif
extern s32 Mechanisms_ClearSavedStates_8005ADB0(void);
extern s32 Mechanisms_SaveRoomStates_8005AE18(void);
extern s32 Mechanisms_WriteSaveProgress_8005B4A0(void);
extern s32 Mechanisms_StartRoom_8005B558(void);
extern s32 Mechanisms_UpdateRoom_8005B6AC(void);
extern s32 RoomObj_SurfaceSoundId_8005BBB8(s32 surface);
extern s32 Cutscene_EndRoomFixup_8005BC30(void);

// src/game/mechanisms/message_obj.c
extern void MessageObj_BindModel_8007169C(struct ModelSection *sec);
extern void MessageObj_BindType2Model_800716F4(struct ModelSection *sec);
extern s32 MessageObj_Add_8007174C(s32 type, SVECTOR *pos, s32 angle);
extern void MessageObj_ClearAll_80071600(void);
extern void MessageObj_Activate_80071814(s32 idx, s32 msgNo);
extern void MessageObj_DrawAll_80071A58(void);

// src/game/mechanisms/step_platform.c
extern s32 Mechanism_CarryLinked_80094C4C(s16 idx, Vec3s *pos, Vec3s *prevPos);
extern s32 Mechanism_ChainRidden_80094B28(s32 idx);
extern s32 Mechanism_LinkRunInit_80094930(Mechanism *a);
extern s32 Mechanism_LinkRunUpdate_800949F8(Mechanism *a);
extern s32 Mechanism_RiddenLinkRunUpdate_8009476C(Mechanism *a);
extern s32 StepPlatform_Update_800944C0(Mechanism *a);

// src/game/mechanisms/switch.c
extern s32 Mechanism_Trigger_8008FD10(s16 idx, Mechanism *other);
extern int RoomObj_ContainsPoint_800909FC(RoomObj *bounds, int x, int y, int z);
extern s32 CaughtTrigger_Init_80090E4C(Mechanism *m);
extern s32 CaughtTrigger_Update_80090E74(Mechanism *trig);
extern s32 FloorSwitch_Init_80090684(Mechanism *e);
extern s32 FloorSwitch_Update_80090740(Mechanism *e);
extern s32 Mechanism_TouchTurnerInit_80090A88(MechanismList *e);
extern s32 Mechanism_TouchTurnerUpdate_80090ADC(MechanismList *e);
extern s32 TouchSwitch_Init_80090450(Mechanism *e);
extern s32 TouchSwitch_Update_800905E0(Mechanism *e);

// src/game/objects/target.c
extern s32 Target_Add_8007CDE8(void *target);
extern void Target_Remove_8007CE24(void *target);
#ifndef DECLARES_Target_FindAlongDir_8007CE5C
extern SVECTOR *Target_FindAlongDir_8007CE5C(VECTOR *pos, SVECTOR *ref, s32 limit);
#endif
extern void Target_Clear_8007CDC0(void);

// src/game/rooms/room_obj.c
extern s16 RoomObj_AreaMask_80088ACC(RoomObj *obj);
extern s32 RoomObjs_Init_80088750(void);
extern int RoomObj_Kind13Index_80088A84(void);
extern s32 RoomObj_QuadrantBit_80088A94(s16 x, s16 z);
extern s32 RoomObjs_Update_80088B98(void);

// src/game/mechanisms/dash_hoop.c
extern void DashHoop_Update_800987C0(void);

// src/game/mechanisms/door.c
extern s32 SwingDoor_RotateBox_8008EDDC(RoomObj *box, s16 dir, s16 mode);
extern int Mechanism_CountRiseInit_8008F548(Mechanism *task);
extern s32 Mechanism_CountRiseUpdate_8008F61C(Mechanism *entry);
extern s32 RiseOnActor_Init_8008F040(Mechanism *e);
extern s32 RiseOnActor_Update_8008F19C(Mechanism *e);
extern s32 SlideDoor_Init_8008F800(Mechanism *e);
extern s32 SlideDoor_Update_8008F9B4(Mechanism *e);
extern s32 SwingDoor_Init_8008E6A0(Mechanism *e);
extern s32 SwingDoor_Update_8008E9EC(Mechanism *e);

// Globals other files use too. One defined in C is defined in the file that owns it; the rest live in the image's disassembly.
extern s16 D_800AFB00_slideZFlag;
extern s16 D_800AFB02_barrierFlag;
extern s16 D_800AFB04_poweredRideFlag;

// RoomObj.flags (docs/room-objects.md, field 0x18). Code-proof: bit 15 takes the object out of the collision and floor
// queries (Collision_GatherNearby_800730AC, Collision_FindObjUnder_80079328 and Ground_FindFloor_8004D8E0 skip it, and
// RoomObjs_Init_80088750 gives it areaMask 0); bit 8 is set only by RoomObj_LinkTrigger_8008BA60 and cleared each
// frame by RoomObj_RunLinks_8008B8D8; the low nibble is one field, the mode, read as `flags & 0xF`.
#define ROOMOBJ_FLAG_LINK_TRIGGERED 0x100
#define ROOMOBJ_FLAG_NO_COLLISION 0x8000
#define ROOMOBJ_MODE_MASK 0xF
// RoomObj modes (flags & ROOMOBJ_MODE_MASK): RoomObjs_Update_80088B98 runs only the links in mode 1 and skips the
// object in mode 3, as Collision_FindObjUnder does.
#define ROOMOBJ_MODE_LINKS_ONLY 1
#define ROOMOBJ_MODE_OFF 3
#define ROOMOBJ_MODE_RUN 2     // runs its kind handler and links; code-proof: every mode other than 1 and 3 does (RoomObjs_Update_80088B98), and 60 sites set it when the object should act

// RoomObj.kind (low byte), code-proof: entries of the handler table D_800B3404_roomObjHandlers whose handler names the kind
// (RoomObjKind01_PushBlock_8008900C, RoomObjKind09_AreaPush_8008A590).
#define ROOMOBJ_KIND_PUSH_BLOCK 1
#define ROOMOBJ_KIND_AREA_PUSH 9

// RoomObj.shape & 0xF000, code-proof: the index (>> 12) into D_800B21E8_objShapeFns, each entry a named shape function
// (docs/room-objects.md). 0x9000 (the cylinder's handler again) stays a number.
#define ROOMOBJ_SHAPE_BOX 0x0000            // Collision_ShapeBox
#define ROOMOBJ_SHAPE_RAMP_WALL 0x1000      // Collision_ShapeRampWall
#define ROOMOBJ_SHAPE_PROFILED_BOX 0x2000   // Collision_ShapeProfiledBox
#define ROOMOBJ_SHAPE_CYLINDER 0x3000       // Collision_ShapeCylinder
#define ROOMOBJ_SHAPE_DIAGONAL 0x4000       // Collision_ShapeDiagonal

// The two Mechanism.type values the save code handles, code-proof (mechanism_save.c): Mechanisms_LoadSaveProgress_8005B338 loads
// type 0x22's unk8 from a save flag and type 0x32's from Save_ProgressByte, and Mechanisms_WriteSaveProgress_8005B4A0
// writes them back. Elsewhere `type` is a per-handler sub-type, so every other value stays a number.
#define MECHANISM_TYPE_SAVE_FLAG 0x22
#define MECHANISM_TYPE_SAVE_PROGRESS 0x32

#endif
