// specter_land_rooms48_4c.c: Specter Land rooms 0x48-0x4C: their enemies, mechanisms and the ride camera,
// 0x8013D000-0x801429AC, SpecterLand_RideCamFollow_8013D000 .. SpecterLand_RidePlayerUpdate_80142808 in address
// order (68 functions). One of the developers' original files, recovered from the link layout: it opens the module,
// at its load address; it runs to the end of the module's code, where the data begins (build/tu-map/bns.tsv). Every
// object starts 16-aligned here, so only 17 of its function starts could begin an object unseen (16-aligned, no
// padding before them); the rodata order ties 4 of them to the functions before it and the other 13 show nothing
// either way, so it is one file as far as the layout shows. The file name is ours: no string in the module names a
// source file. It builds in 2 parts (docs/build.md), because no single setting of this build reproduces the whole
// file: most of it with GCC 2.8.1 -O2 -G0 -mhard-float and gas; SpecterLand_RideUpdate_8013FE4C: GCC 2.8.1 -O2 -G0
// with maspsx.
#include "ctx.h"
#include "zako.h"
#include "player.h"
#include "game.h"
#include "specterride.h"
#include "roomobj.h"
#include "ridecar.h"
#include "roommodel.h"
#include "pad.h"

#define ABS(x) ((x) < 0 ? -(x) : (x))

#define RND() ((u16)(D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1) >> 8)

typedef struct {
    s16 x, y, z;
    s16 rx, ry, rz;
} Obj;

typedef struct {
    s16 unk0;
    s16 unk2;                           // RoomObj.unk34 of the ride (RideGetNode returns &unk32); half of it is added to the eye target y. In this module only SpecterLand_RideInit_8013FC00 writes it (0), and it stays 0 over full rides in rooms 0x49 and 0x4A (no RoomObj_LinkTrigger_8008BA60 call) (seen in PCSX-Redux, in-game tests round 14)
} Obj2;

typedef struct {
    u8 pad0[0x1A];
    SVECTOR prevDir;                    // 0x1A (CameraActor.lastFocusX..Z slot) last frame's view direction d; the cross product with this frame's gives the roll term
    u8 pad22[0x2C - 0x22];
    s32 roll;                           // 0x2C CameraActor.roll: eased turn term, clamped +-0x2BC
    u8 pad30[0x40 - 0x30];
    s32 yaw;                            // 0x40 CameraActor.yaw (Math_AngleXZ of the node angle, mod 0x1000)
} Cam;

typedef struct {
    s16 eyeTargetX, eyeTargetY, eyeTargetZ, pad0; // eye target (scratchpad 0x1F800000, eased toward by Camera_EaseEye_80047484)
    s16 atTargetX, atTargetY, atTargetZ, pad1; // look-at target (scratchpad 0x1F800008, eased toward by Camera_EaseAt_80047578)
} Scr;

typedef struct Unk8013D540 {
    char unk00[0x28];
    s32 posY;                           // 0x28 Zako.posY
    char unk2C[0x9A - 0x2C];
    s16 homeX;                          // 0x9A Zako.homeX
    s16 homeY;                          // 0x9C Zako.homeY
    s16 homeZ;                          // 0x9E Zako.homeZ
    char unkA0[0x4];
    s16 searchRadius;                   // 0xA4 Zako.searchRadius
} Unk8013D540;

typedef struct Sub8013D574 {
    u8 pad0[4];
    u16 anim1Start;                     // animTable[1].start
} Sub8013D574;

typedef struct Anim88 {
    u16 start;                          // animTable entry: first frame
    u16 end;                            // animTable entry: last frame
} Anim88;

typedef struct Entry {
    u16 start;                          // animTable entry: first frame
    u16 end;                            // animTable entry: last frame
} Entry;

typedef struct AnimFrame {
    u16 start;                          // animTable entry: first frame
    u16 end;                            // animTable entry: last frame
} AnimFrame;

typedef struct EntitySub {
    u8 pad0[4];
    u16 anim1Start;                     // animTable[1].start
} EntitySub;

typedef struct Sub8013E9C8 {
    char pad0[0xC];
    u16 anim3Start;                     // animTable[3].start
} Sub8013E9C8;

typedef struct {
    u16 a, b;
} Key;

typedef struct SubEntry {
    u16 start;                          // animTable entry: first frame
    u16 end;                            // animTable entry: last frame
} SubEntry;

typedef struct {
    u8 pad0[8];
    u16 anim2Start;                     // animTable[2].start
} Anim;

typedef struct AnimEntry {
    u16 start;                          // animTable entry: first frame
    u16 end;                            // animTable entry: last frame
} AnimEntry;

typedef struct BigElem {
    u8 pad[0x4078];
} BigElem;

typedef struct Obj721D0 {
    u8 pad0[0x24];
    s16 unk24;
} Obj721D0;

typedef struct {
    s16 prevPitch;                      // pitch of SE 0x50AD set last frame
    s16 pitch;                          // pitch of SE 0x50AD (0..0x1FFF), passed to Sound_SetSEPitch_80087D00
} Pair;

typedef struct {
    u16 x, y, z;
    s16 rx, ry, rz;
    u8 padC[4];
} Node;

typedef struct {
    u16 x;                              // 0x00 RoomObj.x
    u16 y;                              // 0x02 RoomObj.y
    u16 z;                              // 0x04 RoomObj.z
    u8 pad6[0x2];
    s16 sizeY;                          // 0x08 RoomObj.sizeY
    u8 padA[0x4];
    s16 model;                          // 0x0E RoomObj.model (D_800B4E24_roomModels index)
    u8 pad10[0x10];
    s16 areaMask;                       // 0x20 RoomObj.areaMask
    s16 node;                           // 0x22 RoomObj.unk22, kind 13: current path node; 0x22 RoomObj.unk22, kind 13: current path node (index into Game.pathNodes), < 0 = none
    u8 pad24[0xE];
    u16 nodeCounter;                    // 0x32 RoomObj.unk32, kind 13: ride node counter (+1 per node, 0 at a node with duration <= 0)
    u8 pad34[0x2];
    s16 rideMode;                       // 0x36 RoomObj.unk36, kind 13: ride mode; set to 2 once the fall passes y offset 0x800 (with Game_Transition 0xA); 0x36 RoomObj.unk36, kind 13: ride mode (4 = runs empty); 0x36 RoomObj.unk36, kind 13: ride mode (0 ride, 1 falling, 2 fall step, 3 stopped, 4 runs empty)
} RideStepObj;

typedef struct EntityA {
    char pad0[0x18];
    u16 flags;                          // 0x18 RoomObj.flags (low nibble mode)
    char pad1A[0x36 - 0x1A];
    s16 rideMode;                       // 0x36 RoomObj.unk36, kind 13: ride mode; 3 = stopped
} EntityA;

typedef struct Entity {
    u8 pad0[0x18];
    u16 flags;                          // 0x18 RoomObj.flags
    u8 pad1A[0x1C];
    s16 rideMode;                       // 0x36 RoomObj.unk36, kind 13: ride mode; 4 = runs without the player
} Entity;

typedef struct {
    s16 x;                              // path node x
    s16 y;                              // path node y
    s16 z;                              // path node z
    s16 rx;                             // path node x angle (degrees * 100)
    s16 ry;                             // path node y angle (degrees * 100)
    s16 rz;                             // path node z angle (degrees * 100)
    s16 duration;                       // path node duration (<= 0 ends the counted run / the branch)
    s16 next;                           // path node: index of the next node
} RideStepNode;

typedef struct RideReadMarkersNode {
    s16 type;
    s16 letter;                         // link letter ('P', 'S', 'E' markers here)
    s16 unk4;
    s16 unk6;
    s16 unk8;
    s16 unkA;
    s16 unkC;
    s16 next;
} RideReadMarkersNode;

typedef struct Glob {
    u8 pad0[0x220];
    RideReadMarkersNode *links;                        // Game.links (D_800F4410_gameHi + 0x220 = 0x800EC410 + 0x8220)
} Glob;

typedef struct Arg {
    u8 pad0[0x30];
    s16 link;                           // 0x30 RoomObj.link: first link node, -1 = none
} Arg;

typedef struct Ent {
    char pad0[2];
    s16 state;                          // 0x02 Mechanism.state
    s16 roomObj;                        // 0x04 Mechanism.roomObj
    u16 timer;                          // frames since boarding; boardSE stops at 0x21
    char pad8[2];
    s16 stopOfs;                        // stop node = startNode + stopOfs; also the nodes RideTripInit walks to place the car
    s16 startNode;                      // the car's starting path node: entrance 0 copies it from the car (before walking stopOfs nodes), other entrances put the car back on it
} Ent;

typedef struct { s16 p0,state,index,timer,start,end,value; } Actor;

typedef struct RideMountInitActor {
    s16 type;                           // 0x00 Mechanism.type
    s16 state;                          // 0x02 Mechanism.state
    s16 roomObj;                        // 0x04 Mechanism.roomObj
    s16 timer;                          // frames since boarding (Mechanism_RideMountUpdate)
} RideMountInitActor;

typedef struct {
    s16 type;                           // 0x00 Mechanism.type
    s16 state;                          // 0x02 Mechanism.state
    s16 roomObj;                        // 0x04 Mechanism.roomObj
    s16 timer;                          // frames since boarding; boardSE stops at 0x21
    s16 cueAt;                          // ride node-counter value at which SE 0x78 plays
} Arg0;

typedef struct LinkRunInitGlob {
u8 pad0[0x214]; // 0x000
RoomObj *roomObjs;                      // Game.roomObjs (D_800F4410_gameHi + 0x214 = 0x800EC410 + 0x8214)
u8 pad218[0x228 - 0x218]; // 0x218
Mechanism *mechanisms;               // Game.mechanisms (0x8228)
} LinkRunInitGlob;

typedef struct LinkRunTriggerArg {
    s16 type;                           // 0x00 Mechanism.type
    s16 state;                          // 0x02 Mechanism.state
    s16 roomObj;                        // 0x04 Mechanism.roomObj
    s16 unk6;
    s16 unk8;
    s16 linked;                         // first linked spawn entry of the chain (each entry's unkA is the next), -1 = none
    s16 unkC;
    s16 prevX;                          // room object x as of the last carry step (Mechanism_CarryLinked_80094C4C prevPos)
    s16 prevY;                          // room object y as of the last carry step
    s16 prevZ;                          // room object z as of the last carry step
} LinkRunTriggerArg;

typedef struct Unk801415D4 {
    s16 type;                           // 0x00 Mechanism.type
    s16 state;                          // 0x02 Mechanism.state
    s16 roomObj;                        // 0x04 Mechanism.roomObj
    s16 timer;                          // frames since the crash (Mechanism_RideObstacleUpdate)
} Unk801415D4;

typedef struct {
    s16 type;                           // 0x00 Mechanism.type
    s16 state;                          // 0x02 Mechanism.state
    u8 pad4[0x6];
    s16 obstacleObj;                    // room object of the obstacle entry, hidden (flags bit 15, model areaMask 0) with the entry
    u8 padC[0x18 - 0xC];
} E18;

typedef struct {
    u8 pad0[0x214];
    RoomObj *roomObjs;                      // Game.roomObjs (D_800F4410_gameHi + 0x214 = 0x800EC410 + 0x8214)
    u8 pad218[0x10];
    E18 *mechanisms;                  // Game.mechanisms (0x8228)
} Tables;

typedef struct {
    s16 type;                           // 0x00 Mechanism.type
    s16 state;                          // 0x02 Mechanism.state
    s16 roomObj;                        // 0x04 Mechanism.roomObj
    s16 unk6;
    s16 entryCount;                     // number of candidate obstacle entries (spawn entries 1..entryCount)
    s16 keepCount;                      // obstacles left in place; the other entryCount - keepCount go to state 3
} Ctrl;

typedef struct {
    int unk0;
    short roomObj;                      // 0x04 Mechanism.roomObj
    short unk6;
    short start;                        // first ride node-counter value of the no-hop zone
    short end;                          // last ride node-counter value of the no-hop zone
} RideNoHopZoneArg;

typedef struct Obj80141D30 {
    char unk0[0x2];
    s16 state;                          // 0x02 Mechanism.state
    char unk4[0x2];
    s16 unk6;
    u16 startState;                     // state the entry starts in
    char unkA[0x2];
    s16 model;                          // D_800B4E24_roomModels index hidden once progress byte 5 is 5
} Obj80141D30;

typedef struct CountCutsceneUpdateActor {
    s16 type;                           // 0x00 Mechanism.type
    s16 state;                          // 0x02 Mechanism.state
    s16 roomObj;                        // 0x04 Mechanism.roomObj
    s16 unk6;
    s16 unk8;
    s16 unkA;
    s16 model;                          // D_800B4E24_roomModels index hidden when the cutscene starts
    s16 threshold;                      // count of the watched entry (watchEntry) that starts Cutscene_Request_8009B890(5)
    s16 hideEntry;                      // spawn entry whose room object is hidden when the cutscene starts
    s16 watchEntry;                     // spawn entry whose count is watched
} CountCutsceneUpdateActor;

typedef struct ZoneCutsceneInitEntity {
    char unk0[0x2];
    s16 state;                          // 0x02 Mechanism.state
    char unk4[0x2];
    s16 unk6;
    u16 startState;                     // state the entry starts in
    char unkA[0x2];
    s16 model;                          // D_800B4E24_roomModels index hidden once progress byte 5 is 5
} ZoneCutsceneInitEntity;

typedef struct Unk80141F6C {
    s16 type;                           // 0x00 Mechanism.type
    s16 state;                          // 0x02 Mechanism.state
    s16 roomObj;                        // 0x04 Mechanism.roomObj
    s16 unk6;
} Unk80141F6C;

typedef struct {
    short type;                         // 0x00 Mechanism.type
    short state;
    short roomObj;                      // 0x04 Mechanism.roomObj
    short timer;                        // frame counter (see Mechanism_SwingHitUpdate_801420E8)
    unsigned char pad8[4];
    short model;                        // D_800B4E24_roomModels index; < 0 = state 4
    short restAngle;                    // Z angle in degrees at rest
} Task;

