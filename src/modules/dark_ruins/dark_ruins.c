// dark_ruins.c: Dark Ruins' room code: its enemies and mechanisms, 0x8013D000-0x80141150,
// ZakoAI_Type67_InitSize_8013D000 .. Mechanism_StepSE_801410F4 in address order (69 functions). One of the
// developers' original files, recovered from the link layout: it opens the module, at its load address; it runs to
// the end of the module's code, where the data begins (build/tu-map/bns.tsv). Every object starts 16-aligned here,
// so only 13 of its function starts could begin an object unseen (16-aligned, no padding before them); none of them
// shows anything either way, so it is one file as far as the layout shows. The file name is ours: no string in the
// module names a source file. One setting builds the whole file: GCC 2.8.1 -O2 -G0 with gas.
#include "ctx.h"
#include "zako.h"
#include "zakoshots.h"
#include "game.h"
#include "player.h"
#include "roomobj.h"
#include "roommodel.h"
#include "monkey.h"

#define RAND0() (t = D_800AE9D0_rand1 * 5 + 1, D_800AE9D0_rand1 = t, t >> 8)

typedef struct Unk8013D088 {
    u16 anim0Start;                     // animTable[0].start
    u8 pad2[6]; // 0x02
    u16 anim2Start;                     // animTable[2].start
} Unk8013D088;

typedef struct Unk8013D1CC {
    u8 unk00[0x7E];
    u8 type;                            // 0x7E Zako.type
    u8 anim;                            // 0x7F Zako.anim
} Unk8013D1CC;

typedef struct AnimFrame {
    u16 start;                          // Zako.animTable entry: first frame
    u16 end;                            // Zako.animTable entry: last frame
} AnimFrame;

typedef struct SubA {
    u8 unk0[4];
    u16 anim1Start;                     // animTable[1].start
} SubA;

typedef struct Unk90 {
    s16 point0X;                        // path point 0 x
    s16 point0Y;                        // path point 0 y
    s16 point0Z;                        // path point 0 z
    s16 unk6; // 0x06
    u16 point1X;                        // path point 1 x
    u16 unkA; // 0x0A
    u16 point1Z;                        // path point 1 z
} Unk90;

typedef struct {
    u16 start;                          // Zako.animTable entry: first frame
    u16 end;                            // Zako.animTable entry: last frame
} Type20UpdateEntry;

typedef struct Particle {
    s16 x;
    s16 y;
    s16 z;                              // 0x04 ZakoType1AShot.z
    u8  unk6;
    u8  active;
    s32 vel;
    u8  pad[6];
    s8  index;
} Particle;

typedef struct Vec3s {
    s16 x;
    s16 y;
    s16 z;
} Vec3s;

typedef struct Target {
    u16 x;                              // low half of CollisionShape.x
    u16 unk2;
    u16 y;                              // low half of CollisionShape.y
    u16 unk6;
    u16 z;                              // low half of CollisionShape.z
    u8 padA[0x24 - 0xA];
    s16 unk24;
} Target;

typedef struct Type20Stack {
    s32 hitState;                       // +0x00 of D_801413F0_type20Stack: 0 none, 1 a segment was hit, 2 a segment was knocked out
    s32 hitCooldown;                    // +0x04 of D_801413F0_type20Stack: frames during which segment hits are ignored
    s32 dropVel;                        // +0x08 of D_801413F0_type20Stack: fall speed of the segments above a knocked-out one (+4 per frame; reversed to -dropVel/4 each time dropOffset reaches 0x118)
    s32 dropOffset;                     // +0x0C of D_801413F0_type20Stack: y offset of the segments above the knocked-out one, up to 0x118 (one segment)
    s32 hitSegment;                     // +0x10 of D_801413F0_type20Stack: segment number (Zako.unk8F) of the segment hit last
    s32 newHit;                         // +0x14 of D_801413F0_type20Stack: 1 when a segment hit has not been handled yet
} Type20Stack;

typedef struct AnimData {
    u8 unk0[0x8];
    u16 anim2Start;                     // animTable[2].start
    u16 unkA;
    u16 anim3Start;                     // animTable[3].start
} AnimData;

typedef struct {
    s32 hitState;                       // +0x00 of D_801413F0_type20Stack: 0 none, 1 a segment was hit, 2 a segment was knocked out
    s32 hitCooldown;                    // +0x04 of D_801413F0_type20Stack: frames during which segment hits are ignored
    s32 dropVel;                        // +0x08 of D_801413F0_type20Stack: fall speed of the segments above a knocked-out one (+4 per frame; reversed to -dropVel/4 each time dropOffset reaches 0x118)
    s32 dropOffset;                     // +0x0C of D_801413F0_type20Stack: y offset of the segments above the knocked-out one, up to 0x118 (one segment)
    s32 hitSegment;                     // +0x10 of D_801413F0_type20Stack: segment number (Zako.unk8F) of the segment hit last
    s32 newHit;                         // +0x14 of D_801413F0_type20Stack: 1 when a segment hit has not been handled yet
    s32 spinAngle;                      // +0x18 of D_801413F0_type20Stack: stack spin angle, 0-4095 (alias D_80141408_type20StackSpin)
    s32 unk1C;
    s32 spinAdd;                        // +0x20 of D_801413F0_type20Stack: degrees per frame added to the base spin of 3; +2 after each knockout
} State;

typedef struct Obj {
    char pad0[0x44];
    s16 radius;                         // 0x44 Zako.radius
    s16 height;                         // 0x46 Zako.height (body height)
    s16 attack;                         // 0x48 Zako.attack
    s16 collFlags;                      // 0x4A Zako.collFlags
    char pad4C[0x5C - 0x4C];
    u16 animFrame;                      // 0x5C Zako.animFrame
    char pad5E[0x7F - 0x5E];
    u8 anim;                            // 0x7F Zako.anim
    u8 state;                           // 0x80 Zako.state
    char pad81[0x88 - 0x81];
    Type20UpdateEntry *animTable;                   // 0x88 Zako.animTable
    char pad8C[0xA0 - 0x8C];
    s16 shadowSize;                     // 0xA0 Zako.shadowSize
    char padA2[0xA8 - 0xA2];
    s16 unkA8;
    char padAA[0xB0 - 0xAA];
    s16 turnSpeed;                      // 0xB0 Zako.turnSpeed
    char padB2[0xC8 - 0xB2];
    u8 size;                            // 0xC8 Zako.size
    char padC9[0xCD - 0xC9];
    u8 hitAnim;                         // 0xCD Zako.hitAnim
    char padCE[0xDC - 0xCE];
    u8 drops;                           // 0xDC Zako.drops
    char padDD[0xE0 - 0xDD];
    u32 flags;                          // 0xE0 Zako.flags
} Obj;

typedef struct Type14StartExplodeSubA {
    char pad0[0xC];
    u16 anim3Start;                     // animTable[3].start
} Type14StartExplodeSubA;

typedef struct Vec3u {
    u16 x;
    u16 y;
    u16 z;
} Vec3u;

typedef struct Anim {
    u16 unk0;
    u16 end;                            // Zako.animTable entry: last frame
} Anim;

typedef struct UnkSub8013F12C {
    char unk0[0x8];
    u16 anim2Start;                     // animTable[2].start
} UnkSub8013F12C;

typedef struct {
    u16 start;                          // Zako.animTable entry: first frame
    u16 end;                            // Zako.animTable entry: last frame
} AnimEntry;

typedef struct Pair {
    s16 type;                           // 0x00 Mechanism.type
    s16 state;                          // 0x02 Mechanism.state: 0 armed, 1 broken
    s16 roomObj;                        // 0x04 Mechanism.roomObj
    s16 unk06;
    s16 unk08;
    s16 roomObj2;                       // the second room object: both break when it comes within roomObj's x/z half-sizes and within sizeY + 0x80 in y (-1 = none)
} Pair;

typedef struct Ctrl {
    s16 type;                           // 0x00 Mechanism.type
    s16 state;
    s16 roomObj;                        // 0x04 Mechanism.roomObj
    s16 timer;                          // frames into the ramp up / hold; counts down during the ramp down
    s16 watchEntry;                     // spawn entry whose state 1 starts the fan (-1 = none)
    s16 watchEntry2;                    // second spawn entry whose state 1 starts the fan (-1 = none)
    s16 model;                          // room model spun about z (D_800B4E24_roomModels index)
    s16 topSpeed;               // 0x0E spin speed (degrees per frame) at full power
    s16 rampFrames;             // 0x10 frames to ramp up / down
    s16 holdFrames;             // 0x12 frames held at topSpeed
    s16 angle;                          // spin angle in degrees (wraps at 360)
    s16 pushAtTop;              // 0x16 room object unk1C (area push strength) at topSpeed
} Ctrl;

typedef struct RidePlatformUpdateObj {
    s16 type;                           // 0x00 Mechanism.type
    s16 state; // 0x02
    s16 index; // 0x04
    s16 steppedOn;                      // 1 once Spike has stood on it; cleared when he stands on no room object; a run starts only from 0
    s16 unk8; // 0x08
    s16 unkA; // 0x0A
    s16 endStep;                        // the outbound run stops when RoomObj.unk32 reaches endStep * 2 + 1
    s16 unkE; // 0x0E
    s16 unk10; // 0x10
    s16 unk12; // 0x12
    s16 unk14; // 0x14
    s16 loopSE;                         // handle of loop SE 0x7C while it moves
} RidePlatformUpdateObj;

typedef struct RidePlatformStepPathAnim {
    s16 x;                              // node position x
    s16 y;                              // node position y
    s16 z;                              // node position z
    s16 unk6;
    s16 unk8;
    s16 unkA;
    s16 duration;                       // segment length in units of 2 frames; a node reached with duration <= 0 is passed at once
    s16 next;                           // index of the next path node
} RidePlatformStepPathAnim;

typedef struct RidePlatformStepPathObj {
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
} RidePlatformStepPathObj;

typedef struct Unk8014060C {
    s16 type;                           // 0x00 Mechanism.type
    s16 state;                          // 0x02 Mechanism.state
    s16 unk4;
    s16 unk6;
} Unk8014060C;

typedef struct Actor {
    s16 type;                           // 0x00 Mechanism.type
    s16 state;                          // 0x02 Mechanism.state
    s16 roomObj;                        // 0x04 Mechanism.roomObj
    s16 holdTimer;                      // frames held at angle 0 (state 1)
    s16 dir;                            // box direction 0-7 read by TiltPanel_UpdateBox; not passed to RotateByDir: 1 rotates the model with RotateByDir dir 3 (+vz), any other value with dir 2 (-vz)
    s16 angleMax;                       // largest tilt angle
    s16 pad0C[5]; // 0x0C
    s16 angle;                          // 0x16 Mechanism.unk16 slot; here the tilt angle (RoomModel_RotateByDir angle)
} Actor;