typedef struct {
    s16 type;                           // 0x00 Mechanism.type
    s16 state;                          // 0x02 Mechanism.state
    s16 roomObj;                        // 0x04 Mechanism.roomObj
    s16 timer;                          // frame counter of states 1-3
    s16 triggerDist;                    // z distance from the model within which Spike (x < -0x200) starts the swing
    s16 padA;
    s16 model;                          // D_800B4E24_roomModels index of the swinging model; < 0 = no attack shape (and Init puts the entry in state 4)
    s16 restAngle;                      // Z angle in degrees at rest (state 0)
    s16 swingAngle;                     // Z angle in degrees held in state 2
    s16 swingFrames;                    // frames of the swing out (state 1) and back (state 3)
    s16 holdFrames;                     // frames held at swingAngle (state 2)
} Door;

typedef struct {
    s32 x, y, z;
    u8 padC[0xC];
    SVECTOR rot;
    s16 radius;                         // 0x20 CollisionShape.radius
    s16 pad22;
    s16 unk24;
    s16 flags;                          // 0x26 CollisionShape.flags
} Eff;

extern Player D_800EC2A0_player;
extern Game D_800EC410_game;
extern u8 D_800E78A2_zakoGenTrigger;
extern s32 D_800EC2C8_playerPosY;
extern u16 D_800AE9D0_rand1;
extern u16 D_800AE9D2_rand2;
extern Zako D_800E6A20_zako[];
extern ZakoDebris D_80142C40_type60Debris[16];
extern u8 D_800E7DC0_projVerts[1];
extern RideSndLoop D_801434C0_rideLoopSE_50AD;
extern RideSndLoop D_801434C4_rideLoopSE_50AE;
extern RideSndLoop D_801434C8_boardSE;
extern RideCar D_800E7940_rideCar;
extern s16 D_800B4E70_rideSEPitch[2];
extern s16 D_801434CC_crashed;
extern s16 D_801434CE_crashPitch;
extern s16 D_801434D0_crashRoll;
extern short D_801434D2_noHop;
extern RoomModel *D_800B4E24_roomModels;
extern s32 D_800E7958_rideCarPitch;
extern s16 D_80142C3C_vibeStrength;
extern s16 D_80142C3E_vibeLength;
extern s32 D_800EC2D4_playerMoveY;
extern Tables D_800F4410_gameHi;
extern s16 D_800EC2F8_playerFloorObj;
extern s16 D_800EC388_playerCookies;
extern s32 D_800E7948_rideCarOffY;
extern s32 D_800EC2C4_playerPosX;
extern s32 D_800EC2CC_playerPosZ;
extern PlayerAnimSet D_800F4EA0_playerAnimSets[];
extern Pad D_800E53E0_pad;

extern void VectorNormalSS(SVECTOR *v0, SVECTOR *v1);
extern s32 Math_AngleXZ_80046360(s32, s32);
extern void RotMatrixZYX(SVECTOR *, MATRIX *);
extern void Matrix_RotateY_80014770(s32, MATRIX *);
extern void ApplyMatrixSV(MATRIX *, SVECTOR *, SVECTOR *);
extern void Camera_EaseAt_80047578(Cam *, s32, s32, s32);
extern void Camera_EaseEye_80047484(Cam *, s32, s32, s32);
extern void Effect_SpawnPuffStill_8006D5C8(SVECTOR *);
extern s32 Zako_AddHitSphereNear_80058240(Zako *, s32, s16, s16, s16, s32, s32);
extern void Obj_PlaySE_80055424(Zako *arg0, s32 arg1);
extern s32 Zako_IsPlayerOutOfRange_8005656C(Zako *, s32, s32, s32, s32);
extern void Zako_EmptyStub_80058154(Zako *, s16);
extern void Zako_PlayCycleSE_80054240(Zako *);
extern void Zako_InitOrbit_80055F3C(Zako *, s32);
extern s32 Zako_SeesPlayer_800567D8(Zako *, s32, s32, s32);
extern s32 Obj_Countdown_800558AC(Zako *, s32);
extern void Zako_ChasePlayer_80055C20(Zako *, s32);
extern s32 rsin(s32);
extern void Obj_ApplyVelocity_80055510(Zako *);
extern s32 Zako_PopHitResult_8005830C(Zako *arg0, s32 arg1);
extern s32 Math_InSquareXZ_80056E9C(s32, s32, s32);
extern void Zako_WalkToXZ_80055AC0(Zako *, s32, s32, s32);
extern s32 Save_ProgressByte_8009648C(s32);
extern s32 Mechanism_GetState_8005BB7C(s32);
extern void Zako_Kill_80051EB8(Zako *, s32);
extern void Zako_TurnToPlayer_8005698C(Zako *);
extern void Zako_WarpToPathPoint_80058658(Zako *, s32);
extern void Zako_FacePathPoint_8005868C(Zako *, s32);
extern void Zako_SpawnType_80056BE4(s32, s32 *, s32);
extern void Zako_SetStateAnim_80056E70(Zako *, s32, s32);
extern void Obj_TurnToward_8005687C(Zako *, s16, s16, s32, s32);
extern void Zako_SpawnHitEffect_800573C0(Zako *, s32, s32, s32);
extern void Sound_PlaySE_800878D0(s32);
extern s32 rcos(s32);
extern void Zako_StepSpeedRamp_80056DE4(Zako *, s32, s32, s32);
extern void Zako_StepOrbitAngle_80055A08(Zako *, s32);
extern s32 Player_WithinXZ_80057114(s32 x, s32 y, s32 z);
extern void Zako_DisableCollision_80051E54(Zako *);
extern void Zako_EnableCollision_80051DEC(Zako *);
extern void Zako_DropItems_8005218C(Zako *);
extern s16 Zako_GetGroundY_80056C78(Zako *, s32, s32, s32);
extern void Zako_SetMoveDir_80055544(Zako *, s16 *, s32, s32);
extern void Zako_WalkOnGround_80056364(Zako *, s32);
extern s16 Zako_MoveAboveGround_80056400(Zako *, s32);
extern void Effect_Spawn_80069918(s32, RoomObj *);
extern s32 Zako_AddHitSphere_8005815C(s32, s32, s16, s16, s32, s32, s32);
extern void Zako_SetTypeModel_80052058(Zako *, s32);
extern s32 Zako_AddFrameHook_800575A8(void *);
extern void Zako_GetAnimTable_800520C8(ZakoDebris *, s32);
extern s32 Obj_IsOffscreen_80051430(void *, s32, s32);
extern void RotMatrixYXZ(void *, void *);
extern void ScaleMatrix(void *, VECTOR *);
extern void Model_PoseBones_800157A0(ZakoDebris *, s32);
extern void Model_ProjectVerts_80016A80(ZakoDebris *);
extern void Model_DrawEnvOrLit_80016EDC(BigElem *, u8 *, ZakoDebris *);
extern Obj721D0 *Collision_GetShape_800721D0(int);
extern void Zako_Defeat_80051F3C(Zako *);
extern s32 RoomObj_Kind13Index_80088A84(void);
extern void Sound_ScaleSEVolume_80087C7C(s32, s32, s32, s32);
extern s32 Sound_FindLoopHandle_80088358(s32);
extern s16 Sound_PlayLoopedAddSlot_80088590(s32 arg0, s32 arg1);
extern void MulMatrix2(MATRIX *, MATRIX *);
extern void MulMatrix(MATRIX *, MATRIX *);
extern void Player_SetRootMatrix_80066E0C(MATRIX *, s32, s32, s32);
extern s16 RoomObj_AreaMask_80088ACC(RideStepObj *);
extern void Sound_StopLoop_800881A8(s32, s32);
extern s32 SquareRoot0(s32);
extern void Sound_SetSEPitch_80087D00(s32, s32, s32);
extern void Camera_Shake_80048A20(s32);
extern void Pad_Vibrate_8001418C(s32, s32, s32);
extern void Game_Transition_8005D130(s32, s32, s32);
extern s32 Sound_PlayLooped_800879B8(s32, s32);
extern void Sound_StopSE_80088144(s32, s32);
extern void Player_SetMode_8007B3D4(s32);
extern void EventCam_Start_8004D3BC(s32);
extern s32 Game_PlayerInControl_8005DCA8(Game *);
extern void Player_Damage_8005E720(s32);
extern void Cd_PlayXA_80011F6C(s32);
extern void Sound_SetBGMVolume_80086488(s32, s32);
extern void Cutscene_Request_8009B890(s32);
extern s32 Cutscene_IsActive_8009B880(void);
extern void Camera_SetAllZonesPersistent_8004BD2C(void);
extern Eff *Collision_AllocShape_80072280(void);
extern void Collision_Set_80071EA4(s32, Eff *, s32);
extern void Anim_DecodeFrame_80014D90();
extern void ApplyMatrix();
extern void Model_BuildBoneMats_80015524();
extern void Model_Draw_80017CF4();

void ZakoAI_Type60_UpdateDebris_8013F618(void);
s32 SpecterLand_RideGetNode_8013FA8C(void **outNode, void **arg1);
s32 SpecterLand_RideStep_80140430(RideStepObj *o);
s32 SpecterLand_RideFall_801408CC(RideStepObj *self);
s32 SpecterLand_RideFallStep_80140988(void);
s32 SpecterLand_RideReadMarkers_801409E8(Arg *obj, s32 *out);

// ---- Specter Land ---------------------------------------------------------

// Follow camera while riding (Game.playerMode == 2 in rooms 0x48-0x4C, Camera_IsSpecterLandRide_8004A960; called from Camera_UpdateFollow_800482E0): eases the look-at point toward d/4 ahead of the ride's current path node (0x12C up) and the eye toward d/3 behind it (0x226 up), d being the node's rotated direction; the roll eases with the turn, clamped +-0x2BC.
void SpecterLand_RideCamFollow_8013D000(Cam *cam) {
    Scr *sc = (Scr *)0x1F800000;
    SVECTOR v;
    SVECTOR ang;
    SVECTOR d;
    MATRIX m;
    Obj *a;
    Obj2 *b;
    s32 t;
    s32 x;

    SpecterLand_RideGetNode_8013FA8C((void **)&a, (void **)&b);
    v.vx = a->rx;
    v.vy = a->ry;
    v.vz = a->rz;
    VectorNormalSS(&v, &v);
    t = Math_AngleXZ_80046360(-a->rx, -a->rz) + 0x1000;
    cam->yaw = t % 0x1000;
    ang.vx = -(a->rx << 12) / 36000;
    ang.vy = -(a->ry << 12) / 36000;
    ang.vz = -(a->rz << 12) / 36000;
    RotMatrixZYX(&ang, &m);
    Matrix_RotateY_80014770(0x400, &m);
    d.vx = 0;
    d.vy = 0;
    d.vz = -0x1000;
    ApplyMatrixSV(&m, &d, &d);
    sc->atTargetX = a->x + d.vx / 4;
    sc->atTargetY = a->y + d.vy / 3 - 0x12C;
    sc->atTargetZ = a->z + d.vz / 4;
    Camera_EaseAt_80047578(cam, 4, 2, 4);
    sc->eyeTargetX = a->x - d.vx / 3;
    sc->eyeTargetY = a->y - d.vy / 3 - 0x226;
    sc->eyeTargetY += b->unk2 / 2;
    sc->eyeTargetZ = a->z - d.vz / 3;
    Camera_EaseEye_80047484(cam, 2, 4, 2);
    x = -((d.vz * cam->prevDir.vx - d.vx * cam->prevDir.vz) >> 12) / 8;
    x = (x < -10) ? -10 : (x > 10) ? 10 : x;
    cam->roll = cam->roll * 7 / 8 + x;
    cam->roll = (cam->roll < -0x2BC) ? -0x2BC : (cam->roll > 0x2BC) ? 0x2BC : cam->roll;
    cam->prevDir = d;
}

// ---- Zako type 0x0D -------------------------------------------------------

void ZakoAI_Type0D_MoveShot_8013D374(Zako *z) {
    SVECTOR pos;

    if (z->unk8F != 0) {
        z->unk8F++;
        z->unkBC += z->velX;
        z->unkBE += z->velY;
        z->unkC0 += z->velZ;
        pos.vx = z->unkBC;
        pos.vy = z->unkBE;
        pos.vz = z->unkC0;
        Effect_SpawnPuffStill_8006D5C8(&pos);
        z->hit[0] = Zako_AddHitSphereNear_80058240(z, 0x50, pos.vx, pos.vy, pos.vz, z->attack, z->collFlags);

        if (z->unk8F >= 0x33) {
            z->unk8F = 0;
        }
    }
}

void ZakoAI_Type0D_FireShot_8013D444(Zako *z) {
    if (!((z->flags.w >> 2) & 1)) {
        if ((z->anim == 2) && (z->animFrame == z->animTable[z->anim * 2] + 7)) {
            z->velX = (s16) ((z->dir.vx * 15) >> 11);
            z->velY = (s16) ((z->dir.vy * 15) >> 11);
            z->velZ = (s16) ((z->dir.vz * 15) >> 11);
            z->unkBC = (s16) (z->posX + (z->velX * 2));
            z->unkBE = (s16) (z->posY + (z->velY * 2));
            z->unkC0 = (s16) (z->posZ + (z->velZ * 2));
            Obj_PlaySE_80055424(z, 0x4D);
            z->unk8F = 1;
            z->flags.w |= 1;
        }
    }
}

s32 ZakoAI_Type0D_PlayerInRange_8013D540(Unk8013D540 *z) {
    return Zako_IsPlayerOutOfRange_8005656C((Zako *)z, z->homeX, z->posY, z->homeZ, z->searchRadius) == 0;
}

void ZakoAI_Type0D_CheckAttack_8013D574(Zako *z) {
    if (((int (*)(void))ZakoAI_Type0D_PlayerInRange_8013D540)() != 0) {
        z->state = 2;
        z->anim = 1;
        z->animFrame = ((Sub8013D574 *)z->animTable)->anim1Start;
        Obj_PlaySE_80055424(z, 0x62);
        z->unk8F = 0;
    }
}

void ZakoAI_Type0D_AimAtPlayer_8013D5C8(Zako *z) {
    SVECTOR *dir;

    z->dir.vx = D_800EC2A0_player.posX - z->posX;
    z->dir.vy = D_800EC2A0_player.posY - z->posY;
    z->dir.vz = D_800EC2A0_player.posZ - z->posZ;
    dir = &z->dir;
    VectorNormalSS(dir, dir);
}

// ZAKO type 0x0D (level 27): sits 0xC8 above its spawn, aims at Spike and fires a shot (SE 0x62 windup, SE 0x4D) that travels for 0x32 frames.
void ZakoAI_Type0D_Update_8013D630(Zako *z) {
    s32 state;
    s32 anim;
    s32 countdown;
    s16 y;

    if (!z->flags.bits.init) {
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
        y = z->homeY - 0xC8;
        z->homeY = y;
        z->posY = y;
        z->flags.bits.rotMode = 2;
        z->animFrame = ((Anim88 *)z->animTable)->start;
        z->flags.bits.init = 1;
    }

    Zako_EmptyStub_80058154(z, z->radius);
    ZakoAI_Type0D_AimAtPlayer_8013D5C8(z);
    state = z->state;
    switch (state) {
    case 1:
        if (z->countdown == 0) {
            ZakoAI_Type0D_CheckAttack_8013D574(z);
        }

        if (z->animFrame >= ((Anim88 *)z->animTable)[z->anim].end) {
            countdown = z->countdown;
            if (countdown != 0) {
                z->countdown = countdown - 1;
            }
        }
        break;
    case 2:
        ZakoAI_Type0D_FireShot_8013D444(z);
        anim = z->anim;
        if (z->animFrame >= ((Anim88 *)z->animTable)[anim].end) {
            if (anim == state) {
                z->state = 1;
                z->anim = 0;
                z->animFrame = ((Anim88 *)z->animTable)->start;
                z->countdown = 5;
            } else {
                z->anim = state;
                z->animFrame = ((Anim88 *)z->animTable)[2].start;
            }
        }
        break;
    }

    ZakoAI_Type0D_MoveShot_8013D374(z);
    Zako_PlayCycleSE_80054240(z);
}

// ---- Zako type 0x47 -------------------------------------------------------

// ZAKO type 0x47 (level 27): waits at home y + 0x32 (0x32 below home, y grows down); when Spike is below home (by less than 0x800) and it sees him it chases him with a sine bob for 40-59 frames, or until its hit sphere touches a body (SE 0x70/0x71), then returns home. The room 0x33 test is shared with Trick Castle's copy (identical C body).
void ZakoAI_Type47_Update_8013D810(Zako *a) {
    s32 d;

    if (((a->flags.w >> 3) & 1) == 0) {
        a->shadowSize = 0x32;
        a->turnSpeed = 0x71;
        a->collFlags = -0x7EFF;
        a->orbitAngle = 0;
        a->attack = 0;
        a->size = 6;
        a->drops = 0;
        a->posY = a->homeY + 0x32;
        Zako_InitOrbit_80055F3C(a, 0x12);
        a->anim = 1;
        a->animFrame = ((Entry *)a->animTable)[1].start;
        a->flags.w |= 8;
    }

    Zako_EmptyStub_80058154(a, a->radius);

    switch (a->state) {
    case 1:
        if (D_800EC410_game.room != 0x33 || D_800E78A2_zakoGenTrigger == 1) {
            if (a->homeY < D_800EC2C8_playerPosY && D_800EC2C8_playerPosY - a->homeY < 0x800) {
                if (Zako_SeesPlayer_800567D8(a, 0x168, -0x1000, 0x400) != 0) {
                    a->state = 2;
                    a->anim = 0;
                    a->animFrame = ((Entry *)a->animTable)[0].start;
                    D_800AE9D2_rand2 = D_800AE9D2_rand2 * 5 + 1;
                    Obj_Countdown_800558AC(a, ((u32)(((D_800AE9D2_rand2 & 0xFFFF) >> 8) * 5) >> 6) + 0x28);
                }
            }
        }
        break;
    case 2:
        Zako_ChasePlayer_80055C20(a, 0x12);
        a->orbitAngle = (a->orbitAngle + 0xAA) % 0x1000;
        {
            s32 t = a->posY + 0x100;
            d = (D_800EC2C8_playerPosY - t) >> 3;
        }

        if (ABS(d) > 0x32) {
            d = (d > 0) ? 0x32 : -0x32;
        }

        a->velY = d + ((rsin(a->orbitAngle) * 30) >> 12);
        Obj_ApplyVelocity_80055510(a);

        if (Zako_PopHitResult_8005830C(a, 0) != 6) {
            a->hit[0] = Zako_AddHitSphereNear_80058240(a, 0x32, a->posX, a->posY, a->posZ, a->attack, a->collFlags);

            if (a->animFrame == ((Entry *)a->animTable)[a->anim].start) {
                D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1;
                if ((D_800AE9D0_rand1 >> 8) & 1) {
                    Obj_PlaySE_80055424(a, 0x70);
                } else {
                    Obj_PlaySE_80055424(a, 0x71);
                }
            }

            if (Obj_Countdown_800558AC(a, -1) != 0) {
                break;
            }
        }

        a->state = 3;
        break;
    case 3:
        d = (a->homeY - a->posY) >> 2;
        if (Math_InSquareXZ_80056E9C(a->homeX - a->posX, a->homeZ - a->posZ, 0x32) != 0 && ABS(d) < 0x14) {
            a->state = 1;
            a->anim = 1;
            a->velY = 0;
            a->posY = a->homeY + 0x32;
            a->animFrame = ((Entry *)a->animTable)[1].start;
            break;
        }

        Zako_WalkToXZ_80055AC0(a, a->homeX, a->homeZ, 0x12);
        a->orbitAngle = (a->orbitAngle + 0xAA) % 0x1000;

        if (ABS(d) > 0x14) {
            d = (d > 0) ? 0x14 : -0x14;
        }

        a->velY = d + ((rsin(a->orbitAngle) * 30) >> 12);
        Obj_ApplyVelocity_80055510(a);
        break;
    }
}

// ---- Zako type 0x35 -------------------------------------------------------

// ZAKO types 0x35 and 0x62: stands turning toward Spike; removed once progress byte 5 reaches 5, or in room 0x4C once spawn entry 6's state reaches 5.
void ZakoAI_Type35_Update_8013DC1C(Zako *self) {
    if (((self->flags.w >> 3) & 1) == 0) {
        self->shadowSize = 0x64;
        self->turnSpeed = 0x5B;
        self->anim = 0;
        self->flags.w &= ~0x1000;
        self->animFrame = *self->animTable;
        self->flags.w |= 8;
    }

    if ((Save_ProgressByte_8009648C(5) >= 5) ||
        ((Mechanism_GetState_8005BB7C(6) >= 5) && (D_800EC410_game.room == 0x4C))) {
        Zako_Kill_80051EB8(self, 0);
    } else {
        Zako_TurnToPlayer_8005698C(self);
    }
}

// ---- Zako type 0x55 -------------------------------------------------------

// ZAKO type 0x55: at setup warps to path point 0 and faces point 1; monkeySignal 1 plays anim 4 and SE 0x77 and, in state 1 only, spawns a type 0x6F 0x190 up and ahead; signal 3 plays anim 3 unless it is in state 1.
void ZakoAI_Type55_Update_8013DCE4(Zako *z) {
    s32 pos[3];
    s32 anim;

    if (!((z->flags.w >> 3) & 1)) {
        z->attack = 0;
        z->collFlags = -0x3EFF;
        z->shadowSize = 0;

        if (z->pathLen != 0) {
            Zako_WarpToPathPoint_80058658(z, 0);
            Zako_FacePathPoint_8005868C(z, 1);
        }

        z->anim = 2;
        z->animFrame = ((AnimFrame *)z->animTable)[2].start;
        z->flags.w |= 8;
    }

    Zako_EmptyStub_80058154(z, z->radius);

    switch (z->monkeySignal) {
    case 1:
        if (z->state == 1) {
            pos[0] = z->posX + ((z->dir.vx * 25) >> 9);
            pos[1] = z->posY - 0x190;
            pos[2] = z->posZ + ((z->dir.vz * 25) >> 9);
            Zako_SpawnType_80056BE4(0x6F, pos, z->slot);
        }

        Zako_SetStateAnim_80056E70(z, 2, 4);
        Obj_PlaySE_80055424(z, 0x77);
        break;
    case 3:
        if (z->state != 1) {
            Zako_SetStateAnim_80056E70(z, 2, 3);
        }
        break;
    }

    z->monkeySignal = 0;

    if (z->state == 2) {
        anim = z->anim;
        if (z->animFrame >= ((AnimFrame *)z->animTable)[anim].end) {
            switch (anim) {
            case 1:
            case 3:
                z->state = 1;
                z->anim = 2;
                z->animFrame = ((AnimFrame *)z->animTable)[2].start;
                break;
            case 4:
                z->anim = 1;
                z->animFrame = ((AnimFrame *)z->animTable)[1].start;
                break;
            }
        }
    }
}

// ---- Zako type 0x6F -------------------------------------------------------

void ZakoAI_Type6F_SpawnEffect2B_8013DEEC(s32 z, s32 count) {
    s32 n;

    n = count;
    if (n > 0) {
        do {
            Zako_SpawnEffect_80057524(z, 0x2B, 0, 0, 0);
            n -= 1;
        } while (n > 0);
    }
}

void ZakoAI_Type6F_Die_8013DF40(Zako *z) {
    z->state = 6;
    z->anim = 1;
    z->animFrame = ((EntitySub *)z->animTable)->anim1Start;
    Obj_TurnToward_8005687C(z, (s16)(D_800EC2A0_player.posX - z->posX), (s16)(D_800EC2A0_player.posZ - z->posZ), 0, 0x1000);
    Zako_SpawnHitEffect_800573C0(z, 0, 0, 0);
    Sound_PlaySE_800878D0(0x5F);
    Sound_PlaySE_800878D0(0x15);
    Obj_PlaySE_80055424(z, 0xB6);
}

s32 ZakoAI_Type6F_CheckHit_8013DFEC(Zako *z) {
    if ((z->contact >> 0x1C) == 0xB) {
        ZakoAI_Type6F_Die_8013DF40(z);
    } else if (Zako_PopHitResult_8005830C(z, 0) == 6) {
        ZakoAI_Type6F_Die_8013DF40(z);
        z->drops = 0x63;
    } else {
        return 0;
    }

    return 1;
}

void ZakoAI_Type6F_CirclePlayer_8013E05C(Zako *z) {
    s32 dist;
    s32 ang;
    s32 rad;
    s32 scale;
    s32 base;

    dist = Math_AngleXZ_80046360(z->posX - D_800EC2A0_player.posX, z->posZ - D_800EC2A0_player.posZ);
    ang = rsin(z->orbitAngle) / 32;

    if (z->flags.h[1] & 1) {
        Zako_StepSpeedRamp_80056DE4(z, 0x28, 0x14, 0);
    }

    rad = (dist + 0x200) % 4096;
    scale = ang + 0x12C;
    ((void (*)(Zako *, s16, s16, s16))Zako_WalkToXZ_80055AC0)(z,
                  (u16)D_800EC2A0_player.posX + ((rcos(rad) * scale) >> 12),
                  (u16)D_800EC2A0_player.posZ + ((rsin(rad) * scale) >> 12),
                  (s16) z->unkA8 >> 3);
    Zako_StepOrbitAngle_80055A08(z, 0x10);
    base = z->posY + 0xB4;
    z->velY = (D_800EC2A0_player.posY - base - ang) >> 3;
    Obj_ApplyVelocity_80055510(z);
}

void ZakoAI_Type6F_ResetWhenAway_8013E1B4(Zako *z) {
    if (z->flags.w & 1) {
        if (Player_WithinXZ_80057114(z->homeX, z->homeZ, z->searchRadius) == 0) {
            z->flags.w &= ~1;
        }
    }
}

void ZakoAI_Type6F_UpdatePlaced_8013E214(Zako *a) {
    if (((a->flags.w >> 3) & 1) == 0) {
        a->shadowSize = 0x32;
        a->turnSpeed = 0x2D;
        a->radius = 0x78;
        a->height = 0x96;
        a->size = 0;
        a->countdown = 0;
        a->drops = 1;
        a->flags.w &= ~0x1000;
        a->flags.w &= ~1;
        Zako_DisableCollision_80051E54(a);
        a->anim = 2;
        a->state = 1;
        a->animFrame = ((Entry *)a->animTable)[2].start;
        a->flags.w |= 8;
    }

    Zako_EmptyStub_80058154(a, a->radius);
    ZakoAI_Type6F_ResetWhenAway_8013E1B4(a);

    switch (a->state) {
    case 1:
        Zako_TurnToPlayer_8005698C(a);

        if (!(a->flags.w & 1)) {
            if (Zako_IsPlayerOutOfRange_8005656C(a, a->homeX, a->posY, a->homeZ, a->searchRadius) == 0) {
                a->state = 2;
                Obj_Countdown_800558AC(a, 0x28);
                a->flags.w |= 1;
            }
        }
        break;
    case 2:
        Zako_TurnToPlayer_8005698C(a);
        ZakoAI_Type6F_SpawnEffect2B_8013DEEC((s32)a, 1);

        if (a->countdown != 0) {
            if (--a->countdown == 1) {
                a->state = 3;
                Obj_Countdown_800558AC(a, 8);
            }
        }
        break;
    case 3:
        Zako_TurnToPlayer_8005698C(a);
        ZakoAI_Type6F_SpawnEffect2B_8013DEEC((s32)a, 2);
        a->size = (8 - a->countdown) / 2;

        if (Obj_Countdown_800558AC(a, -1) == 0) {
            a->state = 4;
            a->size = 4;
            Zako_EnableCollision_80051DEC(a);
            a->unkA8 = 0;
            a->orbitAngle = 0;
            a->flags.w |= 0x10000;
            Obj_PlaySE_80055424(a, 0xB5);
            Obj_Countdown_800558AC(a, 0xF0);
        }
        break;
    case 4:
        ZakoAI_Type6F_CirclePlayer_8013E05C(a);
        ZakoAI_Type6F_SpawnEffect2B_8013DEEC((s32)a, 2);

        if (ZakoAI_Type6F_CheckHit_8013DFEC(a) == 0) {
            a->hit[0] = Zako_AddHitSphereNear_80058240(a, 0xAA, a->posX, a->posY, a->posZ, 1, 0x201);

            if (Obj_Countdown_800558AC(a, -1) == 0) {
                a->state = 1;
                Obj_Countdown_800558AC(a, 0x28);
                a->size = 0;
                a->posX = a->homeX;
                a->posY = a->homeY;
                a->posZ = a->homeZ;
                Zako_DisableCollision_80051E54(a);
            }
        }
        break;
    case 5:
        break;
    case 6:
        ZakoAI_Type6F_SpawnEffect2B_8013DEEC((s32)a, 2);

        if (a->animFrame >= ((Entry *)a->animTable)[a->anim].end) {
            Zako_Kill_80051EB8(a, 1);
            Zako_DropItems_8005218C(a);
        }
        break;
    }
}