typedef struct {
    s16 type;                           // 0x00 Mechanism.type
    s16 state;                          // 0x02 Mechanism.state
    s16 roomObj;                        // 0x04 Mechanism.roomObj
    s16 holdTimer;                      // frames held at angle 0 (state 1); 0x06
    s16 dir;                            // box direction 0-7 read by TiltPanel_UpdateBox; not passed to RotateByDir: 1 rotates the model with RotateByDir dir 3 (+vz), any other value with dir 2 (-vz)
    s16 angleMax;                       // largest tilt angle
    s16 model;                          // room model rotated (RoomModel_RotateByDir idx)
    s16 angleUpStep;                    // added to angle per frame while it rises
    s16 unk10;                          // 0x10
    s16 holdFrames;                     // frames held at angle 0; 0x12
    s16 angleDownStep;                  // subtracted from angle per frame while it falls
    s16 angle;                          // 0x16 Mechanism.unk16 slot; here the tilt angle (RoomModel_RotateByDir angle)
} Arg0;

typedef struct TriggeredTiltInitActor {
    s16 type;                           // 0x00 Mechanism.type
    s16 state;                          // 0x02 Mechanism.state
    s16 roomObj;                        // 0x04 Mechanism.roomObj
    s16 unk6;
    s16 dir;                            // box direction 0-7 read by TiltPanel_UpdateBox; not passed to RotateByDir: 1 rotates the model with RotateByDir dir 3 (+vz), any other value with dir 2 (-vz)
    s16 unkA;
    s16 model;                          // room model rotated (RoomModel_RotateByDir idx)
    s16 unkE;
    s16 unk10;
    s16 unk12;
    s16 unk14;
    s16 angle;                          // 0x16 Mechanism.unk16 slot; here the tilt angle (RoomModel_RotateByDir angle)
} TriggeredTiltInitActor;

typedef struct FallingFloorUpdateCtrl {
    s16 type;                           // 0x00 Mechanism.type
    s16 state;
    s16 roomObj;                        // 0x04 Mechanism.roomObj
    s16 unk6;                           // two uses: state 1 frame counter up to delayFrames, state 2 fall speed (+fallAccel per frame)
    s16 delayFrames;                    // frames between being stood on and the drop
    s16 fallAccel;                      // added to the fall speed (unk6) per frame
    s16 fallDepth;                      // how far it drops below baseY
    s16 resetDist;                      // the floor re-arms (state 0) once the player is farther than this from it (SquareRoot0 of the squared 3D distance)
    s16 unk10;                          // nonzero = when the drop starts it spawns Effect_Spawn 0x100, Effect_SpawnWaterGlow, D_800B1E04_waterRing rings and SE 0x72, and the floor stays at baseY + fallDepth until it resets (y back to baseY); zero = past fallDepth it vanishes (flags 0x8000, model areaMask 0, y back to baseY) and reappears on reset
    s16 unk12;
    s16 fallOffset;                     // current drop below baseY (the Mechanism unk14 slot)
} FallingFloorUpdateCtrl;

typedef struct Arg {
    s8 unk00[4];
    s16 roomObj;                        // 0x04 Mechanism.roomObj
    s16 unk06;
    s16 seStep;                         // plays SE 0xAE when the room object's unk32 equals this (unk32 is the path step counter on path kinds 2/8/12/14)
} Arg;

extern s16 D_800E78A0_zakoCount;
extern Zako D_800E6A20_zako[];
extern u16 D_800AE9D0_rand1;
extern u8 D_80141248_type1FDeathChunks[];
extern ZakoType1AShot D_80141418_type1AShots[];
extern s32 D_800EC2C8_playerPosY;
extern u8 D_80141254_type1ADeathChunks[];
extern s32 D_801413F0_type20Stack;
extern ZakoGen D_800E7860_zakoGen;
extern s32 D_80141408_type20StackSpin;
extern u8 D_800E7861_zakoGenLive;
extern Game D_800EC410_game;
extern Player D_800EC2A0_player;
extern u8 D_800B1D08_ringTemplate1[];
extern RoomModel *D_800B4E24_roomModels;
extern s32 D_801413E8_fanSe;
extern u8 D_80141240_fanPuffEffect[];
extern s16 D_800EC2F8_playerFloorObj;
extern s32 D_800EC2CC_playerPosZ;
extern u8 D_800B1E04_waterRing[];
extern Monkey D_800E55C0_monkeys[8];

extern void Zako_SetTypeModel_80052058(Zako *, s32);
extern void Zako_SetAnimSet_80052154(Zako *, s32);
extern void Zako_Respawn_80056B04(Zako *, void *, s32);
extern void Zako_SpawnHitEffect_800573C0(Zako *, s32, s32, s32);
extern void Zako_Kill_80051EB8(Zako *, s32);
extern s32 Player_WithinXZ_80057114(s32, s32, s32);
extern void Obj_PlaySE_80055424(Zako *, s32);
extern void Zako_SpawnEffect_80057524(Zako *, s32, s32, s32, s32);
extern void Zako_EmptyStub_80058154(Zako *, s32);
extern s32 Zako_IsPlayerOutOfRange_8005656C(Zako *, s32, s32, s32, s32);
extern void Zako_ChasePlayer_80055C20(Zako *, s32);
extern void Zako_Wander_80055DE0(Zako *, s32, s32);
extern void Zako_WalkSnap_80055480(Zako *);
extern s32 Zako_PopHitResult_8005830C(Zako *, s32);
extern s32 Obj_Countdown_800558AC(Zako *, s32);
extern void Zako_AddHitSphereNear_80058240(Zako *, s16, s16, s16, s32, s32, s32);
extern void Zako_RunFromPlayer_80056148(Zako *, s32);
extern s32 Zako_UpdateLeap_800572EC(Zako *);
extern s32 Zako_MoveToPoint_80055738(Zako *, s32, s32, s32, s32);
extern void Obj_TurnToward_8005687C(Zako *, s32, s32, s32, s32);
extern void Effect_SpawnChunks_80070310(SVECTOR *, void *);
extern void Zako_DropItems_8005218C(Zako *);
extern void Zako_WarpToPathPoint_80058658(Zako *, s32);
extern void Zako_FacePathPoint_8005868C(Zako *, s32);
extern s32 Zako_FollowPath_800585F0(Zako *, s32, s32, s32);
extern void Zako_AddFrameHook_800575A8(void *);
extern void Zako_AddHitSphere_8005815C(Zako *, s32, s32, s32, s32, s32, s32);
extern void Effect_SpawnPuff_8006D5A8(ZakoType1AShot *);
extern void memset(void *, s32, s32);
extern Target *Collision_GetShape_800721D0(s32);
extern void Zako_TakeDamage_800525C0(Zako *, Target *);
extern void Zako_ApplyKnockback_8005242C(Zako *, Target *);
extern s16 rcos(s16);
extern s16 rsin(s16);
extern void Zako_ClampAnimFrame_800570F4(Zako *, s32);
extern s32 Sound_AddLoopEntry_8008850C(s32 arg0, s32 arg1, void *arg2);
extern void Sound_FreeLoopSlot_800881F8(s32);
extern void Zako_DisableCollision_80051E54(Zako *);
extern Zako *Zako_SpawnType_80056BE4(s32, s32 *, s8);
extern void Effect_SpawnGlow_8006EDD8(Vec3u *, s32, s32, s32);
extern void Effect_SpawnRings_800702E4(RoomObj *, void *, s32, s32, s32);
extern s32 Vec_Length_80046638(s32, s32, s32, s32);
extern void Zako_OrbitPoint_80056258(Zako *, s16, s16, s16, s16);
extern int abs(int);
extern s32 Math_AngleXZ_80046360(s32, s32);
extern void Zako_MoveAboveGround_80056400(int arg0, int arg1);
extern void Zako_ReturnToHomeY_80055BBC(Zako *, s32);
extern void Zako_StepSpeedRamp_80056DE4(Zako *, s32, s32, s32);
extern void Obj_ApplyVelocity_80055510(Zako *);
extern void Zako_TakeHit_80052600(Zako *);
extern void Zako_PlayHitEffect_80052884(Zako *);
extern void Zako_InitOrbit_80055F3C(Zako *, s32);
extern void Zako_OrbitHome_80055E8C(Zako *, s32);
extern s32 Zako_SeesPlayer_800567D8(Zako *, s32, s32, s32);
extern s16 Zako_GetGroundY_80056C78(Zako *, s32, s32, s32);
extern void Zako_PlayCycleSE_80054240(Zako *);
extern void RoomModel_RotateByDir_80091CE4(s32, s32, s32);
extern void Camera_Shake_80048A20(s32);
extern void Pad_Vibrate_8001418C(s32, s32, s32);
extern void Effect_Break_8006AAC0(RoomObj *, s32, s32);
extern s32 Sound_PlayLooped_800879B8(s32, s32);
extern void Sound_SetSEPosVolume_80087C0C(s32, s32, s32, void *);
extern void Effect_SpawnFrom_8006974C(s32, SVECTOR *, void *, s32);
extern void Sound_StopSE_80088144(s32, s32);
extern void RotMatrixZYX(SVECTOR *, s32);
extern void Sound_PlaySEAt_80087AF8(s32 arg0, RoomObj *arg1);
extern s16 RoomObj_AreaMask_80088ACC(RidePlatformStepPathObj *);
extern s16 TiltPanel_UpdateBox_80092404(Arg0 *, RoomObj *);
extern void Sound_PlaySE_800878D0(s32);
extern s32 SquareRoot0(s32);
extern void Effect_Spawn_80069918(s32, RoomObj *);
extern void Effect_SpawnWaterGlow_8006EF68(RoomObj *);

static inline void set_y(RoomObj *o, s16 y) {
    o->y = y;

    if (o->model >= 0) {
        D_800B4E24_roomModels[o->model].posY = y;
    }
}

void ZakoAI_Type20_UpdateShots_8013DDD8(void);
s32 Mechanism_RidePlatformStepPath_80140368(RidePlatformStepPathObj *obj);
s32 Mechanism_FallingFloorMonkeyOn_80141034(s16 *box);

// ---- Zako type 0x67 -------------------------------------------------------

void ZakoAI_Type67_InitSize_8013D000(Zako *z) {
    s32 type;

    Zako_SetTypeModel_80052058(z, 0x69);
    Zako_SetAnimSet_80052154(z, 0x69);
    type = z->type;
    z->turnSpeed = 0x5B;
    z->hitAnim = 2;
    z->attack = 1;

    switch (type) {
    case 0x67:
        z->size = 0x10;
        z->radius = 0x6E;
        z->shadowSize = 0x50;
        z->collFlags = -0x7DFD;
        z->life = 0x1E;
        z->state = 1;
        z->anim = 0;
        z->animFrame = ((Unk8013D088 *)z->animTable)->anim0Start;
        break;
    case 0x68:
        z->size = 0xC;
        z->radius = 0x37;
        z->shadowSize = 0x28;
        z->collFlags = -0x7DFE;
        z->life = 0x14;
        z->state = 2;
        z->anim = 2;
        z->animFrame = ((Unk8013D088 *)z->animTable)->anim2Start;
        break;
    case 0x69:
        z->size = 7;
        z->radius = 0x1B;
        z->shadowSize = 0x14;
        z->collFlags = -0x7EFD;
        z->life = 2;
        z->drops = 0;
        z->state = 2;
        z->anim = 2;
        z->animFrame = ((Unk8013D088 *)z->animTable)->anim2Start;
        break;
    }
}