void ZakoAI_Type6F_UpdateSpawned_8013E52C(Zako *a) {
    if (((a->flags.w >> 3) & 1) == 0) {
        a->shadowSize = 0x32;
        a->turnSpeed = 0x2D;
        a->radius = 0x78;
        a->height = 0x96;
        a->size = 0;
        a->countdown = 0;
        a->drops = 1;
        a->flags.w &= ~0x1000;
        a->size = 4;
        a->flags.w |= 0x10000;
        a->unkA8 = 0;
        a->orbitAngle = 0;
        a->dir = D_800E6A20_zako[a->parent].dir;
        a->heading = D_800E6A20_zako[a->parent].heading;
        Obj_PlaySE_80055424(a, 0xB5);
        Obj_Countdown_800558AC(a, 0x14);
        a->anim = 2;
        a->state = 1;
        a->animFrame = ((Entry *)a->animTable)[2].start;
        a->flags.w |= 8;
    }

    Zako_EmptyStub_80058154(a, a->radius);

    switch (a->state) {
    case 1:
        ZakoAI_Type6F_SpawnEffect2B_8013DEEC((s32)a, 2);

        if (Obj_Countdown_800558AC(a, -1) == 0) {
            a->state = 4;
            Obj_Countdown_800558AC(a, 0xF0);
        }
        break;
    case 4:
        ZakoAI_Type6F_CirclePlayer_8013E05C(a);
        ZakoAI_Type6F_SpawnEffect2B_8013DEEC((s32)a, 2);

        if (ZakoAI_Type6F_CheckHit_8013DFEC(a) == 0) {
            a->hit[0] = Zako_AddHitSphereNear_80058240(a, 0xAA, a->posX, a->posY, a->posZ, 1, 0x201);

            if (Obj_Countdown_800558AC(a, -1) == 0) {
                Zako_Kill_80051EB8(a, 0);
            }
        }
        break;
    case 6:
        ZakoAI_Type6F_SpawnEffect2B_8013DEEC((s32)a, 2);

        if (a->animFrame >= ((Entry *)a->animTable)[a->anim].end) {
            Zako_Kill_80051EB8(a, 1);
            Zako_DropItems_8005218C(a);
        }
        break;
    }
}

// ZAKO type 0x6F: a flier that circles Spike for 0xF0 frames with a hit sphere, trailing effect 0x2B. Room 0x4C uses the spawned form (from type 0x55), other rooms the placed form that appears when Spike comes in range.
void ZakoAI_Type6F_Update_8013E7A4(void) {
    if (D_800EC410_game.room == 0x4C) {
        ((void (*)(void))ZakoAI_Type6F_UpdateSpawned_8013E52C)();
    } else {
        ((void (*)(void))ZakoAI_Type6F_UpdatePlaced_8013E214)();
    }
}

// ---- Zako type 0x0F -------------------------------------------------------

s32 ZakoAI_Type0F_CanDrop_8013E7F4(Zako *z) {
    s32 ret;
    s16 groundY;

    groundY = Zako_GetGroundY_80056C78(z, 0, 0, 0);
    ret = 0;

    if (D_800EC2C8_playerPosY <= groundY) {
        if (D_800EC2C8_playerPosY > z->posY) {
            ret = Player_WithinXZ_80057114(z->homeX, z->homeZ, 0x600) != 0;
        }
    }

    return ret;
}

void ZakoAI_Type0F_CircleHome_8013E86C(Zako *z) {
    s16 angle;
    s32 s;
    s32 c;

    angle = (z->orbitAngle + 0x22) % 0x1000;
    z->orbitAngle = angle;
    s = (rcos(angle) * z->areaRadius) >> 12;
    z->velX = z->homeX + s - z->posX;
    c = (rsin(z->orbitAngle) * z->areaRadius) >> 12;
    z->velY = z->homeY - z->posY;
    z->velZ = z->homeZ + c - z->posZ;
    Zako_SetMoveDir_80055544(z, &z->velX, 0x3C, 0);
    Zako_WalkOnGround_80056364(z, 0x40);
}

void ZakoAI_Type0F_ResetWhenAway_8013E948(Zako *z) {
    u16 frame;

    if ((Player_WithinXZ_80057114(z->homeX, z->homeZ, 0xA00) == 0) && ((z->flags.w >> 2) & 1)) {
        z->state = 1;
        z->anim = 0;
        frame = *z->animTable;
        z->posX = z->homeX;
        z->posY = z->homeY + 0x100;
        z->posZ = z->homeZ;
        z->animFrame = frame;
    }
}

void ZakoAI_Type0F_CheckHit_8013E9C8(Zako *z) {
    if (Zako_PopHitResult_8005830C(z, 0) == 6) {
        z->state = 4;
        z->anim = 3;
        z->animFrame = ((Sub8013E9C8 *)z->animTable)->anim3Start;
        Obj_PlaySE_80055424(z, 0x51);
    } else {
        z->hit[0] = Zako_AddHitSphereNear_80058240(z, 0x96, (s16)z->posX,
            (s16)(z->posY - ((s16)z->height >> 1)),
            (s16)z->posZ, z->attack, z->collFlags);
    }
}

// ZAKO type 0x0F (level 27): starts at spawn y + 0x100; when Spike is below it (CanDrop) it drops (velY 4, +6 per frame) until Zako_MoveAboveGround reports ground (SE 0xA2), then circles home; resets when Spike is beyond 0xA00.
void ZakoAI_Type0F_Update_8013EA6C(Zako *obj) {
    if (!((obj->flags.w >> 3) & 1)) {
        obj->attack = 1;
        obj->shadowSize = 0x32;
        obj->turnSpeed = 0x5B;
        obj->collFlags = -0x7DFD;
        obj->radius = 0x58;
        obj->height = 0x114;
        obj->hitAnim = 4;
        obj->drops = 0;
        obj->state = 1;
        obj->anim = 0;
        obj->animFrame = ((Key *)obj->animTable)[0].a;
        obj->posY = obj->homeY + 0x100;
        obj->flags.w |= 8;
    }

    Zako_EmptyStub_80058154(obj, obj->radius);

    switch (obj->state) {
    case 1:
        if (ZakoAI_Type0F_CanDrop_8013E7F4(obj)) {
            obj->state = 2;
            obj->anim = 1;
            obj->animFrame = ((Key *)obj->animTable)[1].a;
            obj->velY = 4;
            obj->hit[0] = Zako_AddHitSphereNear_80058240(obj, 1, obj->posX, obj->posY, obj->posZ, obj->attack, obj->collFlags);
        }
        break;
    case 2:
        if (Zako_MoveAboveGround_80056400(obj, 0) == 0) {
            obj->state = 3;
            obj->anim = 2;
            obj->animFrame = ((Key *)obj->animTable)[2].a;
            Obj_PlaySE_80055424(obj, 0xA2);
        }

        obj->velY += 6;

        if (obj->anim == 1 && obj->animFrame == ((Key *)obj->animTable)[obj->anim].b) {
            obj->anim = 2;
            obj->animFrame = ((Key *)obj->animTable)[2].a;
        }
        break;
    case 3:
        ZakoAI_Type0F_CheckHit_8013E9C8(obj);
        ZakoAI_Type0F_CircleHome_8013E86C(obj);
        ZakoAI_Type0F_ResetWhenAway_8013E948(obj);
        break;
    case 4:
        if (obj->animFrame >= ((Key *)obj->animTable)[obj->anim].b) {
            obj->state = 3;
            obj->anim = 2;
            obj->animFrame = ((Key *)obj->animTable)[2].a;
        }
        break;
    }
}

// ---- Zako type 0x18 -------------------------------------------------------

void ZakoAI_Type18_EmergeEffect_8013ECA8(Zako *z, s32 arg1) {
    SVECTOR pos;

    pos.vx = z->posX;
    pos.vy = (z->posY - arg1 * 11) - 0xC8;
    pos.vz = z->posZ;
    Effect_Spawn_80069918(0x2D, (RoomObj *)&pos);
}

void ZakoAI_Type18_AttackHit_8013ED00(Zako *z, s32 parent) {
    s32 frame;

    frame = z->animFrame - ((SubEntry *)z->animTable)[z->anim].start;
    if (frame == 0x2A) {
        Obj_PlaySE_80055424(z, 0x1A);
    }

    if (!(z->flags.w & 1) && (frame >= 0x30) && (frame < 0x36)) {
        if (Zako_PopHitResult_8005830C(z, 0) == 6) {
            z->flags.w |= 1;
            return;
        }

        z->hit[0] = Zako_AddHitSphere_8005815C(parent, 0x12C,
            (s16) (z->posX + ((z->dir.vx * 25) >> 9)),
            (s16) (z->posY - 0xC8),
            (s16) (z->posZ + ((z->dir.vz * 25) >> 9)), 1, 0x203);
    }
}

void ZakoAI_Type18_CheckRange_8013EE30(Zako *z, Zako *parent) {
    Player *pl = &D_800EC2A0_player;
    s32 dx, dz, d, near;

    dx = pl->posX - z->posX;
    dz = pl->posZ - z->posZ;
    d = dx * dx + dz * dz;
    if (d > 0x240000 || parent->life == 0) {
        z->state = 5;
        z->unk8F = 0;
        return;
    }

    near = 0x40000;
    if (z->state != 6 && d < near) {
        z->state = 6;
        z->anim = 2;
        z->animFrame = ((Anim *)z->animTable)->anim2Start;
        z->flags.w &= ~1;
        z->flags.w &= ~0x10000;
    }
}

void ZakoAI_Type18_Fly_8013EEF4(Zako *z, s32 arg1, s32 arg2) {
    if ((z->flags.h[1] & 1) == arg1) {
        Zako_StepSpeedRamp_80056DE4(z, 0x32, 0xA, 0);
    }

    if (arg2 != 0) {
        Zako_WalkToXZ_80055AC0(z, (s16)D_800EC2A0_player.posX, (s16)D_800EC2A0_player.posZ, (s32) ((u16)z->unkA8 << 0x10) >> 0x13);
        z->velY = (s16) ((D_800EC2A0_player.posY - z->posY) >> 2);
    } else {
        z->velY = 0;
        z->turnLeft = 0;
    }

    Obj_ApplyVelocity_80055510(z);
}

void ZakoAI_Type18_EmergeModels_8013EF94(Zako *z) {
    s32 frame;
    s32 end;

    end = ((AnimEntry *)z->animTable)[z->anim].end;
    frame = z->animFrame;
    if (frame == end - 0xA) {
        Zako_SetTypeModel_80052058(z, 0xB1);
    } else if (frame == end - 8) {
        Zako_SetTypeModel_80052058(z, 0x18);
    } else if (frame == end - 2) {
        Zako_SetTypeModel_80052058(z, 0xB3);
    }
}

// ZAKO type 0x18: comes out of its type-0x60 spawner (models 0xB2, 0xB1, 0x18, 0xB3, then 0xB0, with effect 0x2D each frame), flies at Spike, attacks when within 0x200 (SE 0x1A, hit sphere 0x12C), and after the attack, or when Spike is beyond 0x600 or the spawner's life is 0, steps through models 0xB0-0xB2 and is killed, which re-arms the spawner.
void ZakoAI_Type18_Update_8013EFF8(Zako *actor) {
    s32 state;
    Zako *other;
    u8 tmp;
    s32 phase;
    s32 frame;

    other = &D_800E6A20_zako[actor->parent];

    if (!((actor->flags.w >> 3) & 1)) {
        actor->shadowSize = 0x32;
        actor->turnSpeed = 0x44;
        actor->state = 1;
        actor->anim = 0;
        actor->animFrame = ((AnimEntry *)actor->animTable)->start;
        Zako_SetTypeModel_80052058(actor, 0xB2);
        actor->posX = other->posX;
        actor->posZ = other->posZ;
        actor->posY = other->posY - 0x96;
        actor->unk8F = 0;
        actor->size = 0xA;
        Obj_TurnToward_8005687C(actor,
                      (s16) ((u16) D_800EC2A0_player.posX - (u16) actor->posX),
                      (s16) ((u16) D_800EC2A0_player.posZ - (u16) actor->posZ),
                      0, 0x1000);
        Obj_PlaySE_80055424(actor, 0xB6);
        actor->flags.w |= 8;
    }

    state = actor->state;
    switch (state) {
    case 1:
        Zako_TurnToPlayer_8005698C(actor);
        tmp = actor->unk8F;
        actor->unk8F = tmp + 2;
        ZakoAI_Type18_EmergeEffect_8013ECA8(actor, (u8) (tmp + 1));
        ZakoAI_Type18_EmergeModels_8013EF94(actor);

        if (actor->animFrame >= ((AnimEntry *)actor->animTable)[actor->anim].end) {
            actor->state = 4;
            actor->anim = state;
            frame = ((AnimEntry *)actor->animTable)[1].start;
            actor->unkA8 = 0;
            actor->flags.w |= 0x10000;
            actor->animFrame = frame;
            ((void (*)(Zako *, s32, s32))Obj_Countdown_800558AC)(actor, 0x14, frame);
            Zako_SetTypeModel_80052058(actor, 0xB0);
        }
        break;
    case 4:
        ZakoAI_Type18_Fly_8013EEF4(actor, 1, 1);
        ZakoAI_Type18_CheckRange_8013EE30(actor, other);
        break;
    case 6:
        if (actor->unkA8 != 0) {
            ZakoAI_Type18_Fly_8013EEF4(actor, 0,
                          actor->animFrame < ((AnimEntry *)actor->animTable)[actor->anim].start + 0x2A);
        } else {
            Zako_TurnToPlayer_8005698C(actor);
        }

        ZakoAI_Type18_AttackHit_8013ED00(actor, (s32)other);
        ZakoAI_Type18_CheckRange_8013EE30(actor, other);

        if (actor->animFrame >= ((AnimEntry *)actor->animTable)[actor->anim].end) {
            actor->state = 5;
            actor->anim = 1;
            actor->animFrame = ((AnimEntry *)actor->animTable)[1].start;
        }
        break;
    case 5:
        phase = (actor->unk8F + 1) % 4;
        actor->unk8F = phase;

        switch ((u8) phase) {
        case 0:
            actor->size = 0xA;
            Zako_SetTypeModel_80052058(actor, 0xB0);
            break;
        case 1:
            Zako_SetTypeModel_80052058(actor, 0xB1);
            break;
        case 2:
            Zako_SetTypeModel_80052058(actor, 0xB2);
            break;
        case 3:
            Zako_Kill_80051EB8(actor, 0);
            other->flags.w |= 1;
            break;
        }
        break;
    }
}