Zako *ZakoAI_Type67_FindTwin_8013D130(Zako *self, s32 type, s32 active) {
    s32 i;
    Zako *z;

    for (i = 0; i < D_800E78A0_zakoCount; i++) {
        z = &D_800E6A20_zako[i];

        if (self->slot == i) continue;

        if (z->type != type) continue;

        if (((z->flags.w >> 4) & 1) != active) continue;

        if (z->homeX != self->homeX) continue;

        if (*(s32 *)&z->homeY != *(s32 *)&self->homeY) continue;
        return z;
    }

    return 0;
}

// A type-0x68 slot whose type-0x67 twin at the same home is still active is a reserve slot, so ZakoAI_Type67_Update kills it at init.
s32 ZakoAI_Type67_ParentAlive_8013D1CC(Unk8013D1CC *z) {
    if (z->type == 0x68) {
        return (s32)ZakoAI_Type67_FindTwin_8013D130((Zako *)z, 0x67, 1);
    }

    return 0;
}

void ZakoAI_Type67_Launch_8013D200(Zako *z, s16 velX, s16 velZ) {
    z->velY = -0x2D;
    z->velX = velX;
    z->velZ = velZ;
    z->flags.w = (z->flags.w & ~0x20) | 0x400;
}

void ZakoAI_Type67_SplitInto_8013D228(Zako *z, s32 type) {
    s32 velX;
    s32 velZ;
    Zako *twin;

    velX = (z->dir.vz * -15) >> 12;
    velZ = (z->dir.vx * 15) >> 12;
    twin = ZakoAI_Type67_FindTwin_8013D130(z, type, 0);
    if (twin != 0) {
        Zako_Respawn_80056B04(twin, &z->posX, z->slot);
        ZakoAI_Type67_Launch_8013D200(twin, velX, velZ);
    }

    z->type = type;
    ZakoAI_Type67_Launch_8013D200(z, -velX, -velZ);
    ZakoAI_Type67_InitSize_8013D000(z);
}

void ZakoAI_Type67_Split_8013D2DC(Zako *z) {
    s32 nextType;
    u8 type;

    type = z->type;
    if (type == 0x67) {
        nextType = 0x68;
        ZakoAI_Type67_SplitInto_8013D228(z, nextType);
    } else if (type == 0x68) {
        nextType = 0x69;
        ZakoAI_Type67_SplitInto_8013D228(z, nextType);
    }

    Zako_SpawnHitEffect_800573C0(z, 0, 0, 0);
}

void ZakoAI_Type67_Die_8013D33C(int z) {
    Zako_SpawnHitEffect_800573C0((Zako *)z, 0, 0, 0);
    Zako_Kill_80051EB8((Zako *)z, 1);
}

void ZakoAI_Type67_UpdateHeight_8013D378(Zako *z) {
    s32 base;

    if (z->type == 0x67) {
        base = 0x118;
    } else if (z->type == 0x68) {
        base = 0x8C;
    } else {
        base = 0x46;
    }

    if ((z->flags.w >> 2) & 1) {
        z->height = base;
        return;
    }

    z->height = (z->posY - z->rootTrans[1]) * 2 + base;
}

void ZakoAI_Type67_HopEffects_8013D3D8(Zako *z) {
    s32 frame;

    if (z->state != 2) {
        frame = z->animFrame - ((AnimFrame *)z->animTable)[z->anim].start;
        if (frame == 6) {
            if (Player_WithinXZ_80057114(z->posX, z->posZ, 0x800) != 0) {
                Obj_PlaySE_80055424(z, 0x68);
                return;
            }
        }

        if (frame == 0x15) {
            Zako_SpawnEffect_80057524(z, 5, 0, 0, 0);
        }
    }
}

// ZAKO types 0x67/0x68/0x69 (level 5): a splitting enemy; when its knockback ends (flags bit 20) a 0x67 becomes a 0x68 and respawns a reserve 0x68 twin, a 0x68 likewise two 0x69 (ZakoAI_Type67_Split_8013D2DC); touching Spike (hit result 6) kills a 0x69 and sends a 0x67/0x68 running from him for 60 frames.
void ZakoAI_Type67_Update_8013D484(Zako *entity) {
    if (((entity->flags.w >> 3) & 1) == 0) {
        if (((s32 (*)(void))ZakoAI_Type67_ParentAlive_8013D1CC)() != 0) {
            Zako_Kill_80051EB8(entity, 0);
            return;
        }

        ZakoAI_Type67_InitSize_8013D000(entity);
        entity->flags.w |= 8;
    }

    Zako_EmptyStub_80058154(entity, entity->radius);

    if (((entity->flags.w >> 20) & 1) != 0) {
        ZakoAI_Type67_Split_8013D2DC(entity);
        entity->flags.w &= 0xFFEFFFFF;
    }

    ZakoAI_Type67_UpdateHeight_8013D378(entity);

    switch (entity->state) {
    case 1:
        if (Zako_IsPlayerOutOfRange_8005656C(entity, entity->homeX, entity->posY, entity->homeZ, entity->searchRadius) == 0) {
            Zako_ChasePlayer_80055C20(entity, 0xE);
        } else {
            Zako_Wander_80055DE0(entity, 0xE, 0);
        }

        Zako_WalkSnap_80055480(entity);

        if (Zako_PopHitResult_8005830C(entity, 0) == 6) {
            if (entity->type == 0x69) {
                ZakoAI_Type67_Die_8013D33C((int)entity);
            } else {
                entity->state = 3;
                Obj_Countdown_800558AC(entity, 0x3C);
            }
        } else {
            entity->hit[0] = ((s32 (*)(Zako *, s16, s16, s16, s16, s16, s16))Zako_AddHitSphereNear_80058240)(entity, entity->radius + 0x32, entity->posX,
                                          entity->posY - (entity->height >> 1), entity->posZ,
                                          entity->attack, entity->collFlags);
        }
        break;
    case 3:
        Zako_RunFromPlayer_80056148(entity, 0xE);
        Zako_WalkSnap_80055480(entity);

        if (Obj_Countdown_800558AC(entity, -1) == 0) {
            entity->state = 1;
        }
        break;
    case 2:
        if (Zako_UpdateLeap_800572EC(entity) != 0) {
            entity->velZ = 0;
            entity->velY = 0;
            entity->velX = 0;
            entity->state = 1;
            entity->anim = 0;
            entity->animFrame = *entity->animTable;
        }
        break;
    }

    ZakoAI_Type67_HopEffects_8013D3D8(entity);
}

// ---- Zako type 0x1F -------------------------------------------------------

void ZakoAI_Type1F_StartReturn_8013D6CC(Zako *self) {
    self->state = 4;
    self->anim = 1;
    self->animFrame = ((SubA *)self->animTable)->anim1Start;
}

void ZakoAI_Type1F_RandomSE_8013D6EC(s32 self) {
    u16 rnd;

    rnd = (D_800AE9D0_rand1 * 5) + 1;
    D_800AE9D0_rand1 = rnd;

    if (((rnd >> 8) & 7) == 0) {
        Obj_PlaySE_80055424((Zako *)self, 0xB1);
    }
}

void ZakoAI_Type1F_Move_8013D738(s32 self) {
    ((int (*)())Obj_ApplyVelocity_80055510)();
    ZakoAI_Type1F_RandomSE_8013D6EC(self);
}

void ZakoAI_Type1F_ReturnToStart_8013D764(Zako *self) {
    Unk90 *pt;
    u16 frame;
    AnimFrame *anim;

    pt = (Unk90 *)self->path;
    if (Zako_MoveToPoint_80055738(self, pt->point0X, pt->point0Y, pt->point0Z, 0xC) != 0) {
        pt = (Unk90 *)self->path;
        Obj_TurnToward_8005687C(self, (s16)(pt->point1X - self->posX), (s16)(pt->point1Z - self->posZ), 0, self->turnSpeed);
        self->state = 5;
    }

    ZakoAI_Type1F_Move_8013D738((s32)self);
    frame = self->animFrame + 1;
    anim = (AnimFrame *)(self->anim * 4 + (u32)self->animTable);
    self->animFrame = frame;

    if (anim->end < frame) {
        self->animFrame = anim->start;
    }
}

void ZakoAI_Type1F_HitSE_8013D834(Zako *self) {
    if ((self->contact >> 28) == 0xB) {
        Obj_PlaySE_80055424(self, 0x15);
    }
}

void ZakoAI_Type1F_Die_8013D868(Zako *self) {
    SVECTOR pos;

    Obj_PlaySE_80055424(self, 0x4D);
    pos.vx = self->posX;
    pos.vy = self->posY;
    pos.vz = self->posZ;
    Effect_SpawnChunks_80070310(&pos, D_80141248_type1FDeathChunks);
    Zako_DropItems_8005218C(self);
    Zako_Kill_80051EB8(self, 1);
}

// ZAKO type 0x1F (D_800AF430_zakoHandlers[0x1F]): runs along its path with a hit sphere when Spike comes within searchRadius of home; at the path end, or after touching Spike (hit result 6: anim 2, SE 0xB1), it walks back to its start and waits 60 frames.
void ZakoAI_Type1F_Update_8013D8CC(Zako *obj) {
    if (!((obj->flags.w >> 3) & 1)) {
        obj->shadowSize = 0x50;
        obj->turnSpeed = 0x5B;
        obj->collFlags = -0x4000;
        obj->radius = 0x50;
        obj->hitAnim = 3;
        obj->kbIndex = 2;
        obj->size = 0xF;
        obj->life = 3;
        obj->weight = 0xA;
        obj->drops = 0;
        obj->anim = 0;
        obj->flags.w &= ~0x1000;
        obj->flags.w |= 0x200000;
        obj->animFrame = ((Type20UpdateEntry *)obj->animTable)[0].start;

        if (obj->pathLen != 0) {
            Zako_WarpToPathPoint_80058658(obj, 0);
            Zako_FacePathPoint_8005868C(obj, 1);
        }

        obj->flags.w |= 8;
    }

    Zako_EmptyStub_80058154(obj, obj->radius);

    if (obj->kbMode != 0) {
        return;
    }

    if ((obj->flags.w >> 20) & 1) {
        obj->flags.w &= ~0x100000;

        if (obj->life == 0) {
            ZakoAI_Type1F_Die_8013D868(obj);
            return;
        }
    }

    ZakoAI_Type1F_HitSE_8013D834(obj);

    switch (obj->state) {
    case 1:
        if (Zako_IsPlayerOutOfRange_8005656C(obj, obj->homeX, obj->posY, obj->homeZ, obj->searchRadius) == 0) {
            obj->state = 2;
            obj->anim = 1;
            obj->animFrame = ((Type20UpdateEntry *)obj->animTable)[obj->anim].start;
            obj->pathIdx = 1;
            obj->flags.w |= 0x1000;
        }
        break;
    case 2:
        if (Zako_FollowPath_800585F0(obj, 0x32, 0, 1) != 0) {
            ZakoAI_Type1F_StartReturn_8013D6CC(obj);
        } else {
            ZakoAI_Type1F_Move_8013D738((s32)obj);
        }

        if (Zako_PopHitResult_8005830C(obj, 0) == 6) {
            obj->state = 3;
            obj->anim = 2;
            obj->animFrame = ((Type20UpdateEntry *)obj->animTable)[2].start;
            Obj_PlaySE_80055424(obj, 0xB1);
        } else {
            obj->hit[0] = ((s32 (*)(Zako *, s32, s16, s16, s16, s32, s32))Zako_AddHitSphereNear_80058240)(obj, 0x82, obj->posX, obj->posY - 0x64, obj->posZ, 1, 0x202);
        }
        break;
    case 3:
        ZakoAI_Type1F_RandomSE_8013D6EC((s32)obj);

        if (obj->animFrame >= ((Type20UpdateEntry *)obj->animTable)[obj->anim].end) {
            ZakoAI_Type1F_StartReturn_8013D6CC(obj);
        }
        break;
    case 4:
        ZakoAI_Type1F_ReturnToStart_8013D764(obj);
        break;
    case 5:
        if (obj->turnLeft == 0 && obj->anim != 0) {
            obj->anim = 0;
            obj->animFrame = ((Type20UpdateEntry *)obj->animTable)[0].start;
            Obj_Countdown_800558AC(obj, 0x3C);
            obj->flags.w &= ~0x1000;
        }

        if (Obj_Countdown_800558AC(obj, -1) == 0 && obj->anim == 0) {
            obj->state = 1;
        }
        break;
    }
}

// ---- Zako type 0x20 -------------------------------------------------------

void ZakoAI_Type20_ClearShots_8013DBF8(void) {
    s32 i;

    for (i = 31; i >= 0; i--) {
        D_80141418_type1AShots[i].life = 0;
    }

    Zako_AddFrameHook_800575A8(ZakoAI_Type20_UpdateShots_8013DDD8);
}

// ---- Zako type 0x1A -------------------------------------------------------

s32 ZakoAI_Type1A_FindFreeShot_8013DC3C(void) {
    s32 i;

    for (i = 31; i >= 0; i--) {
        if (D_80141418_type1AShots[i].life == 0) {
            return i;
        }
    }

    return -1;
}

void ZakoAI_Type1A_SpawnShot_8013DC78(SVECTOR *from, SVECTOR *vel, s8 owner) {
    s32 idx;
    ZakoType1AShot *shot;

    idx = ZakoAI_Type1A_FindFreeShot_8013DC3C();
    if (idx != -1) {
        shot = &D_80141418_type1AShots[idx];
        shot->x = from->vx;
        shot->y = from->vy;
        shot->z = from->vz;
        shot->vx = vel->vx;
        shot->vy = vel->vy;
        shot->vz = vel->vz;
        shot->life = 6;
        shot->owner = owner;
    }
}

// ---- Zako type 0x20 -------------------------------------------------------

void ZakoAI_Type20_ShotHitTest_8013DD24(Particle *p) {
    Zako *t;
    s16 temp;
    s32 d;

    t = &D_800E6A20_zako[p->index];

    if (Player_WithinXZ_80057114(p->x, p->z, 0xC8) != 0) {
        temp = p->y;
        d = (temp - D_800EC2C8_playerPosY) + 0x7D;
        if (d < 0) {
            d = -d;
        }

        if (d < 0xC9) {
            Zako_AddHitSphere_8005815C(t, 0x64, p->x, temp, p->z, 0x201, 0x202);
        }
    }
}

void ZakoAI_Type20_UpdateShots_8013DDD8(void) {
    s32 i;

    for (i = 31; i >= 0; i--) {
        ZakoType1AShot *p = &D_80141418_type1AShots[i];
        if (p->life != 0) {
            p->life = p->life - 1;
            p->x = p->x + p->vx;
            p->y = p->y + p->vy;
            p->z = p->z + p->vz;
            Effect_SpawnPuff_8006D5A8(p);
            ZakoAI_Type20_ShotHitTest_8013DD24((Particle *)p);
        }
    }
}

// ---- Zako type 0x1A -------------------------------------------------------

// SVECTOR (now SVECTOR): vx = SVECTOR.vx; vy = SVECTOR.vy; vz = SVECTOR.vz
void ZakoAI_Type1A_Die_8013DE6C(Zako *self) {
    SVECTOR pos;
    SVECTOR posTmp;

    memset(&posTmp, 0, 8);
    posTmp.vx = self->posX;
    posTmp.vy = self->posY;
    posTmp.vz = self->posZ;
    pos = posTmp;
    Effect_SpawnChunks_80070310(&pos, D_80141254_type1ADeathChunks);
    Obj_PlaySE_80055424(self, 0x4D);
    Zako_DropItems_8005218C(self);
    Zako_Kill_80051EB8(self, 1);
}

// ---- Zako type 0x20 -------------------------------------------------------

void ZakoAI_Type20_SignalCleared_8013DF08(void) {
    Mechanism_Signal_8005B8A0(4, 3, 0);
    Mechanism_Signal_8005B8A0(7, 0x11, 0);
}

// ---- Zako type 0x1A -------------------------------------------------------

void ZakoAI_Type1A_Fire_8013DF40(Zako *e) {
    Vec3s pos;
    Vec3s vel;

    vel.x = e->dir.vx / 48;
    vel.y = 0;
    vel.z = e->dir.vz / 48;
    pos.x = e->posX + ((e->dir.vx * 85) >> 11);
    pos.y = e->posY - 90;
    pos.z = e->posZ + ((e->dir.vz * 85) >> 11);
    ZakoAI_Type1A_SpawnShot_8013DC78((SVECTOR *)&pos, (SVECTOR *)&vel, (s8)e->slot);
}

void ZakoAI_Type1A_CheckHit_8013E020(Zako *self) {
    Target *t;

    if (self->state == 1 || self->state == 2) {
        return;
    }

    if (((Type20Stack *)&D_801413F0_type20Stack)->hitCooldown != 0) {
        return;
    }

    if (((Type20Stack *)&D_801413F0_type20Stack)->hitState == 2) {
        return;
    }

    if ((self->contact >> 28) != 0xB) {
        return;
    }

    t = Collision_GetShape_800721D0((u16)self->contact & 0xFFF);
    if ((t->unk24 & 0xFF00) == 0xD00) {
        return;
    }

    Zako_TakeDamage_800525C0(self, t);

    if (self->life == 0) {
        Zako_ApplyKnockback_8005242C(self, t);
        ((Type20Stack *)&D_801413F0_type20Stack)->hitState = 2;
        ((Type20Stack *)&D_801413F0_type20Stack)->dropVel = 0;
        ((Type20Stack *)&D_801413F0_type20Stack)->dropOffset = 0;
        D_800E7860_zakoGen.live--;
    } else {
        ((Type20Stack *)&D_801413F0_type20Stack)->hitState = 1;
    }

    ((Type20Stack *)&D_801413F0_type20Stack)->hitSegment = self->unk8F;
    ((Type20Stack *)&D_801413F0_type20Stack)->hitCooldown = 0x14;
    ((Type20Stack *)&D_801413F0_type20Stack)->newHit = 1;
    self->hitFlash = 0x14;
    Zako_SpawnHitEffect_800573C0(self, (s16)(t->x - self->posX), (s16)(t->y - self->posY), (s16)(t->z - self->posZ));
    Obj_PlaySE_80055424(self, 0x15);
    Obj_PlaySE_80055424(self, 0xB1);
}

void ZakoAI_Type1A_ApplyStackState_8013E1A0(Zako *self) {
    switch (D_801413F0_type20Stack) {
    case 0:
        self->state = 3;
        self->anim = 2;
        self->animFrame = ((AnimData *)self->animTable)->anim2Start;
        break;
    case 1:
        self->state = 4;
        self->anim = 3;
        self->animFrame = ((AnimData *)self->animTable)->anim3Start;
        self->animFrame = self->animFrame + self->unk8F;
        break;
    case 2:
        self->state = 5;
        self->anim = 3;
        self->animFrame = ((AnimData *)self->animTable)->anim3Start;
        self->animFrame = self->animFrame + self->unk8F;
        break;
    }
}

void ZakoAI_Type1A_SetHeading_8013E22C(Zako *self, Zako *base) {
    s32 angle;

    if (((u32) self->flags.w >> 0x13) & 1) {
        angle = base->heading + D_80141408_type20StackSpin;
    } else {
        angle = base->heading + 0x1000 - D_80141408_type20StackSpin;
    }

    // volatile: forces heading to be re-read from memory for the sin/cos calls; needed for the byte match
    *(volatile s16 *)&self->heading = angle % 0x1000;
    self->dir.vx = rcos(self->heading);
    self->dir.vz = rsin(self->heading);
}

// ZAKO type 0x1A (D_800AF430_zakoHandlers[0x1A] and [0x2B]: both main-EXE table slots hold 0x8013E2BC): one segment of the type-0x20 stack; spins with it and fires shots (D_80141418_type1AShots, 32 x 0x14).
void ZakoAI_Type1A_Update_8013E2BC(Zako *obj) {
    Zako *o = &D_800E6A20_zako[obj->parent];
    u32 f;

    if (!((obj->flags.w >> 3) & 1)) {
        obj->turnSpeed = 0x16;
        obj->size = 0x10;
        obj->life = 0x12;
        obj->radius = 0x8C;
        obj->height = 0x118;
        obj->shadowSize = 0;
        obj->drops = 0;
        obj->flags.w &= ~0x1000;
        obj->flags.w |= 0x200000;
        obj->life = 0xC;
        f = obj->flags.w;
        f &= ~0x80000;
        f |= (obj->unk8F & 1) << 19;
        obj->flags.w = f;
        ZakoAI_Type1A_SetHeading_8013E22C(obj, o);
        obj->state = 1;
        obj->anim = 0;
        obj->animFrame = ((Type20UpdateEntry *)obj->animTable)[0].start;
        obj->flags.w |= 8;
    }

    if (obj->kbMode != 0) {
        return;
    }

    if ((obj->flags.w >> 20) & 1) {
        ZakoAI_Type1A_Die_8013DE6C(obj);
        return;
    }

    Zako_EmptyStub_80058154(obj, obj->radius);
    ZakoAI_Type1A_CheckHit_8013E020(obj);

    switch (obj->state) {
    case 1:
        if (o->state == 2) {
            obj->state = o->state;
            obj->anim = 1;
            obj->animFrame = ((Type20UpdateEntry *)obj->animTable)[1].start;
        }
        break;
    case 2:
        if (o->state == 3) {
            obj->state = o->state;
            obj->anim = 2;
            obj->animFrame = ((Type20UpdateEntry *)obj->animTable)[2].start;
        }
        break;
    case 3:
        ZakoAI_Type1A_SetHeading_8013E22C(obj, o);
        ZakoAI_Type1A_Fire_8013DF40(obj);

        if (((State *)&D_801413F0_type20Stack)->hitState != 0) {
            ZakoAI_Type1A_ApplyStackState_8013E1A0(obj);
        }
        break;
    case 4:
        Zako_ClampAnimFrame_800570F4(obj, ((Type20UpdateEntry *)obj->animTable)[obj->anim].end);
        ZakoAI_Type1A_SetHeading_8013E22C(obj, o);
        ZakoAI_Type1A_Fire_8013DF40(obj);

        if (((State *)&D_801413F0_type20Stack)->hitState != 1) {
            ZakoAI_Type1A_ApplyStackState_8013E1A0(obj);
        }
        break;
    case 5:
        ZakoAI_Type1A_Fire_8013DF40(obj);

        if (((State *)&D_801413F0_type20Stack)->hitSegment < obj->unk8F) {
            obj->posY = obj->homeY + ((State *)&D_801413F0_type20Stack)->dropOffset;
        }

        if (((State *)&D_801413F0_type20Stack)->hitState == 0) {
            obj->state = 3;
            obj->anim = 2;
            obj->animFrame = ((Type20UpdateEntry *)obj->animTable)[2].start;
        }
        break;
    }
}