// ---- Zako type 0x60 -------------------------------------------------------

void ZakoAI_Type60_InitDebris_8013F380(void) {
    s32 i;
    s16 scale;
    s16 mode;

    if (Zako_AddFrameHook_800575A8(&ZakoAI_Type60_UpdateDebris_8013F618) == 1) {
        i = 0;
        scale = 0x1000;
        mode = 3;

        for (; i < 0x10; i++) {
            Zako_SetTypeModel_80052058((Zako *)&D_80142C40_type60Debris[i], 0xB5);
            Zako_GetAnimTable_800520C8(&D_80142C40_type60Debris[i], 0xB5);
            D_80142C40_type60Debris[i].animFrame = 0;
            D_80142C40_type60Debris[i].unk62 = 0;
            D_80142C40_type60Debris[i].unk60 = 0;
            D_80142C40_type60Debris[i].unk64 = scale;
            D_80142C40_type60Debris[i].unk66 = mode;
        }
    }
}

void ZakoAI_Type60_BurstDebris_8013F418(Zako *s) {
    ZakoDebris *p;
    s32 i;

    for (i = 0; i < 16; i++) {
        p = &D_80142C40_type60Debris[i];
        p->posX = s->posX;
        p->posY = s->posY;
        p->posZ = s->posZ;
        p->velX = (RND() - 128) / 8;
        p->velZ = (RND() - 128) / 8;
        p->velY = -RND() / 5 - 32;
        p->spinX = ((RND() & 0xF) * 4096) / 360;
        p->spinY = ((RND() & 0xF) * 4096) / 360;
        p->spinZ = ((RND() & 0xF) * 4096) / 360;
        p->rotZ = 0;
        p->rotY = 0;
        p->rotX = 0;
        p->life = 30;
        p->owner = s->slot;
        p->floorY = s->posY - 50;
        p->scale = 4096 / (i % 4 + 1);
    }
}

void ZakoAI_Type60_UpdateDebris_8013F618(void) {
    VECTOR scale;
    SVECTOR pos;
    ZakoDebris *base;
    ZakoDebris *p;
    s32 i;
    s16 s;

    base = D_80142C40_type60Debris;

    for (i = 0; i < 16; i++) {
        p = &base[i];
        if (p->life == 0) {
            continue;
        }

        p->life--;
        p->posX += p->velX;
        p->posY += p->velY;
        p->posZ += p->velZ;
        p->velY += 7;

        if (p->floorY < p->posY) {
            p->posY = p->floorY;
            p->velY = -(p->velY / 2);
            pos.vx = p->posX;
            pos.vy = p->posY;
            pos.vz = p->posZ;
        }

        p->rotX = (p->rotX + p->spinX) % 4096;
        p->rotY = (p->rotY + p->spinY) % 4096;
        p->rotZ = (p->rotZ + p->spinZ) % 4096;

        if (Obj_IsOffscreen_80051430(&p->posX, 0, 0) == 0) {
            RotMatrixYXZ(&p->rotX, p->boneMats);
            s = p->scale;
            scale.vz = s;
            scale.vy = s;
            scale.vx = s;
            ScaleMatrix(p->boneMats, &scale);
            Model_PoseBones_800157A0(p, 3);
            Model_ProjectVerts_80016A80(p);
            Model_DrawEnvOrLit_80016EDC((BigElem *)D_800EC410_game.db[D_800EC410_game.bufIdx].ot, ((u8 *)&D_800E7DC0_projVerts), p);
        }
    }
}

void ZakoAI_Type60_CheckHit_8013F818(Zako *z) {
    if ((z->contact >> 28) == 0xB) {
        if ((Collision_GetShape_800721D0((u16)z->contact & 0xFFF)->unk24 & 0xFF00) != 0xD00) {
            Obj_PlaySE_80055424(z, 0x15);
            ZakoAI_Type60_BurstDebris_8013F418(z);
            Zako_Defeat_80051F3C(z);
            Obj_PlaySE_80055424(z, 0x69);
            z->life = 0;
        }
    }
}

// ZAKO type 0x60 (level 27): when Spike is within 0x600 (xz) it plays anim 1 and at its end spawns a type 0x18, then waits until the 0x18 re-arms it (flag bit 0). It is set up with life 6, but any attack-shape contact (kind 0xB) whose shape's unk24 & 0xFF00 is not 0xD00 sets life 0 and breaks it into 16 model-0xB5 pieces (SE 0x15, 0x69).
void ZakoAI_Type60_Update_8013F894(Zako *z) {
    s32 state;
    s32 angle;

    if (((z->flags.w >> 3) & 1) == 0) {
        z->shadowSize = 0x32;
        z->turnSpeed = 0x5B;
        z->size = 5;
        z->radius = 0x50;
        z->height = 0xE6;
        z->life = 6;
        z->weight = 9;
        z->drops = 1;
        z->flags.w &= ~1;
        angle = z->heading + 0x800;
        z->flags.w &= ~0x1000;
        z->heading = angle % 0x1000;
        z->dir.vx = rcos(z->heading);
        z->dir.vz = rsin(z->heading);
        ZakoAI_Type60_InitDebris_8013F380();
        z->anim = 0;
        z->animFrame = ((AnimFrame *)z->animTable)[0].start;
        z->flags.w |= 8;
    }

    Zako_EmptyStub_80058154(z, z->radius);
    state = z->state;
    switch (state) {
    case 1:
        if (Player_WithinXZ_80057114(z->posX, z->posZ, 0x600) != 0) {
            z->state = 2;
            z->anim = state;
            z->animFrame = ((AnimFrame *)z->animTable)[1].start;
        }
        break;
    case 2:
        if (z->animFrame >= ((AnimFrame *)z->animTable)[z->anim].end) {
            z->state = 3;
            z->anim = 0;
            z->animFrame = ((AnimFrame *)z->animTable)[0].start;
            Zako_SpawnType_80056BE4(0x18, 0, z->slot);
            z->flags.w &= ~1;
        }
        break;
    case 3:
        if (z->flags.w & 1) {
            z->state = 1;
        }
        break;
    }

    ZakoAI_Type60_CheckHit_8013F818(z);
}

// ---- Specter Land ---------------------------------------------------------

s32 SpecterLand_RideGetNode_8013FA8C(void **outNode, void **arg1) {
    RoomObj *obj;
    s16 idx;

    obj = &D_800EC410_game.roomObjs[RoomObj_Kind13Index_80088A84()];
    if (((u8)obj->kind) != 0xD) {
        return 0;
    }

    idx = obj->unk22;
    if (idx < 0) {
        return 0;
    }

    *outNode = (u8 *)D_800EC410_game.pathNodes + idx * 0x10;
    *arg1 = &obj->unk32;
    return 1;
}

// Pause hook (level 0x1B only): resume 0 mutes the ride loops 0xAD/0xAE/0xAC, resume 1 restores them.
s32 SpecterLand_PauseRideSounds_8013FB20(s32 resume) {
    if (resume == 0) {
        if (D_801434C0_rideLoopSE_50AD.handle >= 0) {
            Sound_ScaleSEVolume_80087C7C(0xAD, D_801434C0_rideLoopSE_50AD.handle, 0, 0x3C);
        }

        if (D_801434C4_rideLoopSE_50AE.handle >= 0) {
            Sound_ScaleSEVolume_80087C7C(0xAE, D_801434C4_rideLoopSE_50AE.handle, 0, 0x3C);
        }

        if (D_801434C8_boardSE.handle >= 0) {
            Sound_ScaleSEVolume_80087C7C(0xAC, D_801434C8_boardSE.handle, 0, 0x3C);
        }
    } else {
        if (D_801434C0_rideLoopSE_50AD.handle >= 0) {
            Sound_ScaleSEVolume_80087C7C(0xAD, D_801434C0_rideLoopSE_50AD.handle, 1, 1);
        }

        if (D_801434C4_rideLoopSE_50AE.handle >= 0) {
            Sound_ScaleSEVolume_80087C7C(0xAE, D_801434C4_rideLoopSE_50AE.handle, 1, 1);
        }

        if (D_801434C8_boardSE.handle >= 0) {
            Sound_ScaleSEVolume_80087C7C(0xAC, D_801434C8_boardSE.handle, 1, 1);
        }
    }

    return 0;
}

// Kind-13 room object setup (from RoomObjs_Init). Rooms 0x49, 0x4A and 0x4B (entrance 0) start already riding. Clears the ride state block D_800E7940_rideCar and reads the 'P'/'S'/'E' markers.
s32 SpecterLand_RideInit_8013FC00(s32 objIdx) {
    s16 handle;

    if (D_800EC410_game.transitionReq.b == 1) {
        D_801434C0_rideLoopSE_50AD.handle = -1;
        D_801434C0_rideLoopSE_50AD.active = 0;
        D_801434C4_rideLoopSE_50AE.handle = -1;
        D_801434C4_rideLoopSE_50AE.active = 0;
        ((Pair *)&D_800B4E70_rideSEPitch)->prevPitch = 0x1000;
        ((Pair *)&D_800B4E70_rideSEPitch)->pitch = 0x1000;
        D_800E7940_rideCar.prevDist = 0;
        D_800E7940_rideCar.dist = 0;
    } else {
        handle = Sound_FindLoopHandle_80088358(0x50AD);
        D_801434C0_rideLoopSE_50AD.handle = handle;
        if (handle >= 0) {
            D_801434C0_rideLoopSE_50AD.active = 1;
        } else {
            D_801434C0_rideLoopSE_50AD.active = 0;
        }

        handle = Sound_FindLoopHandle_80088358(0x50AE);
        D_801434C4_rideLoopSE_50AE.handle = handle;
        if (handle >= 0) {
            D_801434C4_rideLoopSE_50AE.active = 1;
        } else {
            D_801434C4_rideLoopSE_50AE.active = 0;
        }
    }

    D_801434C8_boardSE.handle = -1;
    D_801434C8_boardSE.active = 0;

    if ((D_800EC410_game.room == 0x49) || (D_800EC410_game.room == 0x4A) ||
        ((D_800EC410_game.room == 0x4B) && (D_800EC410_game.entrance == 0))) {
        D_800EC410_game.playerMode = 2;

        if (D_801434C0_rideLoopSE_50AD.handle < 0) {
            D_801434C0_rideLoopSE_50AD.handle = Sound_PlayLoopedAddSlot_80088590(0, 0x50AD);
            D_801434C0_rideLoopSE_50AD.active = 1;
        }

        if (D_801434C4_rideLoopSE_50AE.handle < 0) {
            D_801434C4_rideLoopSE_50AE.handle = Sound_PlayLoopedAddSlot_80088590(0, 0x50AE);
            D_801434C4_rideLoopSE_50AE.active = 1;
        }
    }

    D_801434CC_crashed = 0;
    D_801434CE_crashPitch = 0;
    D_800EC410_game.roomObjs[objIdx].unk32 = D_800EC410_game.roomObjs[objIdx].phase;
    D_801434D0_crashRoll = 0;
    D_800EC410_game.roomObjs[objIdx].unk34 = 0;
    D_801434D2_noHop = 0;
    D_800EC410_game.roomObjs[objIdx].unk36 = 0;
    D_800E7940_rideCar.offX = 0;
    D_800E7940_rideCar.offY = 0;
    D_800E7940_rideCar.offZ = 0;
    D_800E7940_rideCar.driftX = 0;
    D_800E7940_rideCar.velY = 0;
    D_800E7940_rideCar.driftZ = 0;
    D_800E7940_rideCar.pitch = 0;
    D_800E7940_rideCar.markS = 0;
    D_800E7940_rideCar.markE = 0xFFFF;
    D_800E7940_rideCar.branchState = -1;
    ((void (*)(RoomObj *, s32 *, RideCar *, void *))SpecterLand_RideReadMarkers_801409E8)(&D_800EC410_game.roomObjs[objIdx], &D_800E7940_rideCar.branchStart, &D_800E7940_rideCar, (u8 *)&D_800EC410_game + 0x8000);
    return 0;
}

// Kind-13 room object update (D_800B3404_roomObjHandlers[13]). unk22 = current path node, unk32 = node counter, unk36 = mode (0 ride, 1 fall + death, 2 fall, 3 stopped, 4 running empty). D_800E7940_rideCar: +0/+4/+8 x/z/y offset, +0xC/+0x10 drift, +0x14 vertical speed, +0x18 pitch, +0x1C on-branch flag, +0x20.. marker values.
s32 SpecterLand_RideUpdate_8013FE4C(RideStepObj *o) {
    SVECTOR rot;
    MATRIX m1;
    MATRIX m2;
    Node *t;
    MATRIX *m;
    u16 x;
    u16 y;
    u16 z;

    if (o->node < 0) {
        return 0;
    }

    t = &((Node *)D_800EC410_game.pathNodes)[o->node];
    x = t->x + D_800E7940_rideCar.offX;
    y = t->y + D_800E7940_rideCar.offY;
    z = t->z + D_800E7940_rideCar.offZ;

    if (o->model >= 0) {
        D_800B4E24_roomModels[o->model].posX = x;
        D_800B4E24_roomModels[o->model].posY = y;
        D_800B4E24_roomModels[o->model].posZ = z;

        if ((*D_800B4E24_roomModels[o->model].model & 0xF) == 3) {
            if (o->rideMode != 4) {
                D_800EC2A0_player.posX = (s16)x;
                D_800EC2A0_player.posY = (s16)y;
                D_800EC2A0_player.posZ = (s16)z;
            }

            rot.vx = ((-t->rx / 100) << 12) / 360;
            rot.vy = ((-t->ry / 100) << 12) / 360;
            rot.vz = ((-t->rz / 100) << 12) / 360;
            m = (MATRIX *)D_800B4E24_roomModels[o->model].rotOrMtx;
            RotMatrixZYX(&rot, m);
            rot.vx = 0;
            rot.vy = 0;
            rot.vz = 0;

            if (D_801434CC_crashed == 0) {
                if (D_800E7940_rideCar.velY != 0) {
                    rot.vz = ((D_800E7940_rideCar.velY * 30 / 128) << 12) / 360;
                }

                if (D_800E7940_rideCar.pitch != 0) {
                    rot.vx = D_800E7940_rideCar.pitch;
                }
            } else {
                rot.vz = (D_801434D0_crashRoll << 12) / 360;
                rot.vx = (D_801434CE_crashPitch << 12) / 360;
                D_801434D0_crashRoll += 30;
                D_801434CE_crashPitch += 10;
            }

            RotMatrixZYX(&rot, &m1);
            MulMatrix2(m, &m1);
            m2.m[2][2] = 0x1000;
            m2.m[0][0] = 0x1000;
            m2.m[0][1] = 0;
            m2.m[2][0] = 0;
            m2.m[0][2] = 0;
            m2.m[1][0] = 0;
            m2.m[1][2] = 0;
            m2.m[2][1] = D_800E7958_rideCarPitch * 6;
            m2.m[1][1] = 0x1000 - abs(D_800E7958_rideCarPitch * 2);
            MulMatrix(&m1, &m2);
            *m = m1;

            if (o->rideMode != 4) {
                Player_SetRootMatrix_80066E0C(m, 0, -o->sizeY, 0);
            }
        }
    }

    o->x = x;
    o->y = y;
    o->z = z;
    o->areaMask = RoomObj_AreaMask_80088ACC(o);

    switch (o->rideMode) {
    case 0:
    case 4:
        SpecterLand_RideStep_80140430(o);
        return 0;
    case 1:
        SpecterLand_RideFall_801408CC(o);
        return 0;
    case 2:
        ((void (*)(RideStepObj *))SpecterLand_RideFallStep_80140988)(o);
        break;
    case 3:
        break;
    }

    return 0;
}

s32 SpecterLand_RideStop_801402D8(EntityA *e, s32 unused) {
    e->rideMode = 3;
    e->flags = (e->flags & 0xFFF0) | 1;
    return 0;
}

// Also zeroes the ride car's offsets, drift, velY and pitch.
s32 SpecterLand_RideStopSounds_801402F8(void) {
    ((s32 (*)(s32, s32))Sound_StopLoop_800881A8)(0x50AD, D_801434C0_rideLoopSE_50AD.handle);
    D_801434C0_rideLoopSE_50AD.active = 0;
    ((s32 (*)(s32, s32))Sound_StopLoop_800881A8)(0x50AE, D_801434C4_rideLoopSE_50AE.handle);
    D_801434C4_rideLoopSE_50AE.active = 0;
    D_800E7940_rideCar.offX = 0;
    D_800E7940_rideCar.offY = 0;
    D_800E7940_rideCar.offZ = 0;
    D_800E7940_rideCar.driftX = 0;
    D_800E7940_rideCar.velY = 0;
    D_800E7940_rideCar.driftZ = 0;
    D_800E7940_rideCar.pitch = 0;
    return 0;
}

s16 SpecterLand_RideRunEmpty_80140374(Entity *e) {
    e->rideMode = 4;
    e->flags = (e->flags & 0xFFF0) | 2;
    D_801434C0_rideLoopSE_50AD.handle = Sound_PlayLoopedAddSlot_80088590(0, 0x50AD);
    D_801434C0_rideLoopSE_50AD.active = 1;
    D_801434C4_rideLoopSE_50AE.handle = Sound_PlayLoopedAddSlot_80088590(0, 0x50AE);
    D_801434C4_rideLoopSE_50AE.active = 1;
    D_800E7940_rideCar.offX = 0;
    D_800E7940_rideCar.offY = 0;
    D_800E7940_rideCar.offZ = 0;
    D_800E7940_rideCar.driftX = 0;
    D_800E7940_rideCar.velY = 0;
    D_800E7940_rideCar.driftZ = 0;
    D_800E7940_rideCar.pitch = 0;
    D_800E7940_rideCar.prevDist = 0;
    D_800B4E70_rideSEPitch[0] = 0x1000;
    D_800B4E70_rideSEPitch[1] = 0x1000;
    return D_801434C0_rideLoopSE_50AD.handle;
}

// One node per frame. An R1/R2 press while riding (moveY < 0, set by RidePlayerUpdate) hops the car unless noHop is set or the car runs empty (mode 4): y offset -0x80 then gravity 0x10/frame, loops 0x50AD/0x50AE stop in the air and restart on landing (SE 0x19, Camera_Shake). Being in the air while the node counter is within branchStart..branchStart+15 (the 'P' marker) takes the branch track, whose end returns to the marker's branchReturn node.
s32 SpecterLand_RideStep_80140430(RideStepObj *o) {
    RideStepNode *cur;
    RideStepNode *nxt;
    s32 d;
    s32 n;
    s32 i;

    if (D_80142C3E_vibeLength == 0) {
        D_80142C3C_vibeStrength = 0x6E;
        D_80142C3E_vibeLength = 2;
    } else {
        D_80142C3C_vibeStrength = 0;
        D_80142C3E_vibeLength--;
    }

    i = o->node;
    cur = &((RideStepNode *)D_800EC410_game.pathNodes)[i];
    nxt = &((RideStepNode *)D_800EC410_game.pathNodes)[o->node = cur->next];
    o->nodeCounter++;

    if (D_800E7940_rideCar.branchState == -1) {
        if (nxt->duration <= 0) {
            o->nodeCounter = 0;
        } else if ((s16)o->nodeCounter >= D_800E7940_rideCar.branchStart && D_800E7940_rideCar.branchStart + 15 >= (s16)o->nodeCounter &&
                   D_800E7940_rideCar.branchStart >= 0 && D_800E7940_rideCar.offY != 0) {
            D_80142C3C_vibeStrength = 0xF0;
            D_80142C3E_vibeLength = 5;
            o->node = D_800E7940_rideCar.branchNode;
            D_800E7940_rideCar.branchState = 0;
        }
    } else if (nxt->duration <= 0) {
        D_80142C3C_vibeStrength = 0xF0;
        o->node = D_800E7940_rideCar.branchReturn;
        D_800E7940_rideCar.branchState = -1;
        D_80142C3E_vibeLength = 5;
        d = (s16)(((RideStepNode *)D_800EC410_game.pathNodes)[o->node].y - ((RideStepNode *)D_800EC410_game.pathNodes)[i].y);
        if (d > 0) {
            D_800E7940_rideCar.offY -= d;
        }
    }

    if (D_801434C0_rideLoopSE_50AD.active != 0 && D_800E7940_rideCar.offY == 0) {
        n = SquareRoot0((cur->x - nxt->x) * (cur->x - nxt->x) + (cur->y - nxt->y) * (cur->y - nxt->y) +
                          (cur->z - nxt->z) * (cur->z - nxt->z));
        D_800E7940_rideCar.dist = n;
        ((Pair *)&D_800B4E70_rideSEPitch)->pitch = ((Pair *)&D_800B4E70_rideSEPitch)->prevPitch + (n - D_800E7940_rideCar.prevDist) * 12;
        if (((Pair *)&D_800B4E70_rideSEPitch)->pitch >= 0x2000) {
            ((Pair *)&D_800B4E70_rideSEPitch)->pitch = 0x1FFF;
        }

        if (((Pair *)&D_800B4E70_rideSEPitch)->pitch < 0) {
            ((Pair *)&D_800B4E70_rideSEPitch)->pitch = 0;
        }

        if (((Pair *)&D_800B4E70_rideSEPitch)->prevPitch != ((Pair *)&D_800B4E70_rideSEPitch)->pitch) {
            Sound_SetSEPitch_80087D00(0xAD, D_801434C0_rideLoopSE_50AD.handle, ((Pair *)&D_800B4E70_rideSEPitch)->pitch);
        }

        D_800E7940_rideCar.prevDist = D_800E7940_rideCar.dist;
        ((Pair *)&D_800B4E70_rideSEPitch)->prevPitch = ((Pair *)&D_800B4E70_rideSEPitch)->pitch;
    }

    if (D_800E7940_rideCar.offY < 0) {
        D_80142C3C_vibeStrength = 0;
        D_800E7940_rideCar.velY += 0x10;
        D_800E7940_rideCar.offY += D_800E7940_rideCar.velY;
        if (D_800E7940_rideCar.offY >= 0) {
            D_800E7940_rideCar.offY = 0;
            D_800E7940_rideCar.velY = 0;

            if (D_801434C0_rideLoopSE_50AD.active == 0) {
                D_801434C0_rideLoopSE_50AD.handle = Sound_PlayLoopedAddSlot_80088590(0, 0x50AD);
                Sound_SetSEPitch_80087D00(0xAD, D_801434C0_rideLoopSE_50AD.handle, ((Pair *)&D_800B4E70_rideSEPitch)->pitch);
                D_801434C0_rideLoopSE_50AD.active = 1;
                ((Pair *)&D_800B4E70_rideSEPitch)->prevPitch = 0x1000;
                ((Pair *)&D_800B4E70_rideSEPitch)->pitch = 0x1000;
                D_800E7940_rideCar.prevDist = 0;
            }

            if (D_801434C4_rideLoopSE_50AE.active == 0) {
                D_801434C4_rideLoopSE_50AE.handle = Sound_PlayLoopedAddSlot_80088590(0, 0x50AE);
                D_801434C4_rideLoopSE_50AE.active = 1;
            }

            Camera_Shake_80048A20(0);
            Sound_PlaySE_800878D0(0x19);
            D_80142C3C_vibeStrength = 0xF0;
            D_80142C3E_vibeLength = 5;
        }
    } else if (D_800EC2D4_playerMoveY < 0 && D_801434D2_noHop == 0 && o->rideMode != 4) {
        D_800E7940_rideCar.velY = -0x80;
        D_800E7940_rideCar.offY = -0x80;

        if (D_801434C0_rideLoopSE_50AD.active != 0) {
            Sound_StopLoop_800881A8(0x50AD, D_801434C0_rideLoopSE_50AD.handle);
            D_801434C0_rideLoopSE_50AD.active = 0;
        }

        if (D_801434C4_rideLoopSE_50AE.active != 0) {
            Sound_StopLoop_800881A8(0x50AE, D_801434C4_rideLoopSE_50AE.handle);
            D_801434C4_rideLoopSE_50AE.active = 0;
        }
    } else {
        D_800E7940_rideCar.offY = 0;
    }

    if (D_80142C3C_vibeStrength > 0 && D_800EC410_game.playerMode == 2) {
        Pad_Vibrate_8001418C(1, D_80142C3C_vibeStrength, D_80142C3E_vibeLength);
    }

    if (o->rideMode != 4) {
        D_800EC2D4_playerMoveY = 0;
    }

    return 0;
}

s32 SpecterLand_RideFall_801408CC(RideStepObj *self) {
    Pad_Vibrate_8001418C(0, 1, 2);
    D_800E7940_rideCar.velY += 0x10;
    D_800E7940_rideCar.offY += D_800E7940_rideCar.velY;
    D_800E7940_rideCar.offX += D_800E7940_rideCar.driftX / 2;
    D_800E7940_rideCar.offZ += D_800E7940_rideCar.driftZ / 2;

    if (D_800E7940_rideCar.offY >= 0x801) {
        Game_Transition_8005D130(0xA, D_800EC410_game.room, D_800EC410_game.entrance);
        self->rideMode = 2;
    }

    return 0;
}

s32 SpecterLand_RideFallStep_80140988(void) {
    s32 vel;

    vel = D_800E7940_rideCar.velY + 0x10;
    D_800E7940_rideCar.offY = D_800E7940_rideCar.offY + vel;
    D_800E7940_rideCar.velY = vel;
    D_800E7940_rideCar.offX = D_800E7940_rideCar.offX + (D_800E7940_rideCar.driftX / 2);
    D_800E7940_rideCar.offZ = D_800E7940_rideCar.offZ + (D_800E7940_rideCar.driftZ / 2);
    return 0;
}

s32 SpecterLand_RideReadMarkers_801409E8(Arg *obj, s32 *out) {
    s16 i;
    RideReadMarkersNode *n;

    out[0] = -1;
    out[1] = -1;
    out[2] = -1;
    out[3] = -1;
    out[4] = 0xFFFF;
    i = obj->link;
    if (i < 0) {
        return 0;
    }

    do {
        n = &((Glob *)&D_800F4410_gameHi)->links[i];
        if (n->type == 7) {
            if (n->letter == 'P') {
                out[0] = n->unk6;
                out[1] = n->unk8;
                out[2] = n->unkA;
            } else if (n->letter == 'S') {
                out[3] = n->unk4;
            } else if (n->letter == 'E') {
                out[4] = n->unk4;
            }
        }

        i = n->next;
    } while (i >= 0);

    return 0;
}

// ---- Mechanisms -----------------------------------------------------------

s32 Mechanism_RideTripInit_80140AC4(Mechanism *self) {
    SVECTOR rot;
    RoomObj *obj;
    RideStepNode *node;
    s32 i;

    obj = &D_800EC410_game.roomObjs[self->roomObj];
    self->unk6 = 0;

    if (D_800EC410_game.entrance == 0) {
        D_801434C0_rideLoopSE_50AD.handle = -1;
        D_801434C0_rideLoopSE_50AD.active = 0;
        D_801434C4_rideLoopSE_50AE.handle = -1;
        D_801434C4_rideLoopSE_50AE.active = 0;
        obj->flags = (obj->flags & 0xFFF0) | 1;
        self->state = 0;
        i = 0;
        self->unkC = obj->unk22;

        if (self->unkA > 0) {
            do {
                node = &((RideStepNode *)D_800EC410_game.pathNodes)[obj->unk22];
                obj->unk22 = node->next;
                i++;
            } while (i < self->unkA);
        }

        D_800B4E24_roomModels[obj->model].posX = node->x;
        D_800B4E24_roomModels[obj->model].posY = node->y;
        D_800B4E24_roomModels[obj->model].posZ = node->z;
        obj->x = node->x;
        obj->y = node->y;
        obj->z = node->z;
        rot.vx = -(node->rx << 12) / 36000;
        rot.vy = -(node->ry << 12) / 36000;
        rot.vz = -(node->rz << 12) / 36000;
        RotMatrixZYX(&rot, (MATRIX *)D_800B4E24_roomModels[obj->model].rotOrMtx);
    } else {
        self->state = 2;
        obj->unk22 = self->unkC;
        D_800EC410_game.playerMode = 2;

        if (D_801434C0_rideLoopSE_50AD.handle < 0) {
            D_801434C0_rideLoopSE_50AD.handle = Sound_PlayLoopedAddSlot_80088590(0, 0x50AD);
            D_801434C0_rideLoopSE_50AD.active = 1;
        }

        if (D_801434C4_rideLoopSE_50AE.handle < 0) {
            D_801434C4_rideLoopSE_50AE.handle = Sound_PlayLoopedAddSlot_80088590(0, 0x50AE);
            D_801434C4_rideLoopSE_50AE.active = 1;
        }
    }

    return 0;
}