// ---- Zako type 0x20 -------------------------------------------------------

void ZakoAI_Type20_StartLoopSE_8013E57C(Zako *z) {
    if (z->loopSE == -1) {
        z->loopSE = Sound_AddLoopEntry_8008850C(0x70B0, 0x1000, &z->posX);
    }
}

void ZakoAI_Type20_StopLoopSE_8013E5BC(Zako *z) {
    s8 slot;

    slot = z->loopSE;
    if (slot != -1) {
        Sound_FreeLoopSlot_800881F8(slot);
    }

    z->loopSE = -1;
}

void ZakoAI_Type20_ResetSegmentHomes_8013E600(void) {
    s32 i;

    for (i = D_800E78A0_zakoCount - 1; i >= 0; i--) {
        if (D_800E6A20_zako[i].type == 0x1A && ((D_800E6A20_zako[i].flags.w >> 4) & 1)) {
            D_800E6A20_zako[i].homeY = D_800E6A20_zako[i].posY;
        }
    }
}

void ZakoAI_Type20_HandleHit_8013E680(Zako *self) {
    if (((Type20Stack *)&D_801413F0_type20Stack)->newHit != 0) {
        ((Type20Stack *)&D_801413F0_type20Stack)->newHit = 0;

        switch (((Type20Stack *)&D_801413F0_type20Stack)->hitState) {
        case 1:
            self->state = 4;
            Obj_Countdown_800558AC(self, 0x14);
            Obj_PlaySE_80055424(self, 0xB1);
            ZakoAI_Type20_StopLoopSE_8013E5BC(self);
            break;
        case 2:
            self->state = 5;

            if (D_800E7861_zakoGenLive == 0) {
                Obj_Countdown_800558AC(self, 0x50);
                Zako_DisableCollision_80051E54(self);
            } else {
                Obj_Countdown_800558AC(self, 5);
                self->unk8F = 0;
                ZakoAI_Type20_ResetSegmentHomes_8013E600();
            }

            ZakoAI_Type20_StopLoopSE_8013E5BC(self);
            break;
        }
    }
}

void ZakoAI_Type20_SpawnSegments_8013E74C(Zako *self) {
    s32 pos[3];
    s32 i;

    pos[0] = self->posX;
    pos[1] = self->posY - 0xAA;
    pos[2] = self->posZ;
    Zako_SpawnType_80056BE4(0x1A, pos, self->slot)->unk8F = 0;

    for (i = 0; i < D_800E7860_zakoGen.live - 1; i++) {
        pos[1] -= 0x118;
        Zako_SpawnType_80056BE4(0x1A, pos, self->slot)->unk8F = i + 1;
    }
}

void ZakoAI_Type20_Spin_8013E810(void) {
    s32 temp;

    temp = ((State *)&D_801413F0_type20Stack)->spinAngle + (((((State *)&D_801413F0_type20Stack)->spinAdd + 3) << 12) / 360);
    ((State *)&D_801413F0_type20Stack)->spinAngle = temp % 4096;
}

// ZAKO type 0x20 (D_800AF430_zakoHandlers[0x20]): controller of a spinning stack of type-0x1A segments sharing D_801413F0_type20Stack; knocking out a segment drops the ones above and speeds the stack up; clearing it signals the room's mechanisms.
void ZakoAI_Type20_Update_8013E86C(Zako *obj) {
    if (!((obj->flags.w >> 3) & 1)) {
        obj->shadowSize = 0x32;
        obj->turnSpeed = 0x5B;
        obj->size = 0x10;
        obj->radius = 0xC8;
        obj->height = 0x12C;
        obj->loopSE = -1;
        obj->flags.w &= ~0x1000;
        ZakoAI_Type20_SpawnSegments_8013E74C(obj);
        ((State *)&D_801413F0_type20Stack)->hitState = 0;
        ((State *)&D_801413F0_type20Stack)->newHit = 0;
        ((State *)&D_801413F0_type20Stack)->hitCooldown = 0;
        ((State *)&D_801413F0_type20Stack)->unk1C = 0;
        ((State *)&D_801413F0_type20Stack)->spinAngle = 0;
        ((State *)&D_801413F0_type20Stack)->spinAdd = 0;
        ZakoAI_Type20_ClearShots_8013DBF8();

        if (obj->pathLen != 0) {
            Zako_FacePathPoint_8005868C(obj, 1);
        }

        obj->state = 1;
        obj->anim = 0;
        obj->animFrame = ((Type20UpdateEntry *)obj->animTable)[0].start;
        obj->flags.w |= 8;
    }

    Zako_EmptyStub_80058154(obj, obj->radius);

    if (((State *)&D_801413F0_type20Stack)->hitCooldown != 0) {
        ((State *)&D_801413F0_type20Stack)->hitCooldown--;
    }

    ZakoAI_Type20_HandleHit_8013E680(obj);

    switch (obj->state) {
    case 1:
        if (Zako_IsPlayerOutOfRange_8005656C(obj, obj->posX, obj->posY, obj->posZ, 0x300) == 0) {
            obj->state = 2;
            Obj_Countdown_800558AC(obj, 0x1E);
        }
        break;
    case 2:
        if (Obj_Countdown_800558AC(obj, -1) == 0) {
            obj->state = 3;
            ZakoAI_Type20_StartLoopSE_8013E57C(obj);
        }
        break;
    case 3:
        ((void (*)(Zako *))ZakoAI_Type20_Spin_8013E810)(obj);
        break;
    case 4:
        ((void (*)(Zako *))ZakoAI_Type20_Spin_8013E810)(obj);

        if (D_800EC410_game.frame % 5 == 0) {
            D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1;
            if ((D_800AE9D0_rand1 >> 8) & 1) {
                Obj_PlaySE_80055424(obj, 0xB1);
            }
        }

        if (Obj_Countdown_800558AC(obj, -1) == 0) {
            ((State *)&D_801413F0_type20Stack)->hitState = 0;
            obj->state = 3;
            ZakoAI_Type20_StartLoopSE_8013E57C(obj);
        }
        break;
    case 5:
        if (Obj_Countdown_800558AC(obj, -1) == 0) {
            if (D_800E7860_zakoGen.live != 0) {
                ((State *)&D_801413F0_type20Stack)->dropVel += 4;
                ((State *)&D_801413F0_type20Stack)->dropOffset += ((State *)&D_801413F0_type20Stack)->dropVel;
                if (((State *)&D_801413F0_type20Stack)->dropOffset >= 0x118) {
                    obj->unk8F++;
                    ((State *)&D_801413F0_type20Stack)->dropOffset = 0x118;

                    if (D_800E7860_zakoGen.live != 0) {
                        Obj_PlaySE_80055424(obj, 0xB1);
                    }

                    if (obj->unk8F >= 4) {
                        ((State *)&D_801413F0_type20Stack)->hitState = 0;
                        obj->state = 3;
                        ((State *)&D_801413F0_type20Stack)->hitCooldown = 2;
                        ((State *)&D_801413F0_type20Stack)->spinAdd += 2;

                        if (D_800E7860_zakoGen.live != 0) {
                            ZakoAI_Type20_StartLoopSE_8013E57C(obj);
                        }
                    } else {
                        ((State *)&D_801413F0_type20Stack)->dropVel = -(((State *)&D_801413F0_type20Stack)->dropVel / 4);
                    }
                }
            } else {
                ZakoAI_Type20_SignalCleared_8013DF08();
                ((State *)&D_801413F0_type20Stack)->hitState = 0;
                obj->state = 3;
            }
        }
        break;
    }
}

// ---- Zako type 0x14 -------------------------------------------------------

// also spawns a puff (Effect_SpawnPuff) at the point on every call
void ZakoAI_Type14_AddBodyHitSphere_8013EBBC(Zako *self, s16 x, s16 y, s16 z) {
    s16 pos[3];

    pos[0] = x;
    pos[1] = y;
    pos[2] = z;
    Effect_SpawnPuff_8006D5A8((ZakoType1AShot *)pos);
    Zako_AddHitSphereNear_80058240(self, (s16)(self->radius + 0x32), pos[0], pos[1], (s32)pos[2], (s32)self->attack, (s32)self->collFlags);
}

s32 ZakoAI_Type14_ExplosionStep_8013EC28(Zako *self, s32 steps, s32 step) {
    Vec3s pos;

    if (step == 2) {
        Obj_PlaySE_80055424(self, 0x79);
    }

    pos.x = self->rootTrans[0];
    pos.y = self->rootTrans[1];
    pos.z = self->rootTrans[2];
    Zako_AddHitSphereNear_80058240(self, (s16)((step * 0x118) / steps), pos.x, pos.y, pos.z, self->attack, self->collFlags);
    return step == steps;
}

void ZakoAI_Type14_Init_8013ED0C(Obj *obj) {
    obj->shadowSize = 0x32;
    obj->turnSpeed = 0x88;
    obj->radius = 0x3C;
    obj->size = 6;
    obj->attack = 0x201;
    obj->collFlags = -0x7DFD;
    obj->hitAnim = 1;
    obj->drops = 2;
    obj->state = 1;
    obj->height = 0;
    obj->unkA8 = 0;
    obj->anim = 0;
    obj->flags |= 0x200000;
    obj->animFrame = obj->animTable[0].start;
}

void ZakoAI_Type14_StartExplode_8013ED7C(Zako *self) {
    Vec3u pos;
    u32 temp;

    self->state = 2;
    self->anim = 3;
    self->animFrame = ((Type14StartExplodeSubA *)self->animTable)->anim3Start;
    self->kbMode = 0;
    temp = self->flags.w & 0xFFEFFFFF;
    self->flags.w = temp & 0xFFFFEFFF;
    self->unk8F = 0;
    Obj_TurnToward_8005687C(self, (s16) (D_800EC2A0_player.posX - self->posX), (s16) (D_800EC2A0_player.posZ - self->posZ), 0, 0x1000);
    pos.x = self->posX;
    pos.y = self->posY;
    pos.z = self->posZ;
    Effect_SpawnGlow_8006EDD8(&pos, 0, 0x1B0, 0xC);
    pos.y -= 0x80;
    Effect_SpawnRings_800702E4((RoomObj *)&pos, (void *)D_800B1D08_ringTemplate1, 1, 0xC, 0);
}