s32 Mechanism_RideTripUpdate_80140D18(Ent *e) {
    RoomObj *s;
    s16 idx;

    idx = e->roomObj;
    s = &D_800EC410_game.roomObjs[idx];

    switch (e->state) {
    case 0:
        if (D_800EC2F8_playerFloorObj == idx) {
            D_800EC410_game.playerMode = 2;
            s->unk36 = 0;
            s->flags = (s->flags & 0xFFF0) | 2;
            e->state = 1;
            D_801434C8_boardSE.handle = Sound_PlayLooped_800879B8(0, 0xAC);
            D_801434C8_boardSE.active = 1;
            D_801434C0_rideLoopSE_50AD.handle = Sound_PlayLoopedAddSlot_80088590(0, 0x50AD);
            D_801434C0_rideLoopSE_50AD.active = 1;
            D_801434C4_rideLoopSE_50AE.handle = Sound_PlayLoopedAddSlot_80088590(0, 0x50AE);
            D_801434C4_rideLoopSE_50AE.active = 1;
            D_800B4E70_rideSEPitch[0] = 0x1000;
            D_800B4E70_rideSEPitch[1] = 0x1000;
            D_800E7940_rideCar.prevDist = 0;
            D_800E7940_rideCar.dist = 0;
            e->timer = 0;
        }
        break;
    case 1:
        e->timer = e->timer + 1;
        if ((s16)e->timer >= 0x21) {
            Sound_StopSE_80088144(0xAC, D_801434C8_boardSE.handle);
            D_801434C8_boardSE.active = 0;
            D_801434C8_boardSE.handle = -1;
            e->state = 2;
        }
        break;
    case 2:
        if (s->unk22 == e->stopOfs + e->startNode) {
            e->state = 3;
            ((void (*)(RoomObj *))SpecterLand_RideStop_801402D8)(s);
            SpecterLand_RideStopSounds_801402F8();
            Player_SetMode_8007B3D4(0);
            D_800EC2A0_player.posX = s->x;
            D_800EC2A0_player.posY = s->y - s->sizeY;
            D_800EC2A0_player.posZ = s->z;
            D_800EC2A0_player.moveX = 0;
            D_800EC2A0_player.moveY = 0;
            D_800EC2A0_player.moveZ = 0;
        }
        break;
    case 3:
        if (D_800EC2F8_playerFloorObj != idx) {
            e->state = 0;
        }
        break;
    }

    return 0;
}

s32 Mechanism_RideArriveInit_80140F30(Mechanism *self) {
    RoomObj *e;
    s16 idx;

    e = &D_800EC410_game.roomObjs[self->roomObj];

    if (D_800EC410_game.entrance == 0) {
        self->state = 0;
        e->flags = (e->flags & 0xFFF0) | 2;
    } else {
        self->state = 5;
        idx = e->model;
        if (idx >= 0) {
            D_800B4E24_roomModels[idx].areaMask = 0;
        }

        SpecterLand_RideStop_801402D8((EntityA *)e, idx);
        SpecterLand_RideStopSounds_801402F8();
    }

    self->unk6 = 0;
    return 0;
}

s32 Mechanism_RideArriveUpdate_80140FE0(Actor* actor) {
    RoomObj* entry = &D_800EC410_game.roomObjs[actor->index];

    switch (actor->state) {
    case 0:
        if (actor->start != entry->unk32) break;
        actor->state=1;
        ((void (*)(RoomObj*))SpecterLand_RideStop_801402D8)(entry);
        SpecterLand_RideStopSounds_801402F8();
        Player_SetMode_8007B3D4(0);
        D_800EC2A0_player.posX=entry->x;
        D_800EC2A0_player.posY=entry->y-entry->sizeY;
        D_800EC2A0_player.posZ=entry->z;
        D_800EC2A0_player.moveX=0;
        D_800EC2A0_player.moveY=0;
        D_800EC2A0_player.moveZ=0;
        break;
    case 1:
        if (D_800EC2F8_playerFloorObj == actor->index) break;
        actor->state=3;
        actor->timer=0;
        actor->value=SpecterLand_RideRunEmpty_80140374((Entity *)entry);
        break;
    case 3:
        if (actor->end != entry->unk32) break;
        actor->state=4;

        if (entry->model >= 0) D_800B4E24_roomModels[entry->model].areaMask=0;
        ((void (*)(RoomObj*))SpecterLand_RideStop_801402D8)(entry);
        actor->timer=60;
        break;
    case 4:
        Sound_ScaleSEVolume_80087C7C(0xAD,D_801434C0_rideLoopSE_50AD.handle,actor->timer,60);
        Sound_ScaleSEVolume_80087C7C(0xAE,D_801434C4_rideLoopSE_50AE.handle,actor->timer,60);

        if (--actor->timer <= 0) {
            actor->state=5;
            SpecterLand_RideStopSounds_801402F8();
        }
        break;
    case 2:
    case 5: break;
    }

    return 0;
}

s32 Mechanism_RideMountInit_8014119C(RideMountInitActor *self) {
    RoomObj *obj;

    obj = D_800EC410_game.roomObjs + self->roomObj;
    self->timer = 0;
    obj->flags = (obj->flags & 0xFFF0) | 1;
    self->state = 0;
    return 0;
}

s32 Mechanism_RideMountUpdate_801411E8(Arg0 *self) {
    RoomObj *e;
    s16 idx;
    s16 state;
    s16 timer;

    idx = self->roomObj;
    state = self->state;
    e = D_800EC410_game.roomObjs + idx;

    if (state != 1) {
        if (state < 2) {
            if (state == 0) {
                if (D_800EC2F8_playerFloorObj == idx) {
                    D_800EC410_game.playerMode = 2;
                    e->flags = (e->flags & 0xFFF0) | 2;
                    self->state = 1;
                    D_801434C8_boardSE.handle = Sound_PlayLooped_800879B8(0, 0xAC);
                    D_801434C8_boardSE.active = 1;
                    D_801434C0_rideLoopSE_50AD.handle = Sound_PlayLoopedAddSlot_80088590(0, 0x50AD);
                    D_801434C0_rideLoopSE_50AD.active = 1;
                    D_801434C4_rideLoopSE_50AE.handle = Sound_PlayLoopedAddSlot_80088590(0, 0x50AE);
                    D_801434C4_rideLoopSE_50AE.active = 1;
                    ((Pair *)&D_800B4E70_rideSEPitch)->prevPitch = 0x1000;
                    ((Pair *)&D_800B4E70_rideSEPitch)->pitch = 0x1000;
                    D_800E7940_rideCar.prevDist = 0;
                    D_800E7940_rideCar.dist = 0;
                    self->timer = 0;
                }
            }
        }
    } else {
        timer = self->timer + 1;
        self->timer = timer;
        if (timer >= 0x21) {
            Sound_StopSE_80088144(0xAC, D_801434C8_boardSE.handle);
            D_801434C8_boardSE.active = 0;
            D_801434C8_boardSE.handle = -1;
            self->state = 2;
        }
    }

    return 0;
}

s32 Mechanism_LinkRunInit_8014134C(Mechanism *e) {
    RoomObj *obj;
    Mechanism *n;
    s32 idx;
    s16 model;

    obj = &D_800EC410_game.roomObjs[e->roomObj];
    obj->flags = (obj->flags & 0xFFF0) | 1;
    e->unk6 = 0;
    e->state = e->unk14;

    if (e->unk8 == 0) {
        model = obj->model;
        if (model >= 0) {
            D_800B4E24_roomModels[model].areaMask = 0;
        }
    }

    if (e->unk14 == 1) {
        model = obj->model;
        if (model >= 0) {
            D_800B4E24_roomModels[model].areaMask = 0xFFFF;
        }

        obj->flags = (obj->flags & 0xFFF0) | 2;
        idx = e->unkA;
        e->unkE = obj->x;
        e->unk10 = obj->y;
        e->unk12 = obj->z;

        while (idx >= 0) {
            n = &((LinkRunInitGlob *)&D_800F4410_gameHi)->mechanisms[idx];
            obj = &((LinkRunInitGlob *)&D_800F4410_gameHi)->roomObjs[n->roomObj];
            model = obj->model;
            if (model >= 0) {
                D_800B4E24_roomModels[model].areaMask = 0xFFFF;
            }

            idx = n->unkA;
        }
    }

    return 0;
}

s32 Mechanism_LinkRunTrigger_801414A0(LinkRunTriggerArg *self) {
    RoomObj *obj;
    Mechanism *node;
    s32 idx;

    if (self->roomObj < 0) {
        return 0;
    }

    EventCam_Start_8004D3BC(0);

    D_800EC410_game.freezeFlags = 7;
    obj = &D_800EC410_game.roomObjs[self->roomObj];
    self->state = 1;

    if (obj->model >= 0) {
        D_800B4E24_roomModels[obj->model].areaMask = 0xFFFF;
    }

    obj->flags = (obj->flags & 0xFFF0) | 2;
    self->prevX = obj->x;
    idx = self->linked;
    self->prevY = obj->y;
    self->prevZ = obj->z;

    if (idx >= 0) {
        do {
            node = &D_800EC410_game.mechanisms[idx];
            obj = &D_800EC410_game.roomObjs[node->roomObj];
            if (obj->model >= 0) {
                D_800B4E24_roomModels[obj->model].areaMask = 0xFFFF;
            }

            idx = node->unkA;
        } while (idx >= 0);
    }

    return 0;
}

s32 Mechanism_RideObstacleInit_801415D4(Unk801415D4 *self) {
    self->timer = 0;
    return 0;
}

// An obstacle on the ride's track: when the node counter reaches unk8 while the car is less than 0x100 up (rideCarOffY >= -0xFF, so early in a hop it still hits) and the player is in control: Player_Damage(1), then SE 0x8B, or at 0 cookies Game_Transition(0xA), XA 0xD or 0xF and the crash (spinning car). Either way room object unkA's model is hidden with effect 0x102 and SE 0x4D/0x5F.
s32 Mechanism_RideObstacleUpdate_801415E0(Mechanism *self) {
    RoomObj *obj;
    s16 mdl;

    obj = &D_800EC410_game.roomObjs[self->roomObj];

    switch (self->state) {
    case 0:
        if ((obj->unk32 == self->unk8) && (D_800E7948_rideCarOffY >= -0xFF) && (Game_PlayerInControl_8005DCA8(&D_800EC410_game) != 0)) {
            Pad_Vibrate_8001418C(0, 1, 3);
            Camera_Shake_80048A20(1);
            Player_Damage_8005E720(1);

            if (D_800EC388_playerCookies <= 0) {
                self->state = 1;
                self->unk6 = 0;
                Game_Transition_8005D130(0xA, D_800EC410_game.room, D_800EC410_game.entrance);

                if (D_800EC410_game.frame & 1) {
                    Cd_PlayXA_80011F6C(0xD);
                } else {
                    Cd_PlayXA_80011F6C(0xF);
                }

                D_801434CC_crashed = 1;
                D_801434CE_crashPitch = 0;
                D_801434D0_crashRoll = 0;

                if (D_800E7940_rideCar.offY < 0) {
                    D_800E7940_rideCar.velY -= 0x80;
                } else {
                    D_800E7940_rideCar.velY = -0x80;
                    D_800E7940_rideCar.offY = -0x80;

                    if (D_801434C0_rideLoopSE_50AD.active != 0) {
                        Sound_StopLoop_800881A8(0x50AD, D_801434C0_rideLoopSE_50AD.handle);
                        D_801434C0_rideLoopSE_50AD.active = 0;
                    }

                    if (D_801434C4_rideLoopSE_50AE.active != 0) {
                        Sound_StopLoop_800881A8(0x50AE, D_801434C4_rideLoopSE_50AE.handle);
                        D_801434C4_rideLoopSE_50AE.active = 0;
                    }
                }
            } else {
                Sound_PlaySE_800878D0(0x8B);
            }

            obj = &D_800EC410_game.roomObjs[self->unkA];
            mdl = obj->model;
            if (mdl >= 0) {
                D_800B4E24_roomModels[mdl].areaMask = 0;
                Effect_Spawn_80069918(0x102, obj);
                Sound_PlaySE_800878D0(0x4D);
                Sound_PlaySE_800878D0(0x5F);
            }
        }
        break;
    case 1:
        if ((++self->unk6 % 10) == 0) {
            Camera_Shake_80048A20(1);

            if (obj->model >= 0) {
                Effect_Spawn_80069918(0x102, obj);
                Sound_PlaySE_800878D0(0x4D);
                Sound_PlaySE_800878D0(0x5F);
            }
        }

        if (self->unk6 >= 0x1F) {
            self->state = 2;
        }

        if (D_800E7940_rideCar.offY == 0) {
            D_800E7940_rideCar.velY = -0x80;
            D_800E7940_rideCar.offY = -0x80;

            if (D_801434C0_rideLoopSE_50AD.active != 0) {
                Sound_StopLoop_800881A8(0x50AD, D_801434C0_rideLoopSE_50AD.handle);
                D_801434C0_rideLoopSE_50AD.active = 0;
            }

            if (D_801434C4_rideLoopSE_50AE.active != 0) {
                Sound_StopLoop_800881A8(0x50AE, D_801434C4_rideLoopSE_50AE.handle);
                D_801434C4_rideLoopSE_50AE.active = 0;
            }
        }
        break;
    case 2:
        if ((++self->unk6 % 10) == 0) {
            Camera_Shake_80048A20(1);

            if (obj->model >= 0) {
                Effect_Spawn_80069918(0x102, obj);
                Sound_PlaySE_800878D0(0x4D);
                Sound_PlaySE_800878D0(0x5F);
            }
        }

        if (D_800E7940_rideCar.offY == 0) {
            D_800E7940_rideCar.velY = -0x80;
            D_800E7940_rideCar.offY = -0x80;

            if (D_801434C0_rideLoopSE_50AD.active != 0) {
                Sound_StopLoop_800881A8(0x50AD, D_801434C0_rideLoopSE_50AD.handle);
                D_801434C0_rideLoopSE_50AD.active = 0;
            }

            if (D_801434C4_rideLoopSE_50AE.active != 0) {
                Sound_StopLoop_800881A8(0x50AE, D_801434C4_rideLoopSE_50AE.handle);
                D_801434C4_rideLoopSE_50AE.active = 0;
            }
        }
        break;
    }

    return 0;
}