void ZakoAI_Type14_Circle_8013EE70(Zako *actor) {
    s16 hx;
    s16 range;
    s32 dist;
    s32 speed;

    hx = actor->homeX;
    dist = Vec_Length_80046638(D_800EC2A0_player.posX - hx, 0, D_800EC2A0_player.posZ - actor->homeZ, hx);
    range = actor->areaRadius;
    speed = (dist > range + 0x600) ? 8 : ((dist < range) ? 0x20 : (((0x600 - dist) / 64) + 8));
    Zako_OrbitPoint_80056258(actor, actor->homeX, actor->homeZ, actor->areaRadius, speed);

    if (abs(actor->orbitAngle - actor->rotX) > 0x800) {
        Obj_PlaySE_80055424(actor, 0x2B);
    }

    actor->rotX = actor->orbitAngle;
}

// ZAKO type 0x14 (level 5: D_800A8290_rooms gives level 5 for rooms 0x0B-0x0E; the explosion was run in the game in Dark Ruins, ledger 2026-10-08-ingame-tests-round2 L8): circles home; once velY > 0 during knockback it runs StartExplode, then each time its
// animation reaches the last frame (it is put back one frame) runs one ExplosionStep, a hit sphere of radius
// step * 0x118 / 8; after step 8 it is killed and drops its items.
void ZakoAI_Type14_Update_8013EF54(Zako *self) {
    u16 endFrame;

    if (!((self->flags.w >> 3) & 1)) {
        ((void (*)(void))ZakoAI_Type14_Init_8013ED0C)();
        self->flags.w |= 8;
    }

    Zako_EmptyStub_80058154(self, self->radius);

    if (!((self->flags.w >> 2) & 1)) {
        ZakoAI_Type14_AddBodyHitSphere_8013EBBC(self, self->rootTrans[0], self->rootTrans[1], self->rootTrans[2]);
    }

    if (self->kbMode != 0) {
        if (self->velY > 0) {
            ZakoAI_Type14_StartExplode_8013ED7C(self);
        }

        return;
    }

    switch (self->state) {
    case 1:
        ZakoAI_Type14_Circle_8013EE70(self);
        return;
    case 2:
        endFrame = ((Anim *)self->animTable)[self->anim].end;
        if (self->animFrame == endFrame) {
            self->unk8F++;
            self->animFrame = endFrame - 1;

            if (ZakoAI_Type14_ExplosionStep_8013EC28(self, 8, self->unk8F) != 0) {
                Zako_Kill_80051EB8(self, 1);
                Zako_DropItems_8005218C(self);
            }
        }

        return;
    }
}

// ---- Zako type 0x10 -------------------------------------------------------

void ZakoAI_Type10_StartReturn_8013F0A0(Zako *self) {
    s32 angle;

    self->state = 4;
    self->anim = 0;
    self->animFrame = *self->animTable;
    self->flags.w &= 0xFF3FFFFF;
    angle = Math_AngleXZ_80046360(self->homeX - self->posX, self->homeZ - self->posZ) + 0x1000;
    self->orbitAngle = angle % 0x1000;
}

void ZakoAI_Type10_StartWindup_8013F12C(Zako *self) {
    self->state = 2;
    self->anim = 2;
    self->animFrame = ((UnkSub8013F12C *)self->animTable)->anim2Start;
    Obj_PlaySE_80055424(self, 0x62);
    self->flags.w &= ~1;
}

// Zako_MoveAboveGround also applies the velocity to the position before the ground clamp
void ZakoAI_Type10_KeepAboveGround_8013F17C(int self) {
    Zako_MoveAboveGround_80056400(self, 0x14);
}

void ZakoAI_Type10_Return_8013F19C(Zako *self) {
    s16 x;

    x = self->homeX + ((((s32 (*)(s32))rcos)(self->orbitAngle) * self->areaRadius) >> 12);
    if (((s32 (*)(Zako *, s16, s16, s16, s32))Zako_MoveToPoint_80055738)(self, x, self->posY,
                      (s16) (self->homeZ + ((((s32 (*)(s32))rsin)(self->orbitAngle) * self->areaRadius) >> 12)),
                      0x14) != 0) {
        self->state = 1;
        Obj_Countdown_800558AC(self, 0x1E);
    }

    Zako_ReturnToHomeY_80055BBC(self, 8);
    ZakoAI_Type10_KeepAboveGround_8013F17C((int)self);
}

void ZakoAI_Type10_Charge_8013F260(Zako *actor) {
    s16 *ptr;

    if (Zako_PopHitResult_8005830C(actor, 0) == 6) {
        Obj_PlaySE_80055424(actor, 0x5F);
        ZakoAI_Type10_StartReturn_8013F0A0(actor);
        return;
    }

    if (actor->flags.h[1] & 1) {
        Zako_StepSpeedRamp_80056DE4(actor, 0x53, 0x37, 0);
    }

    if (Zako_MoveToPoint_80055738(actor, actor->unkBC, actor->unkBE, actor->unkC0, (s32)((s16)actor->unkA8) >> 3) != 0) {
        ZakoAI_Type10_StartReturn_8013F0A0(actor);
        return;
    }

    ptr = &actor->dir.vx;
    actor->dir.vx = actor->velX;
    ptr[1] = actor->velY;
    ptr[2] = actor->velZ;
    actor->flags.w = (actor->flags.w & 0xFF3FFFFF) | 0x800000;
    Obj_ApplyVelocity_80055510(actor);
    actor->hit[0] = ((s32 (*)(Zako *, s32, s32, s32, s32, s32, s32))Zako_AddHitSphereNear_80058240)(actor, (s16)(actor->radius + 0x32), (s16)actor->posX, (s16)(actor->posY - 0x1E), (s16)actor->posZ, 1, 0x103);
}

s32 ZakoAI_Type10_CheckHit_8013F384(Zako *self) {
    if ((self->contact >> 0x1C) == 0xB) {
        self->flags.w = self->flags.w & 0xFF3FFFFF;
        self->prevAnim = self->anim;
        self->anim = self->hitAnim;
        self->animFrame = ((AnimEntry *)self->animTable)[self->anim].start;
        Zako_TakeHit_80052600(self);
        Zako_PlayHitEffect_80052884(self);
        return 1;
    }

    return 0;
}

// ZAKO types 0x10/0x4B (main's ZakoAI_Type10_4B runs this for both at level 5): flier that orbits home, locks Spike's position and charges at a point 200 above his feet.
void ZakoAI_Type10_Update_8013F408(Zako *actor) {
    u8 state;
    u8 count;
    u8 idx;

    if (!((actor->flags.w >> 3) & 1)) {
        actor->shadowSize = 0x32;
        actor->turnSpeed = 0x5B;
        actor->radius = 0x3C;
        actor->attack = 0x201;
        actor->collFlags = -0x7EFD;
        actor->height = 0x64;
        actor->hitAnim = 1;
        actor->drops = 1;
        actor->homeY -= 0xC8;
        actor->posY = (s16) actor->homeY;
        actor->anim = 0;
        actor->flags.w &= ~0x1000;
        actor->animFrame = ((AnimEntry *)actor->animTable)->start;
        Zako_InitOrbit_80055F3C(actor, 8);
        actor->flags.w |= 8;
    }

    Zako_EmptyStub_80058154(actor, actor->radius);

    if (ZakoAI_Type10_CheckHit_8013F384(actor) == 0) {
        state = actor->state;
        switch (state) {
        case 1:
            Zako_OrbitHome_80055E8C(actor, 8);
            Zako_ReturnToHomeY_80055BBC(actor, 8);
            ZakoAI_Type10_KeepAboveGround_8013F17C((int)actor);

            if (Obj_Countdown_800558AC(actor, -1) == 0) {
                if (Zako_SeesPlayer_800567D8(actor, 0x168, -0x1000, 0x400) != 0) {
                    ZakoAI_Type10_StartWindup_8013F12C(actor);
                }
            }
            break;
        case 2:
            Obj_TurnToward_8005687C(actor, (s16) (D_800EC2A0_player.posX - actor->posX), (s16) (D_800EC2A0_player.posZ - actor->posZ), 0, 0x1000);

            if ((s32) actor->animFrame >= (s32) (((AnimEntry *)actor->animTable)[actor->anim].end - 0xA)) {
                actor->state = 3;
                actor->unkA8 = 0;
                actor->flags.w |= 0x10000;
                actor->unkBC = D_800EC2A0_player.posX;
                actor->unkC0 = D_800EC2A0_player.posZ;
                actor->unkBE = D_800EC2A0_player.posY - 0xC8;
                actor->unk8F = 0;
            }
            break;
        case 3:
            count = actor->unk8F;
            if (count < 3) {
                actor->unk8F = count + 1;

                if ((u8) (count + 1) == state) {
                    Obj_PlaySE_80055424(actor, 0xA6);
                }
            }

            ZakoAI_Type10_Charge_8013F260(actor);

            if (Zako_GetGroundY_80056C78(actor, 0, 0, 0) < actor->posY) {
                ZakoAI_Type10_StartReturn_8013F0A0(actor);
            } else {
                idx = actor->anim;
                if ((u32) actor->animFrame >= (u32) ((AnimEntry *)actor->animTable)[idx].end) {
                    if (idx == 2) {
                        actor->anim = 4;
                        actor->animFrame = ((AnimEntry *)actor->animTable)[4].start;
                    }
                }
            }
            break;
        case 4:
            ZakoAI_Type10_Return_8013F19C(actor);
            break;
        }

        Zako_PlayCycleSE_80054240(actor);
    }
}

// ---- Mechanisms -----------------------------------------------------------

// Tips its room object over by 90 degrees (unk6 += 0x80 per frame to 0x400) once unk34 / unk36 (a kind-1 box's
// last x / z move) become non-zero, and re-lays the collision box on its side. It always tips in direction 7 (it sets
// unk8 = 7 when it starts; cases 2, 3 and 6 are reached only if something else writes unk8). It is the pushable
// block of room 0x0B's letter (message 79, PAL .bin 0x2C3735 / 0x2C3777, "Try pushing a block that looks out of
// place"): Spike pushing the green hand-print block starts it and it tips the block over (seen in PCSX-Redux, in-game tests round 14). In room 0x0B its box (object 0x50) is kind 1, 0x100 x 0x200 x 0x100, and the BreakOnContact
// entry (box 0x3C, unkA = 0x50) breaks when that object enters its box.
s32 Mechanism_ToppleUpdate_8013F6FC(Mechanism *g) {
    RoomObj *e;
    u16 oldSize;

    e = &D_800EC410_game.roomObjs[g->roomObj];

    switch (g->state) {
    case 0:
        if ((e->unk34 != 0) || (e->unk36 != 0)) {
            g->state = 1;
            g->unk6 = 0;
            e->flags |= 0x8000;
            e->z -= (s16)e->sizeZ / 2;
            g->unk8 = 7;
        }
        break;
    case 1:
        g->unk6 += 0x80;
        if ((s16)g->unk6 >= 0x400) {
            g->unk6 = 0x400;
            g->state = 2;

            switch (g->unk8) {
            case 6:
                oldSize = e->sizeZ;
                e->sizeZ = (s16)e->sizeY / 2;
                e->z += (s16)e->sizeY / 2;
                e->y += oldSize;
                e->sizeY = (s16)oldSize * 2;
                break;
            case 2:
                oldSize = e->sizeX;
                e->sizeX = (s16)e->sizeY / 2;
                e->x -= (s16)e->sizeY / 2;
                e->y += oldSize;
                e->sizeY = (s16)oldSize * 2;
                break;
            case 7:
                oldSize = e->sizeZ;
                e->sizeZ = (s16)e->sizeY / 2;
                e->z -= (s16)e->sizeY / 2;
                e->y += oldSize;
                e->sizeY = (s16)oldSize * 2;
                break;
            case 3:
                oldSize = e->sizeX;
                e->sizeX = (s16)e->sizeY / 2;
                e->x += (s16)e->sizeY / 2;
                e->y += oldSize;
                e->sizeY = (s16)oldSize * 2;
                break;
            }

            e->unk1C = 0x20;
        }
    case 2:
        RoomModel_RotateByDir_80091CE4(g->unk8, e->model, (s16)g->unk6);
        break;
    }

    return 0;
}

s32 Mechanism_BreakOnContactInit_8013F9C0(Mechanism *g) {
    RoomObj *e;
    RoomObj *e2;

    e = &D_800EC410_game.roomObjs[g->roomObj];

    if (g->unk8 == 0) {
        g->state = 0;
        g->unk6 = 0;
    } else {
        g->state = 1;

        if (e->model >= 0) {
            D_800B4E24_roomModels[e->model].areaMask = 0;
        }

        e->flags |= 0x8000;

        if (g->unkA >= 0) {
            e2 = &D_800EC410_game.roomObjs[g->unkA];
            e2->flags |= 0x8000;

            if (e2->model >= 0) {
                D_800B4E24_roomModels[e2->model].areaMask = 0;
            }
        }
    }

    return 0;
}

// Breaks two room objects once room object roomObj2 comes within roomObj's x/z half-sizes and sizeY + 0x80 in y (state 1, camera shake, pad vibration; both get flags 0x8000, their models hidden and Effect_Break).
// Seen in the running game in room 0x0B: the block with the green hand print and the floor panel it sits in burst apart
// and leave a hole (experiments/runtime/verify/2026-10-09-ingame-tests-round4/S5-verdicts.tsv; ledger bns.03E000 8013FA8C). It gets there by falling off the walkway's end after Spike pushes it: Mechanism_ToppleUpdate_8013F6FC tips it over the edge first, but with Topple stubbed the pushed block still slides off upright, falls onto the panel and breaks it (seen in PCSX-Redux, in-game tests round 14).
s32 Mechanism_BreakOnContactUpdate_8013FA8C(Pair *g) {
    s16 idx;
    RoomObj *a;
    RoomObj *b;
    s32 dx;
    s32 dz;
    s32 dy;

    idx = g->roomObj2;
    if (idx >= 0 &&
        (a = D_800EC410_game.roomObjs + g->roomObj,
         b = D_800EC410_game.roomObjs + idx,
         g->state == 0)) {
        dx = b->x - a->x;
        if (((dx < 0) ? -dx : dx) >= a->sizeX) {
            return 0;
        }

        dz = b->z - a->z;
        if (((dz < 0) ? -dz : dz) >= a->sizeZ) {
            return 0;
        }

        dy = b->y - a->y;
        if (((dy < 0) ? -dy : dy) >= a->sizeY + 0x80) {
            return 0;
        }

        g->state = 1;
        Camera_Shake_80048A20(0);
        Pad_Vibrate_8001418C(0, 1, 3);

        a->flags |= 0x8000;

        if (a->model >= 0) {
            D_800B4E24_roomModels[a->model].areaMask = 0;
        }

        Effect_Break_8006AAC0(a, a->model, 1);

        b->flags |= 0x8000;

        if (b->model >= 0) {
            D_800B4E24_roomModels[b->model].areaMask = 0;
        }

        Effect_Break_8006AAC0(b, b->model, 1);
    }

    return 0;
}

s32 Mechanism_FanInit_8013FC18(Mechanism *g) {
    RoomObj *e;

    e = &D_800EC410_game.roomObjs[g->roomObj];
    g->state = 0;
    g->unk6 = 0;
    g->unk14 = 0;
    D_801413E8_fanSe = -1;
    e->unk1C = 0;
    return 0;
}

// A fan: while either linked entry (watchEntry / watchEntry2; in room 0x0C floor switches: in the game Spike landing on switch 0 started it, ledger 2026-10-09-ingame-tests-round4 S5 dr-fan-cam) is in state 1 it
// ramps the spin up over rampFrames, holds topSpeed for holdFrames and ramps down, spinning room model `model` about z
// with loop SE 0xAD and puff effects. Room object unk1C = spd * pushAtTop / topSpeed is the push strength that
// RoomObjKind09_AreaPush_8008A590 multiplies: in room 0x0C's data the fan box (object 0x16) is a kind-9 area box, kind word
// 0x309. The game's help text names it (PAL .bin 0x2A34AA / 0x2A34DD, room 0x0C's letter, message 23): the
// monkey turns on the fan if they see you, and the wind is strong enough to blow you away.
s32 Mechanism_FanUpdate_8013FC64(Ctrl *c) {
    SVECTOR rot;
    SVECTOR pos;
    RoomObj *obj;
    RoomModel *node;
    s32 a, b;
    s32 spd;
    u16 t;

    obj = &D_800EC410_game.roomObjs[c->roomObj];

    if (c->watchEntry >= 0) {
        a = D_800EC410_game.mechanisms[c->watchEntry].state;
    }

    if (c->watchEntry2 >= 0) {
        b = D_800EC410_game.mechanisms[c->watchEntry2].state;
    }

    if (a == 1 || b == 1) {
        if (c->state == 2) {
            c->timer = 0;
        } else {
            c->state = 1;

            if (D_801413E8_fanSe < 0) {
                D_801413E8_fanSe = Sound_PlayLooped_800879B8(1, 0xAD);
            }
        }
    }

    pos.vz = 0x1400;
    pos.vx = (RAND0() - 0x80) * 3 - 0x300;
    pos.vy = (RAND0() - 0x80) * 3 - 0xC00;

    switch (c->state) {
    case 0:
        spd = 0;
        break;
    case 1:
        if (c->rampFrames < ++c->timer) {
            spd = c->topSpeed;
            c->timer = 0;
            c->state = 2;
            break;
        }

        spd = c->topSpeed * c->timer / c->rampFrames;
        Sound_SetSEPosVolume_80087C0C(0xAD, D_801413E8_fanSe, 0x1000, &D_800B4E24_roomModels[c->model].posX);
        Effect_SpawnFrom_8006974C(0xC9, &pos, D_80141240_fanPuffEffect, 0);
        break;
    case 2:
        spd = c->topSpeed;

        if (c->holdFrames < ++c->timer) {
            c->state = 3;
            c->timer = c->rampFrames;
        }

        Effect_SpawnFrom_8006974C(0xC8, &pos, D_80141240_fanPuffEffect, 0);
        break;
    case 3:
        if (--c->timer < 0) {
            spd = 0;
            c->timer = 0;
            c->state = 0;
            Sound_StopSE_80088144(0xAD, D_801413E8_fanSe);
            D_801413E8_fanSe = -1;
            break;
        }

        spd = c->topSpeed * c->timer / c->rampFrames;
        Sound_SetSEPosVolume_80087C0C(0xAD, D_801413E8_fanSe, 0x1000, &D_800B4E24_roomModels[c->model].posX);
        Effect_SpawnFrom_8006974C(0xC8, &pos, D_80141240_fanPuffEffect, 0);
        break;
    }

    c->angle += spd;
    if (c->angle > 360) {
        c->angle -= 360;
    }

    rot.vy = 0;
    rot.vx = 0;
    rot.vz = (c->angle << 12) / 360;
    node = (RoomModel *)((c->model << 5) + (u32)D_800B4E24_roomModels);
    if ((*node->model & 0xF) == 3) {
        RotMatrixZYX(&rot, node->rotOrMtx);
    }

    obj->unk1C = spd * c->pushAtTop / c->topSpeed;
    return 0;
}

s32 Mechanism_RidePlatformInit_80140098(Mechanism *g) {
    RoomObj *e;

    e = &D_800EC410_game.roomObjs[g->roomObj];
    e->flags = (u16)((e->flags & 0xFFF0) | 1);
    g->unk6 = 0;
    g->state = 0;
    return 0;
}

// D_800EC2F8_playerFloorObj is player.floorObj (+0x58), the room object Spike stands on. In state 0, if Spike is at
// posY >= -0xBFF and posZ >= -0x1FFF, the platform is stepped straight to the end of its outbound run (state 2).
s32 Mechanism_RidePlatformUpdate_801400E4(RidePlatformUpdateObj *g) {
    RoomObj *obj;
    s16 idx;

    idx = g->index;
    obj = &D_800EC410_game.roomObjs[idx];

    switch (g->state) {
    case 0:
        if (D_800EC2A0_player.posY >= -0xBFF && D_800EC2A0_player.posZ >= -0x1FFF) {
            g->state = 2;

            while (obj->unk32 < g->endStep * 2 + 1) {
                Mechanism_RidePlatformStepPath_80140368((RidePlatformStepPathObj *)obj);
            }
        } else if ((D_800EC2F8_playerFloorObj == g->index) && (g->steppedOn == 0)) {
            obj->flags = (obj->flags & 0xFFF0) | 2;
            g->steppedOn = 1;
            g->state = 1;
            Sound_PlaySEAt_80087AF8(0x80, obj);
            g->loopSE = Sound_PlayLooped_800879B8(0, 0x7C);
        } else if ((D_800EC2F8_playerFloorObj < 0) && (g->steppedOn != 0)) {
            g->steppedOn = 0;
        }
        break;
    case 1:
        if (obj->unk32 >= g->endStep * 2 + 1) {
            obj->flags = (obj->flags & 0xFFF0) | 1;
            g->state = 2;
            Sound_PlaySEAt_80087AF8(0x80, obj);
            Sound_StopSE_80088144(0x7C, g->loopSE);
            g->steppedOn = (D_800EC2F8_playerFloorObj == g->index);
        }
        break;
    case 2:
        if ((D_800EC2F8_playerFloorObj == idx) && (g->steppedOn == 0)) {
            obj->flags = (obj->flags & 0xFFF0) | 2;
            g->state = 3;
            g->steppedOn = 1;
            Sound_PlaySEAt_80087AF8(0x80, obj);
            g->loopSE = Sound_PlayLooped_800879B8(0, 0x7C);
        } else if ((D_800EC2F8_playerFloorObj < 0) && (g->steppedOn != 0)) {
            g->steppedOn = 0;
        }
        break;
    case 3:
        if (obj->unk32 == 1) {
            obj->flags = (obj->flags & 0xFFF0) | 1;
            g->state = 0;
            Sound_PlaySEAt_80087AF8(0x80, obj);
            Sound_StopSE_80088144(0x7C, g->loopSE);
            g->steppedOn = (D_800EC2F8_playerFloorObj == g->index);
        }
        break;
    }

    return 0;
}