// RoomObj (now RoomObj): model = 0x0E RoomObj.model; flags = 0x18 RoomObj.flags (bit 15 = collision off)
// Room 0x4A randomises its obstacles: keeps keepCount of the entryCount obstacle entries (spawn entries 1..entryCount); the others go to state 3 (which RideObstacleUpdate ignores) and their obstacleObj is hidden. The first loop indexes mechanisms with b[i] (still -1) instead of the new index, so its reset of state goes to entry -1.
s32 Mechanism_RandomObstaclesInit_801419AC(Ctrl *p) {
    s16 a[20];
    s16 b[20];
    s16 i;
    s16 j;
    s16 k;
    s16 r;
    E18 *e;
    RoomObj *t;

    for (i = 0; i < 20; i++) {
        b[i] = -1;
        a[i] = -1;
    }

    for (i = 0; i < p->entryCount; i++) {
        a[i] = i + 1;
        e = &D_800F4410_gameHi.mechanisms[b[i]];
        e->state = 0;
    }

    for (i = 0; i < p->entryCount - p->keepCount; i++) {
        r = ((u16)(D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1) >> 8) % (p->entryCount - i);
        k = 0;

        for (j = 0; j < p->entryCount; j++) {
            if (a[j] >= 0) {
                if (r == k) {
                    k = j;
                    break;
                }

                k++;
            }
        }

        b[i] = a[k];
        a[k] = -1;
    }

    for (i = 0; i < p->entryCount - p->keepCount; i++) {
        if (b[i] >= 0) {
            e = &D_800F4410_gameHi.mechanisms[b[i]];
            e->state = 3;

            if (e->obstacleObj >= 0) {
                t = &D_800F4410_gameHi.roomObjs[e->obstacleObj];
                t->flags |= 0x8000;

                if (t->model >= 0) {
                    D_800B4E24_roomModels[t->model].areaMask = 0;
                }
            }
        }
    }

    return 0;
}

s32 Mechanism_Nop_80141C68(void) {
    return 0;
}

int Mechanism_RideNoHopZone_80141C70(RideNoHopZoneArg *arg) {
    RoomObj *e;
    int val;

    e = D_800EC410_game.roomObjs + arg->roomObj;
    val = e->unk32;
    D_801434D2_noHop = 0;

    if ((val >= arg->start) && (arg->end >= val)) {
        D_801434D2_noHop = 1;
    }

    return 0;
}

s32 Mechanism_RideCueSE_80141CD4(Arg0 *self) {
    s16 idx;
    RoomObj *e;

    idx = self->roomObj;
    e = &D_800EC410_game.roomObjs[idx];
    if (e->unk32 == self->cueAt) {
        Sound_PlaySE_800878D0(0x78);
    }

    return 0;
}

s32 Mechanism_CountCutsceneInit_80141D30(Obj80141D30 *self) {
    s16 model;

    self->unk6 = 0;
    self->state = self->startState;

    if (Save_ProgressByte_8009648C(5) == 5) {
        model = self->model;
        if (model >= 0) {
            D_800B4E24_roomModels[model].areaMask = 0;
        }
    }

    return 0;
}

s32 Mechanism_CountCutsceneUpdate_80141D94(CountCutsceneUpdateActor *self) {
    s32 state;
    s32 link;
    s32 model;
    s32 t3;
    Mechanism *e;
    RoomObj *obj;

    if (D_800EC410_game.gameMode == 0x13) {
        return 0;
    }

    state = self->state;
    if (state != 4) {
        if (state < 5) {
            if (state >= 0) {
                e = &D_800EC410_game.mechanisms[self->watchEntry];
                if (e->unk16 >= self->threshold && D_800EC410_game.playerMode == 0) {
                    link = self->hideEntry;
                    self->state = 4;
                    self->unk6 = 0;

                    if (link >= 0) {
                        e = &D_800EC410_game.mechanisms[link];
                        obj = &D_800EC410_game.roomObjs[e->roomObj];
                        model = obj->model;
                        obj->flags |= 0x8000;

                        if (model >= 0) {
                            D_800B4E24_roomModels[model].areaMask = 0;
                        }
                    }

                    t3 = self->model;
                    if (t3 >= 0) {
                        D_800B4E24_roomModels[t3].areaMask = 0;
                    }

                    Sound_SetBGMVolume_80086488(2, 0x28);
                    Cutscene_Request_8009B890(5);
                }
            }
        }
    } else {
        if (Cutscene_IsActive_8009B880() == 0) {
            self->state = 5;
            Camera_SetAllZonesPersistent_8004BD2C();
            Sound_SetBGMVolume_80086488(0, 0);
        }
    }

    return 0;
}

s32 Mechanism_ZoneCutsceneInit_80141F08(ZoneCutsceneInitEntity *self) {
    s16 mdl;

    self->unk6 = 0;
    self->state = self->startState;

    if (Save_ProgressByte_8009648C(5) == 5) {
        mdl = self->model;
        if (mdl >= 0) {
            D_800B4E24_roomModels[mdl].areaMask = 0;
        }
    }

    return 0;
}

s32 Mechanism_ZoneCutsceneUpdate_80141F6C(Unk80141F6C *self) {
    s32 state;

    if (D_800EC410_game.gameMode != 0x13) {
        state = self->state;
        if (state != 4) {
            if (state >= 5) {
                return 0;
            }

            if (state >= 0) {
                if (D_800EC2A0_player.posX < -0xEFF) {
                    return 0;
                }

                if (D_800EC2A0_player.posY >= -0x5DC) {
                    return 0;
                }

                if (D_800EC2A0_player.posZ < -0x13FF) {
                    return 0;
                }

                self->state = 4;
                self->unk6 = 0;
                Sound_SetBGMVolume_80086488(2, 0x28);
                Cutscene_Request_8009B890(4);
                return 0;
            }
        } else {
            if (Cutscene_IsActive_8009B880() != 0) {
                return 0;
            }

            self->state = 5;
            Sound_SetBGMVolume_80086488(0, 0);
        }
    }

    return 0;
}

int Mechanism_SwingHitInit_80142054(Task *task)
{
    SVECTOR rotation;

    if (task->model >= 0) {
        task->state = 0;
        task->timer = 0;
        rotation.vy = 0;
        rotation.vx = 0;
        rotation.vz = -task->restAngle * 4096 / 360;
        RotMatrixZYX(&rotation, (MATRIX *)D_800B4E24_roomModels[task->model].rotOrMtx);
    } else {
        task->state = 4;
    }

    return 0;
}

// A model that swings about Z (SE 0x1A, then 0x60 at full swing) when Spike is within triggerDist of it in z and at x < -0x200; while he is under it, it places a kind-6
// attack shape (unk24 = 1, radius 0x100) 0x80 beside him in Z each frame.
s32 Mechanism_SwingHitUpdate_801420E8(Door *o) {
    SVECTOR rot;
    SVECTOR out;
    MATRIX m;
    s32 a;
    s32 s;
    s32 base;
    s32 h;
    s32 off;
    Eff *e;

    rot.vz = 0;
    rot.vy = 0;
    rot.vx = 0;

    switch (o->state) {
    case 0:
        if (ABS(D_800EC2CC_playerPosZ - D_800B4E24_roomModels[o->model].posZ) < o->triggerDist && D_800EC2C4_playerPosX < -0x200) {
            o->state = 1;
            o->timer = 0;
            Sound_PlaySE_800878D0(0x1A);
        }

        rot.vy = 0;
        rot.vx = 0;
        a = ((-o->restAngle) << 12) / 360;
        rot.vz = a;
        RotMatrixZYX(&rot, (MATRIX *)D_800B4E24_roomModels[o->model].rotOrMtx);
        break;
    case 1:
        if (++o->timer > o->swingFrames) {
            a = ((-o->swingAngle) << 12) / 360;
            o->timer = 0;
            o->state = 2;
            Sound_PlaySE_800878D0(0x60);
        } else {
            s = rsin((o->timer << 10) / o->swingFrames);
            a = ((-o->restAngle) << 12) / 360 + (ABS(o->swingAngle - o->restAngle) * s) / 360;
        }

        rot.vy = 0;
        rot.vx = 0;
        rot.vz = a;
        RotMatrixZYX(&rot, (MATRIX *)D_800B4E24_roomModels[o->model].rotOrMtx);
        break;
    case 2:
        if (++o->timer > o->holdFrames) {
            o->state = 3;
            o->timer = o->swingFrames;
        }

        rot.vy = 0;
        rot.vx = 0;
        a = ((-o->swingAngle) << 12) / 360;
        rot.vz = a;
        RotMatrixZYX(&rot, (MATRIX *)D_800B4E24_roomModels[o->model].rotOrMtx);
        break;
    case 3:
        if (--o->timer <= 0) {
            a = ((-o->restAngle) << 12) / 360;
            o->state = 0;
            o->timer = 0;
        } else {
            base = ((-o->restAngle) << 12) / 360;
            a = base + (((ABS(o->swingAngle - o->restAngle) * o->timer) / o->swingFrames) << 12) / 360;
        }

        rot.vy = 0;
        rot.vx = 0;
        rot.vz = a;
        RotMatrixZYX(&rot, (MATRIX *)D_800B4E24_roomModels[o->model].rotOrMtx);
        break;
    case 4:
        break;
    }

    if (o->model < 0) {
        return 0;
    }

    rot.vy = 0;
    rot.vx = 0;
    rot.vz = a;
    RotMatrixZYX(&rot, &m);
    rot.vx = 0;
    rot.vy = 0x980;
    rot.vz = 0;
    ApplyMatrixSV(&m, &rot, &out);

    if (ABS(D_800EC2CC_playerPosZ - D_800B4E24_roomModels[o->model].posZ) < 0x80) {
        if (ABS(D_800EC2C4_playerPosX - D_800B4E24_roomModels[o->model].posX) < abs(out.vx)) {
            h = D_800B4E24_roomModels[o->model].posY - (out.vy * ABS(D_800EC2C4_playerPosX - D_800B4E24_roomModels[o->model].posX)) / abs(out.vx);
            if (D_800EC2A0_player.posY < h) {
                return 0;
            }

            if (D_800EC2A0_player.posY - D_800EC2A0_player.height > h + 0x200) {
                return 0;
            }

            rot.vy = 0;
            rot.vx = 0;

            if (D_800B4E24_roomModels[o->model].posZ < D_800EC2A0_player.posZ) {
                rot.vz = 0x1000;
                off = -0x80;
            } else {
                rot.vz = -0x1000;
                off = 0x80;
            }

            e = Collision_AllocShape_80072280();
            if (e != 0) {
                e->rot = rot;
                e->x = D_800EC2A0_player.posX;
                e->y = D_800EC2A0_player.posY;
                e->z = D_800EC2A0_player.posZ + off;
                e->radius = 0x100;
                e->unk24 = 1;
                e->flags = 0x202;
                Collision_Set_80071EA4(6, e, 0);
            }
        }
    }

    return 0;
}

s32 Mechanism_HideIfProgressInit_8014277C(Mechanism *e) {
    RoomObj *obj;

    if (Save_ProgressByte_8009648C(5) == 5) {
        obj = &D_800EC410_game.roomObjs[e->roomObj];
        obj->flags |= 0x8000;

        if (obj->model >= 0) {
            D_800B4E24_roomModels[obj->model].areaMask = 0;
        }
    }

    return 0;
}

s32 Mechanism_Nop_80142800(void) {
    return 0;
}

// ---- Specter Land ---------------------------------------------------------

// Player update for playerMode 2 (Player_Update's case 2): loops anim set 0's first animation, turns a new R1 or R2 press (held & changed & 0xA) into the hop request moveY = -1, and draws Spike on his root matrix (the car's, set by SpecterLand_RideUpdate).
void SpecterLand_RidePlayerUpdate_80142808(void) {
    SVECTOR sv;

    D_800EC2A0_player.state = 0;
    D_800EC2A0_player.blendTimer = 0;
    D_800EC2A0_player.animFrame++;
    D_800EC2A0_player.animData = D_800F4EA0_playerAnimSets[0].frames;

    if ((D_800F4EA0_playerAnimSets[0].states->end < D_800EC2A0_player.animFrame) ||
        (D_800EC2A0_player.animFrame < D_800F4EA0_playerAnimSets[0].states->start)) {
        D_800EC2A0_player.animFrame = D_800F4EA0_playerAnimSets[0].states->start;
    }

    if ((D_800E53E0_pad.held & D_800E53E0_pad.changed) & 0xA) {
        D_800EC2D4_playerMoveY = -1;
    } else {
        D_800EC2D4_playerMoveY = 0;
    }

    Anim_DecodeFrame_80014D90(&D_800EC2A0_player);

    if (D_800EC2A0_player.flags & 1) {
        *(MATRIX *)D_800EC2A0_player.boneMats = D_800EC2A0_player.rootMat;
        sv.vx = D_800EC2A0_player.rootMat.t[0];
        sv.vy = D_800EC2A0_player.rootMat.t[1];
        sv.vz = D_800EC2A0_player.rootMat.t[2];
        ApplyMatrix(D_800EC2A0_player.boneMats, &sv, &((MATRIX *)D_800EC2A0_player.boneMats)->t[0]);
    }

    Matrix_RotateY_80014770(0x400, (MATRIX *)D_800EC2A0_player.boneMats);
    Model_BuildBoneMats_80015524(&D_800EC2A0_player, 7);
    Model_ProjectVerts_80016A80((ZakoDebris *)&D_800EC2A0_player);
    Model_Draw_80017CF4(D_800EC410_game.db[D_800EC410_game.bufIdx].ot, D_800E7DC0_projVerts, &D_800EC2A0_player);
    D_800EC2A0_player.flags = 0;
}