s32 Mechanism_RidePlatformStepPath_80140368(RidePlatformStepPathObj *obj) {
    RidePlatformStepPathAnim *anim;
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

    anim = &((RidePlatformStepPathAnim *)D_800EC410_game.pathNodes)[obj->unk22];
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
        if (((RidePlatformStepPathAnim *)D_800EC410_game.pathNodes)[obj->unk22].duration <= 0) {
            obj->baseX = ((RidePlatformStepPathAnim *)D_800EC410_game.pathNodes)[obj->unk22].x;
            obj->baseY = ((RidePlatformStepPathAnim *)D_800EC410_game.pathNodes)[obj->unk22].y;
            obj->baseZ = ((RidePlatformStepPathAnim *)D_800EC410_game.pathNodes)[obj->unk22].z;
            obj->unk22 = ((RidePlatformStepPathAnim *)D_800EC410_game.pathNodes)[obj->unk22].next;
            obj->unk32 = 0;
        } else {
            obj->baseX = anim->x;
            obj->baseY = anim->y;
            obj->baseZ = anim->z;
        }
    }

    return 0;
}

s32 Mechanism_ZTriggerInit_8014060C(Unk8014060C *g) {
    g->unk6 = 0;
    g->state = 0;
    return 0;
}

s32 Mechanism_ZTriggerUpdate_8014061C(Mechanism *g) {
    Mechanism *target;
    RoomObj *obj;
    s32 targetIdx;
    s32 modelIdx;

    if (g->state == 0 && g->unk8 < D_800EC2CC_playerPosZ) {
        targetIdx = g->unkA;
        g->state = 1;

        if (targetIdx >= 0) {
            target = &D_800EC410_game.mechanisms[targetIdx];
            obj = &D_800EC410_game.roomObjs[target->roomObj];

            if (target->state == 1) {
                target->state = 2;
                modelIdx = obj->model;
                if (modelIdx >= 0) {
                    D_800B4E24_roomModels[modelIdx].areaMask = 0xFFFF;
                }
            }
        }
    }

    return 0;
}

s32 Mechanism_CycleTiltInit_801406D4(Actor *g) {
    RoomObj *obj;

    obj = D_800EC410_game.roomObjs + g->roomObj;
    obj->baseX = obj->x;
    obj->baseY = obj->y;
    obj->baseZ = obj->z;
    obj->unk32 = obj->sizeX;
    obj->unk34 = obj->sizeY;
    obj->unk36 = obj->sizeZ;
    g->state = 0;
    g->holdTimer = 0;
    g->angle = g->angleMax;
    obj->shape = TiltPanel_UpdateBox_80092404((Arg0 *)g, obj);
    return 0;
}

s32 Mechanism_CycleTiltUpdate_80140768(Arg0 *g) {
    RoomObj *obj;
    s32 state;

    obj = D_800EC410_game.roomObjs + g->roomObj;

    switch (g->state) {
    case 0:
        g->angle -= g->angleDownStep;
        if (g->angle < 0) {
            g->angle = 0;
            g->state = 1;
            g->holdTimer = 0;
        }
        break;
    case 1:
        g->holdTimer++;
        if (g->holdFrames < g->holdTimer) {
            g->state = 2;
            Sound_PlaySEAt_80087AF8(0xAF, obj);
        }
        break;
    case 2:
        g->angle += g->angleUpStep;
        if (g->angleMax < g->angle) {
            g->angle = g->angleMax;
            g->state = 0;
        }
        break;
    }

done:
    obj->shape = TiltPanel_UpdateBox_80092404(g, obj);

    if (g->angleMax / 2 < g->angle) {
        obj->colFlags = 0xE;
    } else {
        obj->colFlags = 6;
    }

    if (g->dir == 1) {
        RoomModel_RotateByDir_80091CE4(3, g->model, g->angle);
    } else {
        RoomModel_RotateByDir_80091CE4(2, g->model, g->angle);
    }

    return 0;
}

s32 Mechanism_TriggeredTiltInit_8014090C(TriggeredTiltInitActor *g) {
    RoomObj *obj;
    s32 tmp4;
    s32 tmp6;

    obj = D_800EC410_game.roomObjs + g->roomObj;
    obj->baseX = obj->x;
    obj->baseY = obj->y;
    tmp4 = ((u16)obj->z);
    obj->baseZ = tmp4;
    tmp6 = ((u16)obj->sizeX);
    obj->unk32 = tmp6;
    obj->unk34 = obj->sizeY;
    obj->unk36 = obj->sizeZ;
    g->state = 0;
    g->unk6 = 0;
    g->angle = 0;
    obj->shape = ((s16 (*)(TriggeredTiltInitActor *, RoomObj *, s32, s32))TiltPanel_UpdateBox_80092404)(g, obj, tmp4, tmp6);

    if (g->dir == 1) {
        RoomModel_RotateByDir_80091CE4(3, g->model, g->angle);
    } else {
        RoomModel_RotateByDir_80091CE4(2, g->model, g->angle);
    }

    return 0;
}

s32 Mechanism_TriggeredTiltUpdate_801409D8(Arg0 *g) {
    RoomObj *obj;
    s32 state;

    obj = D_800EC410_game.roomObjs + g->roomObj;
    state = g->state;
    switch (state) {
    case 0:
        break;
    case 1:
        if (g->angle == g->angleUpStep) {
            Sound_PlaySEAt_80087AF8(0xAF, obj);
        }

        g->angle += g->angleUpStep;
        if (g->angleMax < g->angle) {
            g->angle = g->angleMax;
            g->state = 3;
        }
        break;
    case 3:
        g->angle -= g->angleDownStep;
        if (g->angle < 0) {
            g->angle = 0;
            g->state = 0;
            g->holdTimer = 0;
        }
        break;
    }

    obj->shape = TiltPanel_UpdateBox_80092404(g, obj);

    if (g->angleMax / 2 < g->angle) {
        obj->colFlags = 0xE;
    } else {
        obj->colFlags = 6;
    }

    if (g->dir == 1) {
        RoomModel_RotateByDir_80091CE4(3, g->model, g->angle);
    } else {
        RoomModel_RotateByDir_80091CE4(2, g->model, g->angle);
    }

    return 0;
}

s32 Mechanism_SlideZInit_80140B50(Mechanism *g) {
    RoomObj *obj;
    s16 offset;
    u16 newZ;

    obj = &D_800EC410_game.roomObjs[g->roomObj];
    obj->flags = (obj->flags & 0xFFF0) | 1;
    obj->baseZ = obj->z;

    if (g->unk14 == 0) {
        g->state = 0;
        g->unk6 = 0;
    } else {
        g->state = 2;
        offset = obj->sizeZ * 2;
        g->unk6 = offset;
        newZ = obj->baseZ + offset;
        obj->z = newZ;

        if (obj->model >= 0) {
            D_800B4E24_roomModels[obj->model].posZ = newZ;
        }
    }

    return 0;
}

s32 Mechanism_SlideZUpdate_80140BF4(Mechanism *g) {
    RoomObj *obj;
    s16 newZ;

    obj = &D_800EC410_game.roomObjs[g->roomObj];

    if (g->state == 1) {
        g->unk6 += (obj->sizeZ * 2) / g->unkC;
        if ((s16) g->unk6 > obj->sizeZ * 2) {
            g->unk6 = obj->sizeZ * 2;
            g->state = 2;
            Sound_PlaySE_800878D0(0x80);
        }

        newZ = obj->baseZ + g->unk6;
        obj->z = newZ;

        if (obj->model >= 0) {
            D_800B4E24_roomModels[obj->model].posZ = newZ;
        }
    }

    return 0;
}

s32 Mechanism_FallingFloorInit_80140CF8(Mechanism *g) {
    RoomObj *e = &D_800EC410_game.roomObjs[g->roomObj];

    e->flags = (e->flags & 0xFFF0) | 1;
    e->baseY = e->y;
    g->state = 0;
    g->unk6 = 0;
    g->unk14 = 0;
    return 0;
}

s32 Mechanism_FallingFloorUpdate_80140D4C(FallingFloorUpdateCtrl *ctrl) {
    RoomObj *o = &D_800EC410_game.roomObjs[ctrl->roomObj];
    s32 dx, dy, dz;
    s32 d;
    s16 v;

    switch (ctrl->state) {
    case 0:
        d = Mechanism_FallingFloorMonkeyOn_80141034((s16 *)o);
        if (D_800EC2F8_playerFloorObj == ctrl->roomObj || d != 0) {
            ctrl->state = 1;
            ctrl->unk6 = 0;
        }
        break;
    case 1:
        ctrl->unk6++;
        if (ctrl->delayFrames < ctrl->unk6) {
            ctrl->state = 2;
            ctrl->unk6 = 0;
            ctrl->fallOffset = 0;

            if (ctrl->unk10 != 0) {
                Effect_Spawn_80069918(0x100, o);
                Effect_SpawnWaterGlow_8006EF68(o);
                Effect_SpawnRings_800702E4(o, D_800B1E04_waterRing, 1, 0, 0);
                Sound_PlaySE_800878D0(0x72);
            }
        }
        break;
    case 2:
        ctrl->unk6 += ctrl->fallAccel;
        ctrl->fallOffset += ctrl->unk6;
        if (ctrl->fallDepth < ctrl->fallOffset) {
            ctrl->state = 3;
            ctrl->unk6 = 0;

            if (ctrl->unk10 == 0) {
                o->flags |= 0x8000;
                v = o->baseY;
                o->y = v;

                if (o->model >= 0) {
                    D_800B4E24_roomModels[o->model].posY = v;
                    D_800B4E24_roomModels[o->model].areaMask = 0;
                }
            } else {
                set_y(o, o->baseY + ctrl->fallDepth);
            }
        } else {
            set_y(o, o->baseY + ctrl->fallOffset);
        }
        break;
    case 3:
        dx = D_800EC2A0_player.posX - o->x;
        dy = D_800EC2A0_player.posY - o->y;
        dz = D_800EC2A0_player.posZ - o->z;
        d = SquareRoot0(dx * dx + dy * dy + dz * dz);
        if (ctrl->resetDist < d) {
            ctrl->state = 0;
            ctrl->unk6 = 0;

            if (ctrl->unk10 == 0) {
                o->flags &= 0x7FFF;

                if (o->model >= 0) {
                    D_800B4E24_roomModels[o->model].areaMask = 0xFFFF;
                }
            } else {
                set_y(o, o->baseY);
            }
        }
        break;
    }

    return 0;
}

s32 Mechanism_FallingFloorMonkeyOn_80141034(s16 *box) {
    s32 i;
    s16 top;
    s32 y;

    for (i = 0; i < 8; i++) {
        if (D_800E55C0_monkeys[i].state == 4) {
            if (abs(D_800E55C0_monkeys[i].posZ - box[2]) < box[5]) {
                if (abs(D_800E55C0_monkeys[i].posX - box[0]) < box[3]) {
                    top = box[1];
                    y = D_800E55C0_monkeys[i].posY;
                    if (y >= (top - box[4] - 0x10)) {
                        if (y < top) {
                            return 1;
                        }
                    }
                }
            }
        }
    }

    return 0;
}

s32 Mechanism_StepSE_801410F4(Arg *g) {
    RoomObj *e;

    e = D_800EC410_game.roomObjs + g->roomObj;
    if (e->unk32 == g->seStep) {
        Sound_PlaySEAt_80087AF8(0xAE, e);
    }

    return 0;
}
