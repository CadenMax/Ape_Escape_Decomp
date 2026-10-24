// urban_city.c: Urban City's room code: its enemies and mechanisms, 0x8013D000-0x8014118C,
// Mechanism_DripsInit_8013D000 .. Mechanism_TiltOnceUpdate_80141084 in address order (71 functions). One of the
// developers' original files, recovered from the link layout: it opens the module, at its load address; it runs to
// the end of the module's code, where the data begins (build/tu-map/bns.tsv). Every object starts 16-aligned here,
// so only 18 of its function starts could begin an object unseen (16-aligned, no padding before them); none of them
// shows anything either way, so it is one file as far as the layout shows. The file name is ours: no string in the
// module names a source file. It builds in 2 parts (docs/build.md), because no single setting of this build
// reproduces the whole file: most of it with GCC 2.8.1 -O2 -G0 -mhard-float and gas; ZakoAI_Type3E_Init_8013D9C4:
// GCC 2.8.1 -O2 -G0 -fno-schedule-insns with gas.
#include "ctx.h"
#include "game.h"
#include "pad.h"
#include "zako.h"
#include "player.h"
#include "roommodel.h"
#include "roomobj.h"

#define RAND0() (t = D_800AE9D0_rand1 * 5 + 1, D_800AE9D0_rand1 = t, t >> 8)

#define RAND1() (t = D_800AE9D2_rand2 * 5 + 1, D_800AE9D2_rand2 = t, t >> 8)

typedef struct Actor {
    u8 pad0[4];
    s16 unk4;
    u8 pad6[0x32 - 0x6];
    u8 unk32;
    u8 unk33;
    u8 pad34[4];
    s32 unk38;
    u8 pad3C[4];
    s32 unk40;
} Actor;

typedef struct SndEntry {
    s16 unk0; // 0x0
    s16 x;                              // 0x02 drip source position
    s16 y;                              // 0x04
    s16 z;                              // 0x06
    s16 unk8; // 0x8
    s16 reload;                         // 0x0A frames between drips (copied to the slot's reload)
    s16 unkC; // 0xC
    s16 unkE; // 0xE
} SndEntry;

typedef struct SndHeader {
    u16 magic;                          // 0x00 0x452E (".E"), checked with unk2 == 0x46 ('F'): a ".EF" list
    u8 unk2;                            // must be 0x46 'F' (".EF" with magic), else the init returns 1 with no drips
    u8 unk3; // 0x3
    u8 count;                           // 0x04 drip sources in the list (clamped to 0x20)
    u8 pad5[3]; // 0x5
    SndEntry items[1];                  // 0x08 the 0x10-byte source records
} SndHeader;

typedef struct SndSlot {
    s16 x;                              // 0x00 current position (DripsUpdate Puff.x)
    s16 y;                              // 0x02 (Puff.y)
    s16 z;                              // 0x04 (Puff.z)
    s16 gy;                             // 0x06 ground height under the source (Ground_GetHeight); the drip lands there (Puff.gy)
    s16 sx;                             // 0x08 start position (Puff.sx)
    s16 sy;                             // 0x0A (Puff.sy)
    s16 sz;                             // 0x0C (Puff.sz)
    s8 active;                          // 0x0E 0 = waiting for timer (Puff.active)
    s8 padF[0x18 - 0xF]; // 0x0F
    s16 timer;                          // 0x18 frames until the next drip (Puff.timer)
    s16 reload;                         // 0x1A timer reload (Puff.reload)
    s8 pad1C[4]; // 0x1C
} SndSlot;

typedef struct {
    u32 addr:24;
    u32 len:8;
} Tag;

typedef struct {
    Tag tag;
    u32 c0;
    u32 xy0;
    u32 uv0;
    u32 xy1;
    u32 uv1;
    u32 xy2;
    u16 uv2;
    u16 pad2;
    u32 xy3;
    u16 uv3;
    u16 pad3;
} PolyFT4;

typedef struct {
    s16 x, y, z;
    s16 gy;
    s16 sx, sy, sz;
    u8 active;
    u8 tick;
    s16 u10;
    s16 size;
    s16 u14;
    u8 phase;
    u8 pad17;
    s16 timer;
    s16 reload;
    u8 u, v;
    u8 pad1E, pad1F;
} Puff;

typedef struct {
    s32 otz;
    s32 sxy;
} Scr;

typedef struct {
    s16 x;
    s16 y;
    s16 z;
} Vec3s;

typedef struct {
    u8 pad0[0x14];
    s32 boneMats;                       // 0x14 Zako.boneMats: the matrix rotated by rx..rz
    u8 pad18[0xC];
    s32 x;
    s32 y;
    s32 z;
    u8 pad30[0x2C];
    s16 animFrame;                      // 0x5C Zako.animFrame offset, 0 at scatter
    u8 pad5E[0x2];
    s16 unk60;
    s16 unk62;
    s16 unk64;
    s16 unk66;
    u8 pad68[0x8];
    s16 vx;                             // 0x70 same field as UpdateParts Obj.vx
    s16 vy;                             // 0x72 same field as UpdateParts Obj.vy
    s16 vz;                             // 0x74 same field as UpdateParts Obj.vz
    s16 rvx;                            // 0x76 same field as UpdateParts Obj.rvx
    s16 rvy;                            // 0x78 same field as UpdateParts Obj.rvy
    s16 rvz;                            // 0x7A same field as UpdateParts Obj.rvz
    s16 rx;                             // 0x7C same field as UpdateParts Obj.rx
    s16 ry;                             // 0x7E same field as UpdateParts Obj.ry
    s16 rz;                             // 0x80 same field as UpdateParts Obj.rz
    s16 active;                         // 0x82 same field as UpdateParts Obj.active
} Deb;

typedef struct {
    u8 pad0[0x8];
    s16 bone;                           // 0x08 bone index (D_800E78C0_zakoAttachPoints record)
    s16 vertex;                         // 0x0A vertex index (-1 = the bone origin); 0xCA/0 when swing, else 0xD7/0xD9
} Sub;

typedef struct {
    u16 x;                              // 0x00 beam point position (AimBeam: midpoint of attach0/attach1)
    u16 y;                              // 0x02
    u16 z;                              // 0x04
    u16 dirX;                           // 0x06 direction.vx (VectorNormalSS of player - point, in AimBeam), then rescaled *15>>10; UpdateBeam adds it to x
    u16 dirY;                           // 0x08 direction.vy slot for VectorNormalSS; AimBeam then overwrites it with ((dirX*15>>10)*15>>10) (not a y value); UpdateBeam adds it to x
    u16 dirZ;                           // 0x0A direction.vz slot for VectorNormalSS; AimBeam then overwrites it with the same value as dirY (not a z value); UpdateBeam adds it to x
    u8 padC[0x6C];
} Sprite;

typedef struct Prim {
    u8 pad0[0x18];
    s16 unk18;
    u8 pad1A[0x1C - 0x1A];
    s16 unk1C;
} Prim;

typedef struct {
    short x, y, z;
    SVECTOR direction;
} Effect;

typedef struct AnimEntry {
    u16 start;                          // first frame
    u16 end;                            // last frame
} AnimEntry;

typedef struct Unk88Entry {
    u16 start;                          // first frame
    u16 end;                            // last frame
} Unk88Entry;

typedef struct SubStruct {
    u8 unk00[0x24];
    u16 anim9Start;                     // animTable[9].start
} SubStruct;

typedef struct Entry {
    u16 start;                          // first frame
    u16 end;                            // last frame
} Entry;

typedef struct Type6ACheckHitObj {
    char pad0[0x24];
    s16 unk24;
} Type6ACheckHitObj;

typedef struct UnkSub {
    u8 pad0[0x18];
    u16 anim6Start;                     // animTable[6].start
} UnkSub;

typedef struct Sub8013EBD4 {
    char pad0[0xC];
    u16 anim3Start;                     // animTable[3].start
} Sub8013EBD4;

typedef struct Unk88 {
    u16 start;                          // first frame
    u16 end;                            // last frame
} Unk88;

typedef struct Type6ASwingNextAnimSub {
    char pad0[0x1C];
    s16 anim7Start;                     // animTable[7].start
    s16 unk1E;
    s16 anim8Start;                     // animTable[8].start
} Type6ASwingNextAnimSub;

typedef struct Vec3s16 {
    s16 x;
    s16 y;
    s16 z;
} Vec3s16;

typedef struct Sub88 {
    char pad0[0x28];
    u16 anim10Start;                    // animTable[10].start
} Sub88;

typedef struct SubB {
    u16 anim0Start;                     // animTable[0].start
    u16 unk2; // 0x02
    u16 unk4; // 0x04
    u16 unk6; // 0x06
    u16 anim2Start;                     // animTable[2].start
} SubB;

typedef struct Entity {
    u8 unk00[0x7E];
    u8 type;                            // 0x7E Zako.type
    u8 anim;                            // 0x7F Zako.anim
} Entity;

typedef struct Pos3 {
    s16 x;
    s16 y;
    s16 z;
} Pos3;

typedef union U28 {
    u16 h;
    s32 w;
} U28;

typedef union UE0 {
    u32 w;
    u16 h[2];
} UE0;

typedef struct {
    s16 type;                           // 0x00 Mechanism.type
    s16 state;                          // 0x02 Mechanism.state
    s16 roomObj;                        // 0x04 Mechanism.roomObj
    u16 angle;                          // 0x06 turn about z, 0 .. 0x400 (rot.vz = -angle)
    s16 angleStep;                      // 0x08 added to the angle per frame while turning
    s16 unk0A;
    s16 model;                          // 0x0C room model turned (-1 = none)
    s16 unk0E;
    s16 unk10;
    s16 watchEntry;                     // 0x12 spawn entry whose non-zero unk6 starts the turn
} TipUpInitEntity;

typedef struct Unk80140B78 {
    s8 unk0[6];
    s16 angle;                          // 0x06 bar angle, zeroed at init
} Unk80140B78;

typedef struct Vec2s {
    s16 x;
    s16 z;
    s16 unk4;
    s16 unk6;
} Vec2s;

typedef struct Vec3l {
    s32 x;
    s32 z;
    s32 d;
    s32 unkC;
} Vec3l;

typedef struct Unk8005815CSub {
    s32 x;                              // CollisionShape.x
    s32 y;                              // CollisionShape.y
    s32 z;                              // CollisionShape.z
    s32 moveX;                          // CollisionShape.moveX
    s32 moveY;                          // CollisionShape.moveY
    s32 moveZ;                          // CollisionShape.moveZ
    SVECTOR unk18;
    s16 radius;                         // CollisionShape.radius
    s16 height;                         // CollisionShape.height
    s16 unk24;
    s16 flags;                          // CollisionShape.flags
} Unk8005815CSub;

typedef struct Struct932A8 {
    s16 type;                           // 0x00 Mechanism.type
    s16 state;                          // 0x02 Mechanism.state
    s16 roomObj;                        // 0x04 Mechanism.roomObj
    s16 angle;                          // 0x06 bar angle about x, 0 .. 0x1000
    s16 unk8;
    s16 speed;                          // 0x0A added to the angle each frame (sign = direction)
    s16 model;                          // 0x0C room model turned (-1 = off)
    s16 hitRadius;                      // 0x0E distance from a bar that hits Spike, and the hit sphere's radius
    s16 length;                         // 0x10 reach of a bar from its centre
    s16 rangeX;                         // 0x12 the hit test is skipped while |model posX - player posX| exceeds this
} Struct932A8;

typedef struct Arg {
    s16 type;                           // 0x00 Mechanism.type
    s16 state;                          // 0x02 Mechanism.state
    s16 roomObj;                        // 0x04 Mechanism.roomObj
    s16 timer;                          // 0x06 frames counted up in state 0 (see DelayedAppearUpdate)
} Arg;

typedef struct Msg {
    s16 type;                           // 0x00 Mechanism.type
    s16 state;                          // 0x02 Mechanism.state
    s16 roomObj;                        // 0x04 Mechanism.roomObj
    s16 timer;                          // 0x06 frames counted up in state 0
    s16 delay;                          // 0x08 frames before the model is shown and the box set to mode 2
    s16 chunkIdx;                       // 0x0A index into D_801414C8_boxChunks, the record given to Effect_SpawnChunks_80070310
    s16 unkC;                           // chunks spawn when the box's unk32 (path step counter for kinds 2/8/12/14, roomobj.h) equals unkC*2+1
} Msg;

typedef struct Anim {
    s8 pad0[0xC]; // 0x00
} Anim;

typedef struct Arg0 {
    s16 type;                           // 0x00 Mechanism.type
    s16 state;                          // 0x02 Mechanism.state
    s16 roomObj;                        // 0x04 Mechanism.roomObj
    s16 unk6; // 0x06
    u8 pad8[0xE]; // 0x08
    s16 angle;                          // 0x16 Mechanism.unk16 slot; here the tilt angle (TiltPanel_UpdateBox reads it)
} Arg0;

typedef struct TiltOnceUpdateActor {
    s16 type;                           // 0x00 Mechanism.type
    s16 state;                          // 0x02 Mechanism.state
    s16 roomObj;                        // 0x04 Mechanism.roomObj
    s16 unk6;
    s16 dir;                            // 0x08 direction 0-7 read by TiltPanel_UpdateBox
    s16 angleMax;                       // 0x0A largest tilt; reaching it ends the tilt (state 2)
    s16 model;                          // 0x0C room model tilted (RoomModel_RotateByDir idx)
    s16 angleStep;                      // 0x0E added to the angle each frame in state 1 (TiltPanel's angleStep, at +0x12, is subtracted instead)
    s16 unk10;
    s16 unk12;
    s16 unk14;
    s16 angle;                          // 0x16 Mechanism.unk16 slot; the tilt angle
} TiltOnceUpdateActor;

typedef struct TiltOnceUpdateSub {
    u8 pad0[0x10];
    s16 shape;                          // 0x10 RoomObj.shape
    s16 unk12;
    s16 colFlags;                       // 0x14 RoomObj.colFlags
    u8 pad16[0x22];
} TiltOnceUpdateSub;

struct BigThing {
    u8 pad0[0x8214];
    TiltOnceUpdateSub *roomObjs;                      // 0x8214 Game.roomObjs
};

extern Game D_800EC410_game;
extern u8 D_801418F0_dripCount;
extern SndSlot D_801414F0_drips[];
extern u8 *D_800EC414_gamePrim;
extern MATRIX D_800E7980_viewMatrix;
extern Pad D_800E53E0_pad;
extern s32 D_800EC2C8_playerPosY;
extern u16 D_800AE9D2_rand2;
extern u8 D_801411D0_landingRing[];
extern Deb D_80141908_type6AParts[7];
extern u16 D_800AE9D0_rand1;
extern u8 D_800E7DC0_projVerts[];
extern u8 D_801418F8_type6ABeam[];
extern Player D_800EC2A0_player;
extern s16 D_800E78A0_zakoCount;
extern Zako D_800E6A20_zako[];
extern int D_80141278_chargeBurstRing;
extern u8 D_80141224_chargeTrailCone[];
extern RoomModel *D_800B4E24_roomModels;
extern s32 D_800EC2C4_playerPosX;
extern Anim D_801414C8_boxChunks[];

extern s32 Ground_GetHeight_80043420(s32, s32, s32);
extern void SetRotMatrix(MATRIX *);
extern void SetTransMatrix(MATRIX *);
extern void Zako_TakeHit_80052600(Zako *);
extern void Zako_PlayHitEffect_80052884(Zako *);
extern void Zako_StepOrbitAngle_80055A08(Zako *, s32);
extern s32 rsin(s32 angle);
extern int abs(int);
extern void Zako_ChasePlayer_80055C20(Zako *, s32);
extern void Obj_ApplyVelocity_80055510(Zako *);
extern void Obj_TurnToward_8005687C(Zako *, s16, s16, s32, s32);
extern void Zako_SetForwardVel_80056220(Zako *, s32);
extern void Zako_InitOrbit_80055F3C(Zako *, s32);
extern void Zako_OrbitHome_80055E8C(Zako *, s32);
extern s32 Zako_SeesPlayer_800567D8(Zako *, s32, s32, s32);
extern s32 Obj_Countdown_800558AC(Zako *, s32);
extern s32 Zako_PopHitResult_8005830C(Zako *, s32);
extern void Zako_AddHitSphereNear_80058240(Zako *, s32, s32, s32, s32, s32, s32);
extern s32 Math_InSquareXZ_80056E9C(s32 x, s32 y, s32 z);
extern s32 Math_AngleXZ_80046360(s32, s32);
extern void Effect_SpawnRings_800702E4(int a, u8 *b, int c, int d, void *e);
extern void Zako_SetTypeModel_80052058(Zako *, int);
extern void Zako_GetAnimTable_800520C8(Deb *, s32);
extern s32 Effect_Spawn_80069918(s32, SVECTOR *);
extern void Obj_PlaySE_80055424(Zako *, s32);
extern s32 Obj_IsOffscreen_80051430(s32 *, s32, s32);
extern void RotMatrixYXZ(s16 *, s32);
extern void Model_PoseBones_800157A0(Deb *, s32);
extern void Model_ProjectVerts_80016A80(Deb *);
extern void Model_DrawEnvOrLit_80016EDC(u8 *, u8 *, Deb *);
extern void Effect_SpawnPuff_8006D5A8(SVECTOR *pos);
extern s32 Sound_AddLoopEntry_8008850C(s32 arg0, s32 arg1, void *arg2);
extern void Sound_FreeLoopSlot_800881F8(s32);
extern void Effect_DrawTexturedSphere_8006E614(Sprite *, s32, s32, s32);
extern Prim *Zako_AddGrabHitSphere_80058344(Zako *, Sprite *, s16);
extern void VectorNormalSS(SVECTOR *, SVECTOR *);
extern void Effect_DrawBolt_8006F2D4(SVECTOR *, u8 *, s32);
extern void Zako_TurnToPlayer_8005698C(Zako *);
extern void Sound_PlaySE_800878D0(s32);
extern Type6ACheckHitObj *Collision_GetShape_800721D0(s32);
extern s32 Collision_GetType_80072214(s32);
extern s32 Zako_IsPlayerOutOfRange_8005656C(Zako *, s32, s32, s32, s32);
extern void Zako_WalkSnap_80055480(Zako *);
extern s32 Zako_AnimPhaseWave_80056030(Zako *, s32, s32, s32);
extern void Zako_WalkToXZ_80055AC0(Zako *, s16, s16, s16);
extern s32 rcos(s32 angle);
extern void Effect_SpawnZigzag_80070BD0(void *, s32, s32, s32);
extern s32 Zako_AllocAttachPoint_80057160(Zako *, s32, s32);
extern void Zako_WarpToPathPoint_80058658(Zako *, s32);
extern void Zako_FacePathPoint_8005868C(Zako *, s32);
extern void Zako_DisableCollision_80051E54(Zako *);
extern void Zako_EmptyStub_80058154(Zako *, s16);
extern void Zako_DropItems_8005218C(Zako *);
extern void Effect_Explosion_8006B450(s16, s16, s16);
extern void Zako_Kill_80051EB8(Zako *, s32);
extern s32 Player_WithinXZ_80057114(s16, s16, s16);
extern void Zako_EnableCollision_80051DEC(Zako *);
extern void Zako_ClampAnimFrame_800570F4(Zako *, s32);
extern s32 Zako_FallToGround_800564AC(Zako *);
extern void Zako_SetAnimSet_80052154(Zako *, int);
extern void Zako_Respawn_80056B04(void *, void *, s32);
extern void Zako_SpawnHitEffect_800573C0(Zako *z, s32 arg1, s32 arg2, s32 arg3);
extern void Zako_SpawnEffect_80057524(Zako *, s32, s32, s32, s32);
extern void Zako_Wander_80055DE0(Zako *, s32, s32);
extern void Zako_RunFromPlayer_80056148(Zako *, s32);
extern s32 Zako_UpdateLeap_800572EC(Zako *);
extern void Effect_DrawGlow_8006AC50(Pos3 *, s32, s32);
extern void Zako_MoveAboveGround_80056400(int z, int arg1);
extern s32 Zako_MoveToPoint_80055738(Zako *, s16, s16, s16, s32);
extern void Zako_ReturnToHomeY_80055BBC(Zako *, s32);
extern void Zako_StepSpeedRamp_80056DE4(Zako *, s32, s32, s32);
extern s16 Zako_GetGroundY_80056C78(Zako *, s32, s32, s32);
extern void RotMatrixZYX(SVECTOR *g, s32 arg1);
extern u32 Math_PointToLineXZ_800934D8(Vec2s *, Vec2s *, s16, Vec3l *);
extern Unk8005815CSub *Collision_AllocShape_80072280(void);
extern void Collision_Set_80071EA4(s32, void *, void *);
extern void Effect_SpawnChunks_80070310(RoomObj *, Anim *);
extern void Sound_PlaySEAt_80087AF8(s32, RoomObj *);
extern s16 TiltPanel_UpdateBox_80092404(TiltOnceUpdateActor *, TiltOnceUpdateSub *);
extern void RoomModel_RotateByDir_80091CE4(s32, s32, s32);

static inline void setquad(PolyFT4 *p, s16 x, s16 y, s16 w, s16 h) {
    p->xy0 = (y << 16) | (x & 0xFFFF);
    p->xy1 = (y << 16) | ((x + w) & 0xFFFF);
    p->xy2 = ((y + h) << 16) | (x & 0xFFFF);
    p->xy3 = ((y + h) << 16) | ((x + w) & 0xFFFF);
}

// ---- Mechanisms -----------------------------------------------------------

s32 Mechanism_DripsInit_8013D000(Actor *actor) {
    SndHeader *hdr;
    SndEntry *ent;
    s32 i;
    s16 tmp;

    D_801418F0_dripCount = 0;
    hdr = D_800EC410_game.effData;
    ent = hdr->items;

    if ((hdr->magic != 0x452E) || (hdr->unk2 != 0x46)) {
        return 1;
    }

    D_801418F0_dripCount = hdr->count;
    if (D_801418F0_dripCount > 0x20) {
        D_801418F0_dripCount = 0x20;
    }

    for (i = 0; i < D_801418F0_dripCount; i++) {
        D_801414F0_drips[i].active = 0;
        tmp = ent[i].x;
        D_801414F0_drips[i].x = tmp;
        D_801414F0_drips[i].sx = tmp;
        tmp = ent[i].y;
        D_801414F0_drips[i].y = tmp;
        D_801414F0_drips[i].sy = tmp;
        tmp = ent[i].z;
        D_801414F0_drips[i].z = tmp;
        D_801414F0_drips[i].sz = tmp;
        D_801414F0_drips[i].gy = Ground_GetHeight_80043420(ent[i].x, ent[i].y + 0x200, ent[i].z);
        if (D_801414F0_drips[i].gy < ent[i].y) {
            D_801414F0_drips[i].gy = Ground_GetHeight_80043420(ent[i].x, ent[i].y + 0x1000, ent[i].z);
        }

        D_801414F0_drips[i].timer = 1;
        D_801414F0_drips[i].reload = ent[i].reload;
    }

    return 0;
}

s32 Mechanism_DripsUpdate_8013D15C(void) {
    Scr *scr;
    Puff *e;
    PolyFT4 *p;
    Tag *ot;
    s32 i;
    u16 sx;
    s16 sy;
    s16 w, h;
    s16 x0;
    s16 y0;
    s32 xy;

    scr = (Scr *)0x1F800000;

    if (D_801418F0_dripCount == 0) {
        return 0;
    }

    e = ((Puff *)&D_801414F0_drips);
    for (i = 0; i < D_801418F0_dripCount; i++, e++) {
        if (e->active == 0) {
            if (--e->timer == 0) {
                e->tick = 0;
                e->active = 1;
                e->timer = e->reload;
                e->x = e->sx;
                e->u14 = 0;
                e->u10 = 0;
                e->size = 0;
                e->y = e->sy;
                e->z = e->sz;
                e->phase = 0;
                *(u32 *)&((Puff *)&D_801414F0_drips)[i].u = 0x170F60C0;
            }
        }
    }

    e = ((Puff *)&D_801414F0_drips);
    for (i = 0; i < D_801418F0_dripCount; i++, e++) {
        if (e->active != 0) {
            switch (e->phase) {
            case 0:
                if (e->tick == 10) {
                    e->u += 0x10;
                }

                if (e->tick == 0x22) {
                    e->u += 0x10;
                }

                if (e->tick >= 0x22) {
                    e->size += 0xF;
                    if (e->size > 0x60) {
                        e->size = 0x60;
                    }

                    e->y += e->size;
                    if (e->gy < e->y) {
                        e->y = e->gy;
                        e->tick = 0;
                        *(u32 *)&e->u = 0x070F20B0;
                        e->phase++;
                    }
                }
                break;
            case 1:
                e->v += 8;

                if (e->tick >= 3) {
                    e->active = 0;
                }
                break;
            }

            e->tick++;
        }
    }

    SetRotMatrix(&D_800E7980_viewMatrix);
    SetTransMatrix(&D_800E7980_viewMatrix);
    e = ((Puff *)&D_801414F0_drips);
    ot = (Tag *)D_800EC410_game.db[D_800EC410_game.bufIdx].ot;
    p = D_800EC410_game.prim;

    for (i = 0; i < D_801418F0_dripCount; i++, e++) {
        if (e->active == 0) {
            continue;
        }

        gte_ldv0(e);
        gte_rtps();
        gte_stsxy(&scr->sxy);
        gte_stszotz(&scr->otz);

        if ((u32)(scr->otz - 1) >= 0x7FF) {
            continue;
        }

        sx = scr->sxy;
        sy = scr->sxy >> 16;

        if ((u16)(sx + 0x20) >= 0x1C1) {
            continue;
        }

        if (sy < -0x20) {
            continue;
        }

        if (sy > 0x120) {
            continue;
        }

        w = 0xCD0 / scr->otz;
        h = 0xC2C / scr->otz;
        x0 = sx - w / 2;
        y0 = sy - h / 2;

        switch (e->phase) {
        case 0:
            p->tag.len = 9;
            p->c0 = 0x2E5A3728;
            setquad(p, x0, y0, w, h);
            p->uv0 = ((e->v << 8) | e->u) | 0x7CAC0000;
            p->uv1 = ((e->v << 8) | (e->u + 0xF)) | 0x3C0000;
            p->uv2 = e->u | ((e->v + 0x17) << 8);
            p->uv3 = ((e->v + 0x17) << 8) | (e->u + 0xF);
            p->tag.addr = ot[scr->otz].addr;
            ot[scr->otz].addr = (u32)p;
            p++;
            break;
        case 1:
            p->tag.len = 9;
            p->c0 = 0x2E6E4B3C;
            setquad(p, x0, y0, w, h);
            p->uv0 = ((e->v << 8) | e->u) | 0x7CAC0000;
            p->uv1 = ((e->v << 8) | (e->u + 0xF)) | 0x3C0000;
            p->uv2 = e->u | ((e->v + 7) << 8);
            p->uv3 = ((e->v + 7) << 8) | (e->u + 0xF);
            p->tag.addr = ot[scr->otz].addr;
            ot[scr->otz].addr = (u32)p;
            p++;
            break;
        }
    }

    D_800EC414_gamePrim = (u8 *)p;
    return 0;
}

// ---- Zako type 0x6A -------------------------------------------------------

s32 ZakoAI_Type6A_IsStickShaken_8013D770(void) {
    if ((D_800E53E0_pad.rightTravel >= 0x641) || (D_800E53E0_pad.leftTravel >= 0x641)) {
        return 1;
    }

    return 0;
}

// ---- Zako type 0x3E -------------------------------------------------------

// Empty. ZakoAI_Type3E_Init calls it; in Jungle River (037800) the same slot starts the type's loop SE, here it does nothing.
void ZakoAI_Type3E_Nop_8013D7B0(void) {

}

// Empty. ZakoAI_Type3E_Die and ZakoAI_Type3E_CheckHit call it, where 037800's Type 0x3E stops its loop SE.
void ZakoAI_Type3E_Nop_8013D7B8(void) {

}

void ZakoAI_Type3E_Die_8013D7C0(s32 z) {
    ZakoAI_Type3E_Nop_8013D7B8();
    Zako_SpawnHitEffect_800573C0((Zako *)z, 0, 0, 0);
    Obj_PlaySE_80055424((Zako *)z, 0x5F);
    Zako_Kill_80051EB8((Zako *)z, 1);
}

void ZakoAI_Type3E_CheckHit_8013D810(Zako *z) {
    if ((z->contact >> 0x1C) == 0xB) {
        ZakoAI_Type3E_Nop_8013D7B8();
        Zako_TakeHit_80052600(z);
        Zako_PlayHitEffect_80052884(z);
    }
}

void ZakoAI_Type3E_SetVelY_8013D85C(Zako *z, s32 vel, s32 maxVel) {
    Zako_StepOrbitAngle_80055A08(z, 0x3C);

    if (maxVel < abs(vel)) {
        vel = (vel > 0) ? maxVel : -maxVel;
    }

    z->velY = (s16) (vel + ((rsin(z->orbitAngle) * 0x1E) >> 0xC));
}

void ZakoAI_Type3E_ChasePlayer_8013D8E8(Zako *z) {
    s32 targetY;

    Zako_ChasePlayer_80055C20(z, 0x12);
    targetY = z->posY + 0x100;
    ZakoAI_Type3E_SetVelY_8013D85C(z, (D_800EC2C8_playerPosY - targetY) >> 3, 0x32);
    Obj_ApplyVelocity_80055510(z);
}

void ZakoAI_Type3E_ReturnHome_8013D93C(Zako *z) {
    Obj_TurnToward_8005687C(z, (s16)(z->homeX - z->posX), (s16)(z->homeZ - z->posZ), 0, z->turnSpeed);
    Zako_SetForwardVel_80056220(z, 0x12);
    ZakoAI_Type3E_SetVelY_8013D85C(z, (z->homeY - z->posY) >> 2, 0x14);
    Obj_ApplyVelocity_80055510(z);
}

void ZakoAI_Type3E_Init_8013D9C4(Zako *obj) {
    s32 n = 0x32;

    obj->turnSpeed = 0x7D;
    obj->attack = 1;
    obj->collFlags = 0x103;
    obj->size = 4;
    obj->radius = 0x1E;
    obj->weight = 0xA;
    obj->shadowSize = n;
    obj->height = n;
    obj->orbitAngle = 0;
    obj->drops = 0;
    obj->flags.w &= ~0x1000;
    ZakoAI_Type3E_Nop_8013D7B0();
    Zako_InitOrbit_80055F3C(obj, n);
    obj->anim = 0;
    obj->animFrame = *obj->animTable;
}

void ZakoAI_Type3E_Update_8013DA5C(Zako *z) {
    s32 dy;
    u16 rnd;

    if (!((z->flags.w >> 3) & 1)) {
        ((void (*)(void))ZakoAI_Type3E_Init_8013D9C4)(); // takes z; it arrives through a0
        z->flags.w |= 8;
    }

    switch (z->state) {
    case 1:
        Zako_OrbitHome_80055E8C(z, 0x32);
        z->velY = 0;
        Obj_ApplyVelocity_80055510(z);

        if ((z->homeY < D_800EC2C8_playerPosY) && ((D_800EC2C8_playerPosY - z->homeY) < 0x800) &&
            (Zako_SeesPlayer_800567D8(z, 0x168, -0x1000, 0x400) != 0)) {
            z->state = 2;
            z->turnSpeed = 0x71;
            rnd = (D_800AE9D2_rand2 * 5) + 1;
            D_800AE9D2_rand2 = rnd;
            Obj_Countdown_800558AC(z, ((((u32) rnd >> 8) * 5) >> 6) + 0x28);
        }
        break;
    case 2:
        ZakoAI_Type3E_ChasePlayer_8013D8E8(z);

        if (Zako_PopHitResult_8005830C(z, 0) == 6) {
            ZakoAI_Type3E_Die_8013D7C0((s32)z);
            return;
        }

        z->hit[0] = ((s32 (*)(Zako *, s32, s32, s32, s32, s32, s32))Zako_AddHitSphereNear_80058240)(z, 0x32, (s16) z->posX, (s16) z->posY,
                                    (s16) z->posZ, z->attack, z->collFlags);

        if (Obj_Countdown_800558AC(z, -1) == 0) {
            z->state = 3;
        }
        break;
    case 3:
        ZakoAI_Type3E_ReturnHome_8013D93C(z);

        if (Math_InSquareXZ_80056E9C(z->homeX - z->posX, z->homeZ - z->posZ, z->areaRadius) != 0) {
            dy = z->homeY - z->posY;
            if (dy >= 0 ? dy < 0x14 : (z->posY - z->homeY) < 0x14) {
                z->orbitAngle = (Math_AngleXZ_80046360(z->posX - z->homeX, z->posZ - z->homeZ) + 0x1400) % 0x1000;
                z->state = 1;
                z->velY = 0;
                z->turnSpeed = 0x7D;
                z->posY = z->homeY;
            }
        }
        break;
    }

    ZakoAI_Type3E_CheckHit_8013D810(z);
}

// ---- Zako type 0x6A -------------------------------------------------------

void ZakoAI_Type6A_LandingRing_8013DCD4(Zako *self) {
    Vec3s pos;

    pos.x = self->posX;
    pos.y = self->posY - 0x1E;
    pos.z = self->posZ;
    Effect_SpawnRings_800702E4((int)&pos, (u8 *)D_801411D0_landingRing, 1, 0, (void *)0);
}

void ZakoAI_Type6A_ScatterParts_8013DD24(Zako *obj) {
    Deb *p;
    s32 i;
    u16 t;

    for (i = 0; i < 7; i++) {
        p = &D_80141908_type6AParts[i];
        ((s32 (*)(Deb *, s32))Zako_SetTypeModel_80052058)(p, i + 0x8F);
        Zako_GetAnimTable_800520C8(p, i + 0x8F);
        p->unk64 = 0x1000;
        p->animFrame = 0;
        p->unk62 = 0;
        p->unk60 = 0;
        p->unk66 = 3;
        p->x = obj->posX + RAND1() - 0x80;
        p->y = obj->posY - RAND1();
        p->z = obj->posZ + RAND1() - 0x80;
        p->vx = (RAND0() - 0x80) / 4;
        p->vz = (RAND0() - 0x80) / 4;
        p->vy = -RAND0() / 4 - 0x40;
        p->rvx = ((u16)(RAND0() % 6U) << 12) / 360;
        p->rvy = ((u16)(RAND0() % 6U) << 12) / 360;
        p->rvz = ((u16)(RAND0() % 6U) << 12) / 360;
        p->rz = 0;
        p->ry = 0;
        p->rx = 0;
        p->active = 1;
    }
}

void ZakoAI_Type6A_UpdateParts_8013E010(Zako *self) {
    SVECTOR pos;
    s32 i;
    Deb *parts;

    parts = D_80141908_type6AParts;

    for (i = 0; i < 7; i++) {
        Deb *o = parts + i;

        if (o->active == 0) {
            continue;
        }

        o->x += o->vx;
        o->y += o->vy;
        o->z += o->vz;
        o->vy += 7;
        pos.vx = o->x;
        pos.vy = o->y;
        pos.vz = o->z;

        if (self->homeY < o->y) {
            o->active = 0;
            pos.vy = self->homeY - 0x32;
            Effect_Spawn_80069918(0x102, &pos);
            Obj_PlaySE_80055424(self, 0x6E);
            continue;
        }

        o->rx = (o->rx + o->rvx) % 0x1000;
        o->ry = (o->ry + o->rvy) % 0x1000;
        o->rz = (o->rz + o->rvz) % 0x1000;

        if (Obj_IsOffscreen_80051430(&o->x, 0, 0) == 0) {
            RotMatrixYXZ(&o->rx, o->boneMats);
            Model_PoseBones_800157A0(o, 3);
            Model_ProjectVerts_80016A80(o);
            Model_DrawEnvOrLit_80016EDC((u8 *)D_800EC410_game.db[D_800EC410_game.bufIdx].ot, D_800E7DC0_projVerts, o);
            Effect_Spawn_80069918(7, &pos);
            Effect_SpawnPuff_8006D5A8(&pos);
        }
    }
}

void ZakoAI_Type6A_StartLoopSE_8013E220(Zako *z) {
    if (z->loopSE == -1) {
        z->loopSE = Sound_AddLoopEntry_8008850C(0x7066, 0x1000, &z->posX);
    }
}

void ZakoAI_Type6A_StopLoopSE_8013E260(Zako *z) {
    s8 slot;

    slot = z->loopSE;
    if (slot != -1) {
        Sound_FreeLoopSlot_800881F8(slot);
    }

    z->loopSE = -1;
}

void ZakoAI_Type6A_SetAttachPoints_8013E2A4(Zako *z, s32 swing) {
    if (swing != 0) {
        ((Sub *)z->attach0)->bone = 0x10;
        ((Sub *)z->attach0)->vertex = 0xCA;
        ((Sub *)z->attach1)->bone = 0x11;
        ((Sub *)z->attach1)->vertex = 0;
    } else {
        ((Sub *)z->attach0)->bone = 0x11;
        ((Sub *)z->attach0)->vertex = 0xD7;
        ((Sub *)z->attach1)->bone = 0x11;
        ((Sub *)z->attach1)->vertex = 0xD9;
    }
}

void ZakoAI_Type6A_BeamGlow_8013E310(Zako *z, Sprite *sprite, s32 scale, s32 hitRadius) {
    Effect_DrawTexturedSphere_8006E614(sprite, scale, 4, 0x645050);

    if (hitRadius != 0) {
        sprite->y += 0x80;
        z->hit[0] = (s32) Zako_AddGrabHitSphere_80058344(z, sprite, (s16) hitRadius);
        ((Prim *)z->hit[0])->unk18 = -z->dir.vx;
        ((Prim *)z->hit[0])->unk1C = -z->dir.vz;
        sprite->y -= 0x80;
    }
}

void ZakoAI_Type6A_AimBeam_8013E3B4(Zako *actor)
{
    SVECTOR *a = ((SVECTOR *)actor->attach0);
    SVECTOR *b = ((SVECTOR *)actor->attach1);
    short x, y, z;
    short step;

    x = (a->vx + b->vx) / 2;
    ((Effect *)&D_801418F8_type6ABeam)->x = x;
    y = (a->vy + b->vy) / 2;
    ((Effect *)&D_801418F8_type6ABeam)->y = y;
    z = (a->vz + b->vz) / 2;
    ((Effect *)&D_801418F8_type6ABeam)->z = z;
    y += 125;
    ((Effect *)&D_801418F8_type6ABeam)->direction.vx = D_800EC2A0_player.posX - x;
    ((Effect *)&D_801418F8_type6ABeam)->direction.vy = D_800EC2A0_player.posY - y;
    ((Effect *)&D_801418F8_type6ABeam)->direction.vz = D_800EC2A0_player.posZ - z;
    VectorNormalSS(&((Effect *)&D_801418F8_type6ABeam)->direction, &((Effect *)&D_801418F8_type6ABeam)->direction);
    // only the x component survives: vy/vz are rewritten from it, and UpdateBeam adds all three to x
    step = (((Effect *)&D_801418F8_type6ABeam)->direction.vx * 15) >> 10;
    ((Effect *)&D_801418F8_type6ABeam)->direction.vx = step;
    ((Effect *)&D_801418F8_type6ABeam)->direction.vy = (step * 15) >> 10;
    ((Effect *)&D_801418F8_type6ABeam)->direction.vz = (step * 15) >> 10;
}

void ZakoAI_Type6A_UpdateBeam_8013E49C(Zako *z, void *from) {
    if (z->animFrame == ((AnimEntry *)z->animTable)[z->anim].end) {
        // all three steps go to x (true to the bytes): y and z never move
        ((Sprite *)&D_801418F8_type6ABeam)->x += ((Sprite *)&D_801418F8_type6ABeam)->dirX;
        ((Sprite *)&D_801418F8_type6ABeam)->x += ((Sprite *)&D_801418F8_type6ABeam)->dirY;
        ((Sprite *)&D_801418F8_type6ABeam)->x += ((Sprite *)&D_801418F8_type6ABeam)->dirZ;
    } else {
        ZakoAI_Type6A_AimBeam_8013E3B4(z);
    }

    if (Zako_PopHitResult_8005830C(z, 0) == 6) {
        z->state = 2;
        z->flags.w |= 1;
    }

    ZakoAI_Type6A_BeamGlow_8013E310(z, ((Sprite *)&D_801418F8_type6ABeam), 0x78, 0x78);
    Effect_DrawBolt_8006F2D4((SVECTOR *)from, (u8 *)((Sprite *)&D_801418F8_type6ABeam), (s32)((u16)D_800EC410_game.frame));
}

void ZakoAI_Type6A_Beam_8013E580(Zako *o) {
    SVECTOR v;
    SVECTOR *a;
    SVECTOR *b;

    a = ((SVECTOR *)o->attach0);
    b = ((SVECTOR *)o->attach1);
    v.vx = (a->vx + b->vx) / 2;
    v.vy = (a->vy + b->vy) / 2;
    v.vz = (a->vz + b->vz) / 2;

    switch (o->state) {
    case 6:
        ZakoAI_Type6A_BeamGlow_8013E310(o, (Sprite *)&v, 0x78 - o->countdown * 24, 0x78 - o->countdown * 24);
        o->flags.w &= ~1;
        break;
    case 7:
        ZakoAI_Type6A_UpdateBeam_8013E49C(o, &v);
        break;
    default:
        if (o->flags.w & 1) {
            if (Zako_PopHitResult_8005830C(o, 0) == 6 && (s16)ZakoAI_Type6A_IsStickShaken_8013D770() == 0) {
                ZakoAI_Type6A_BeamGlow_8013E310(o, (Sprite *)D_801418F8_type6ABeam, 0x78, 0x78);
                Effect_DrawBolt_8006F2D4(&v, D_801418F8_type6ABeam, (u16)D_800EC410_game.frame);
                break;
            }

            ZakoAI_Type6A_StopLoopSE_8013E260(o);
            o->flags.w &= ~1;
        }
        break;
    }
}

void ZakoAI_Type6A_HammerSlam_8013E6F4(Zako *z) {
    s16 pos[3];

    if (z->animFrame < ((Unk88Entry *)z->animTable)[z->anim].start + 0x3F) {
        Zako_TurnToPlayer_8005698C(z);
        return;
    }

    if (z->animFrame < ((Unk88Entry *)z->animTable)[z->anim].end - 0x14) {
        z->flags.w &= ~1;
        pos[0] = z->posX;
        pos[1] = z->posY;
        pos[2] = z->posZ;
        Zako_AddHitSphereNear_80058240(z, 0x258, pos[0], pos[1], pos[2], 1, 0x203);

        if (z->animFrame == ((Unk88Entry *)z->animTable)[z->anim].end - 0x16) {
            pos[1] += 0x50;
            Effect_Spawn_80069918(0x117, (SVECTOR *)pos);
            Sound_PlaySE_800878D0(0x67);
        }
    }
}

void ZakoAI_Type6A_StartSwing_8013E804(Zako *z) {
    z->state = 4;
    z->anim = 9;
    z->animFrame = ((SubStruct *)z->animTable)->anim9Start;
}

// Knockback hook of Type 0x6A. It sets prevAnim (+0xCE) to 4 when life is 0, else to 9. ZakoAI_Type6A_Update calls it while kbMode is set.
void ZakoAI_Type6A_SetPostKnockbackAnim_8013E824(u8 *p) {
    if (p[0x81] == 0) {
        p[0xCE] = 4;
    } else {
        p[0xCE] = 9;
    }
}

s32 ZakoAI_Type6A_CheckHit_8013E848(Zako *z) {
    u32 flags;
    Type6ACheckHitObj *obj;
    s32 kind;

    flags = z->flags.w;
    if ((flags >> 20) & 1) {
        z->flags.w = flags & 0xFFEFFFFF;

        if (z->life == 0) {
            z->state = 0xC;
            z->anim = 4;
            z->animFrame = ((Entry *)z->animTable)[4].start;
            Obj_Countdown_800558AC(z, 0x1E);
            return 0;
        }

        ZakoAI_Type6A_StartSwing_8013E804(z);
        return 0;
    }

    if (z->unkDD != 0) {
        if ((z->contact >> 28) == 0xB) {
            obj = Collision_GetShape_800721D0((u16) z->contact & 0xFFF);
            kind = Collision_GetType_80072214((u16) z->contact & 0xFFF);
            if (((obj->unk24 & 0xFF00) != 0xD00) && (kind != 2)) {
                z->prevAnim = z->anim;
                z->anim = z->hitAnim;
                z->animFrame = ((Entry *)z->animTable)[z->anim].start;
                Zako_TakeHit_80052600(z);
                Zako_PlayHitEffect_80052884(z);
                z->unkDD = 0;
                return 1;
            }

            return 0;
        }

        return 0;
    }

    return 0;
}

void ZakoAI_Type6A_ToIdle_8013E980(Zako *z) {
    z->state = 1;
    z->anim = 0;
    z->animFrame = *z->animTable;
}

void ZakoAI_Type6A_ChooseAttack_8013E99C(Zako *z) {
    if (Zako_IsPlayerOutOfRange_8005656C(z, z->posX, z->posY, z->posZ, 0x400) == 0) {
        ZakoAI_Type6A_StartSwing_8013E804(z);
        return;
    }

    if (Zako_IsPlayerOutOfRange_8005656C(z, z->posX, z->posY, z->posZ, 0x800) == 0) {
        z->state = 5;
        z->anim = 6;
        z->animFrame = ((UnkSub *)z->animTable)->anim6Start;
        ZakoAI_Type6A_SetAttachPoints_8013E2A4(z, 0);
        z->turnLeft = 0;
    }
}

void ZakoAI_Type6A_StepSE_8013EA38(Zako *z) {
    u16 *p;

    if (z->turnLeft == 0) {
        ((void (*)(void))Zako_WalkSnap_80055480)(); // takes z; it arrives through a0
    }

    p = (u16 *)(z->anim * 4 + (u32)z->animTable);
    if ((z->animFrame == p[0]) || (z->animFrame == ((s32)(p[0] + p[1]) >> 1))) {
        Obj_PlaySE_80055424(z, 0x4B);
    }
}

// The C returns nothing; callers use the value Math_InSquareXZ_80056E9C leaves in v0.
void ZakoAI_Type6A_IsAtHome_8013EABC(Zako *e) {
    Math_InSquareXZ_80056E9C(e->posX - e->homeX, e->posZ - e->homeZ, 0x32);
}

void ZakoAI_Type6A_WalkHome_8013EAF4(Zako *z) {
    Zako_WalkToXZ_80055AC0(z, z->homeX, z->homeZ, (s16)Zako_AnimPhaseWave_80056030(z, 0x3C, 0, 0));
    ZakoAI_Type6A_StepSE_8013EA38(z);

    if (((s32 (*)(Zako *))ZakoAI_Type6A_IsAtHome_8013EABC)(z) != 0) {
        z->state = 0xA;
    }
}

void ZakoAI_Type6A_NextChaseAnim_8013EB58(Zako *z) {
    switch (z->anim) {
    case 6:
        z->anim = 5;
        z->animFrame = z->animTable[10];
        break;
    case 5:
        z->anim = 1;
        z->animFrame = z->animTable[2];
        break;
    case 1:
        z->anim = 2;
        z->animFrame = z->animTable[4];
        break;
    }
}

void ZakoAI_Type6A_Chase_8013EBD4(Zako *z) {
    if (z->anim == 2) {
        Zako_ChasePlayer_80055C20(z, (s16) Zako_AnimPhaseWave_80056030(z, 0x3C, 0, 0));
        ZakoAI_Type6A_StepSE_8013EA38(z);
    }

    if (Zako_IsPlayerOutOfRange_8005656C(z, z->posX, z->posY, z->posZ, 0x200) == 0) {
        z->state = 3;
        z->anim = 3;
        z->animFrame = ((Sub8013EBD4 *)z->animTable)->anim3Start + 0x23;
    }

    if (!(z->flags.w & 1)) {
        ZakoAI_Type6A_ToIdle_8013E980(z);
    }
}

void ZakoAI_Type6A_SwingHitSpheres_8013EC88(Zako *z) {
    SVECTOR midA;
    SVECTOR midB;
    SVECTOR *a;
    SVECTOR *b;
    u8 anim;

    anim = z->anim;
    if (anim == 9) {
        z->animFrame = z->animFrame + 1;
        return;
    }

    if (anim == 7) {
        return;
    }

    a = ((SVECTOR *)z->attach0);
    b = ((SVECTOR *)z->attach1);
    midA.vx = (z->posX + a->vx) / 2;
    midA.vy = a->vy;
    midA.vz = (z->posZ + a->vz) / 2;
    midB.vx = (z->posX + b->vx) / 2;
    midB.vy = b->vy;
    midB.vz = (z->posZ + b->vz) / 2;

    Zako_AddHitSphereNear_80058240(z, 0xC8, a->vx, a->vy, a->vz, 1, 0x203);
    Zako_AddHitSphereNear_80058240(z, 0xC8, b->vx, b->vy, b->vz, 1, 0x203);
    Zako_AddHitSphereNear_80058240(z, 0xC8, midA.vx, midA.vy, midA.vz, 1, 0x203);
    Zako_AddHitSphereNear_80058240(z, 0xC8, midB.vx, midB.vy, midB.vz, 1, 0x203);

    if (z->animFrame == ((((Unk88 *)z->animTable)[z->anim].start + ((Unk88 *)z->animTable)[z->anim].end) >> 1)) {
        Obj_PlaySE_80055424(z, 0x14);
    }
}

void ZakoAI_Type6A_SwingNextAnim_8013EE4C(Zako *z) {
    switch (z->anim) {
    case 9:
        z->anim = 8;
        z->animFrame = ((Type6ASwingNextAnimSub *)z->animTable)->anim8Start;
        z->size = 0xC;
        z->unkDD = 1;
        z->unk8F = 0;
        ZakoAI_Type6A_SetAttachPoints_8013E2A4(z, 1);
        Obj_PlaySE_80055424(z, 0x14);
        break;
    case 8:
        z->unk8F++;
        if (z->unk8F == 1) {
            z->anim = 7;
            z->animFrame = ((Type6ASwingNextAnimSub *)z->animTable)->anim7Start;
        }
        break;
    case 7:
        ZakoAI_Type6A_ToIdle_8013E980(z);
        break;
    }
}

void ZakoAI_Type6A_DamageSmoke_8013EF18(Zako *z) {
    SVECTOR pos;
    s32 angle;

    D_800AE9D0_rand1 = (D_800AE9D0_rand1 * 5) + 1;
    angle = (z->heading + ((((D_800AE9D0_rand1 >> 8) << 12) / 510)) + 0xC00) % 0x1000;
    pos.vx = z->posX + ((rcos(angle) << 8) >> 12);
    D_800AE9D2_rand2 = (D_800AE9D2_rand2 * 5) + 1;
    pos.vy = (z->posY - (D_800AE9D2_rand2 >> 8)) - 0x12C;
    pos.vz = z->posZ + ((rsin(angle) << 8) >> 12);
    Effect_Spawn_80069918(7, &pos);
}

void ZakoAI_Type6A_DamageZigzag_8013F01C(u8 *z) {
    u16 rnd;

    Effect_SpawnZigzag_80070BD0(z + 0x24, 1, 0, 0x12C);
    rnd = (D_800AE9D0_rand1 * 5) + 1;
    D_800AE9D0_rand1 = rnd;

    if (((rnd >> 8) & 0xF) == 0) {
        Obj_PlaySE_80055424((Zako *)z, 0x5B);
    }
}

void ZakoAI_Type6A_DamagePuffs_8013F084(Zako *z) {
    SVECTOR pos;
    s32 angle;
    s32 t;
    u16 r;

    r = D_800AE9D0_rand1 * 5 + 1;
    D_800AE9D0_rand1 = r;
    t = z->heading + (((r >> 8) << 12) / 510);
    angle = (t + 0xC00) % 0x1000;

    pos.vx = z->posX + ((rcos(angle) * 0x100) >> 12);
    D_800AE9D2_rand2 = D_800AE9D2_rand2 * 5 + 1;
    pos.vy = z->posY - (D_800AE9D2_rand2 >> 9) - 0xC8;
    pos.vz = z->posZ + ((rsin(angle) * 0x100) >> 12);
    Effect_SpawnPuff_8006D5A8(&pos);
}

void ZakoAI_Type6A_DamageEffects_8013F184(Zako *z) {
    u8 life;

    if (z->state == 0xD) {
        return;
    }

    if ((D_800EC410_game.frame & 1) == 0) {
        return;
    }

    life = z->life;
    if (life < 5U) {
        ZakoAI_Type6A_DamageSmoke_8013EF18(z);
        ZakoAI_Type6A_DamageSmoke_8013EF18(z);
        ZakoAI_Type6A_DamageSmoke_8013EF18(z);
        ZakoAI_Type6A_DamagePuffs_8013F084(z);
        ZakoAI_Type6A_DamagePuffs_8013F084(z);
        ZakoAI_Type6A_DamageZigzag_8013F01C((u8 *)z);
    } else if (life < 0xAU) {
        ZakoAI_Type6A_DamageSmoke_8013EF18(z);
        ZakoAI_Type6A_DamageSmoke_8013EF18(z);
        ZakoAI_Type6A_DamagePuffs_8013F084(z);
        ZakoAI_Type6A_DamageZigzag_8013F01C((u8 *)z);
    } else if (life < 0xFU) {
        ZakoAI_Type6A_DamageSmoke_8013EF18(z);
        ZakoAI_Type6A_DamageZigzag_8013F01C((u8 *)z);
    } else if (life < 0x14U) {
        ZakoAI_Type6A_DamageSmoke_8013EF18(z);
    }
}

void ZakoAI_Type6A_DyingBlasts_8013F264(Zako *z) {
    Vec3s16 pos;
    s32 base;
    s32 ang;

    if ((D_800EC410_game.frame % 5) == 0 || (D_800EC410_game.frame % 17) == 0) {
        D_800AE9D0_rand1 = (D_800AE9D0_rand1 * 5) + 1;
        base = z->heading + ((((s32) (D_800AE9D0_rand1 >> 8)) << 12) / 510);
        ang = (base + 0xC00) % 0x1000;
        pos.x = z->posX + ((rcos(ang) << 8) >> 12);
        D_800AE9D0_rand1 = (D_800AE9D0_rand1 * 5) + 1;
        pos.y = z->posY - ((D_800AE9D0_rand1 >> 9) + 0xFA);
        pos.z = z->posZ + ((rsin(ang) << 8) >> 12);
        Effect_Spawn_80069918(0x102, (SVECTOR *)&pos);
        Obj_PlaySE_80055424(z, 0x4D);
        Obj_PlaySE_80055424(z, 0x6C);
    }
}

void ZakoAI_Type6A_Init_8013F3D0(Zako *z) {
    z->shadowSize = 0xE6;
    z->turnSpeed = 0x5B;
    z->radius = 0x118;
    z->height = 0x1E0;
    z->hitAnim = 4;
    z->drops = 6;
    z->weight = 7;
    z->unkDD = 1;
    z->flags.w = (z->flags.w & 0xFCFFFFFF) | 0x1000000;
    z->flags.w |= 0x200000;
    z->size = 0;
    z->flags.w &= ~0x1000;
    z->life = 0x14;
    z->flags.w |= 0x2000;
    z->attach0 = Zako_AllocAttachPoint_80057160(z, 0x11, 0xD7);
    z->attach1 = Zako_AllocAttachPoint_80057160(z, 0x11, 0xD9);

    if (z->pathLen != 0) {
        Zako_WarpToPathPoint_80058658(z, 0);
        Zako_FacePathPoint_8005868C(z, 1);
    }

    z->loopSE = -1;
    z->state = 8;
    z->anim = 0xA;
    z->posY = z->posY - 0xBB8;
    z->animFrame = ((Sub88 *)z->animTable)->anim10Start;
    Zako_DisableCollision_80051E54(z);
}

// Life 20; waits 0xBB8 above its path start and drops when Spike comes near. Within 0x400 it
// swings (0xC8 hit spheres on attach0 and attach1 and at the x/z midpoints between the body and each); within 0x800 it fires the beam
// (states 5-7). A beam hit sends it to the chase (state 2), where the bolt stays drawn while the
// hit holds and no stick has travelled >= 0x641; from the chase it stomps (0x258 sphere) once
// Spike is within 0x200. Below life 20 it spawns more sparks, puffs and zigzags as life falls;
// on death it scatters 7 parts (models 0x8F-0x95).
void ZakoAI_Type6A_Update_8013F4F4(Zako *z) {
    if (((z->flags.w >> 3) & 1) == 0) {
        ZakoAI_Type6A_Init_8013F3D0(z);
        z->flags.w |= 8;
    }

    Zako_EmptyStub_80058154(z, z->radius);
    ZakoAI_Type6A_DamageEffects_8013F184(z);

    if (z->kbMode != 0) {
        ZakoAI_Type6A_StopLoopSE_8013E260(z);
        ZakoAI_Type6A_SetPostKnockbackAnim_8013E824((u8 *)z);
        return;
    }

    if (ZakoAI_Type6A_CheckHit_8013E848(z) != 0) {
        return;
    }

    switch (z->state) {
    case 12:
        if (((Entry *)z->animTable)[z->anim].start + 2 < z->animFrame) {
            z->animFrame = ((Entry *)z->animTable)[z->anim].start;
        }

        ZakoAI_Type6A_DyingBlasts_8013F264(z);

        if (Obj_Countdown_800558AC(z, -1) == 0) {
            z->state = 13;
            Zako_DisableCollision_80051E54(z);
            Obj_Countdown_800558AC(z, 0x3C);
            ZakoAI_Type6A_ScatterParts_8013DD24(z);
            z->size = 0;
            Zako_DropItems_8005218C(z);
            Obj_PlaySE_80055424(z, 0x4D);
            Effect_Explosion_8006B450(z->posX, z->posY, z->posZ);
        }
        break;
    case 13:
        ZakoAI_Type6A_UpdateParts_8013E010(z);

        if (Obj_Countdown_800558AC(z, -1) == 0) {
            Zako_Kill_80051EB8(z, 1);
        }
        break;
    case 8:
        if (Player_WithinXZ_80057114(z->homeX, z->homeZ, z->searchRadius) != 0) {
            if (((z->homeY - D_800EC2C8_playerPosY) < 0 ? -(z->homeY - D_800EC2C8_playerPosY) : (z->homeY - D_800EC2C8_playerPosY)) < 200) {
                z->state = 9;
                z->anim = 10;
                z->animFrame = ((Entry *)z->animTable)[z->anim].start;
                z->size = 12;
                z->velY = 0;
                Zako_EnableCollision_80051DEC(z);
            }
        }
        break;
    case 9:
        Zako_TurnToPlayer_8005698C(z);
        z->velY += 7;
        Zako_ClampAnimFrame_800570F4(z, ((Entry *)z->animTable)[z->anim].start + 0x28);

        if (Zako_FallToGround_800564AC(z) != 0) {
            z->state = 10;
            Obj_PlaySE_80055424(z, 0x4B);
            Obj_PlaySE_80055424(z, 0x8D);
            ZakoAI_Type6A_LandingRing_8013DCD4(z);
        }
        break;
    case 10:
        Zako_TurnToPlayer_8005698C(z);

        if (z->animFrame >= ((Entry *)z->animTable)[z->anim].end) {
            ZakoAI_Type6A_ToIdle_8013E980(z);
        }
        break;
    case 1:
        if (((s32 (*)(Zako *))ZakoAI_Type6A_IsAtHome_8013EABC)(z) == 0) {
            z->state = 11;
            z->anim = 2;
            z->animFrame = ((Entry *)z->animTable)[z->anim].start;
        } else {
            Zako_TurnToPlayer_8005698C(z);
            ZakoAI_Type6A_ChooseAttack_8013E99C(z);
        }
        break;
    case 11:
        ZakoAI_Type6A_WalkHome_8013EAF4(z);
        break;
    case 5:
        Zako_TurnToPlayer_8005698C(z);

        if (z->animFrame >= ((Entry *)z->animTable)[z->anim].end - 0x12) {
            z->state = 6;
            Obj_Countdown_800558AC(z, 5);
            Obj_PlaySE_80055424(z, 0x8E);
        }
        break;
    case 6:
        Zako_TurnToPlayer_8005698C(z);
        ZakoAI_Type6A_Beam_8013E580(z);

        if (Obj_Countdown_800558AC(z, -1) == 0) {
            z->state = 7;
            Obj_Countdown_800558AC(z, 0x22);
            ZakoAI_Type6A_StartLoopSE_8013E220(z);
            ZakoAI_Type6A_AimBeam_8013E3B4(z);
        }
        break;
    case 7:
        ZakoAI_Type6A_Beam_8013E580(z);
        Zako_ClampAnimFrame_800570F4(z, ((Entry *)z->animTable)[z->anim].end);

        if (Obj_Countdown_800558AC(z, -1) == 0) {
            ZakoAI_Type6A_ToIdle_8013E980(z);
            ZakoAI_Type6A_StopLoopSE_8013E260(z);
        }
        break;
    case 2:
        ZakoAI_Type6A_Beam_8013E580(z);
        ZakoAI_Type6A_Chase_8013EBD4(z);

        if (z->anim != 2) {
            z->animFrame++;
        }

        if (z->animFrame >= ((Entry *)z->animTable)[z->anim].end) {
            ZakoAI_Type6A_NextChaseAnim_8013EB58(z);
        }
        break;
    case 3:
        z->animFrame++;
        ZakoAI_Type6A_HammerSlam_8013E6F4(z);
        ZakoAI_Type6A_Beam_8013E580(z);

        if (z->animFrame >= ((Entry *)z->animTable)[z->anim].end) {
            ZakoAI_Type6A_StopLoopSE_8013E260(z);
            ZakoAI_Type6A_ToIdle_8013E980(z);
            ZakoAI_Type6A_StopLoopSE_8013E260(z);
        }
        break;
    case 4:
        ZakoAI_Type6A_SwingHitSpheres_8013EC88(z);

        if (z->animFrame >= ((Entry *)z->animTable)[z->anim].end) {
            ZakoAI_Type6A_SwingNextAnim_8013EE4C(z);
        }
        break;
    }
}

// ---- Zako type 0x67 -------------------------------------------------------

void ZakoAI_Type67_InitSize_8013FA08(Zako *z) {
    int type;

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
        z->animFrame = ((SubB *)z->animTable)->anim0Start;
        break;
    case 0x68:
        z->size = 0xC;
        z->radius = 0x37;
        z->shadowSize = 0x28;
        z->collFlags = -0x7DFE;
        z->life = 0x14;
        z->state = 2;
        z->anim = 2;
        z->animFrame = ((SubB *)z->animTable)->anim2Start;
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
        z->animFrame = ((SubB *)z->animTable)->anim2Start;
        break;
    }
}

Zako *ZakoAI_Type67_FindTwin_8013FB38(Zako *z, s32 type, s32 active) {
    s32 i;
    Zako *other;

    for (i = 0; i < D_800E78A0_zakoCount; i++) {
        other = &D_800E6A20_zako[i];

        if (z->slot == i) continue;

        if (other->type != type) continue;

        if (((other->flags.w >> 4) & 1) != active) continue;

        if (other->homeX != z->homeX) continue;

        if (*(s32 *)&other->homeY != *(s32 *)&z->homeY) continue;
        return other;
    }

    return 0;
}

s32 ZakoAI_Type67_ParentAlive_8013FBD4(Entity *z) {
    if (z->type == 0x68) {
        return (s32)ZakoAI_Type67_FindTwin_8013FB38((Zako *)z, 0x67, 1);
    }

    return 0;
}

void ZakoAI_Type67_Launch_8013FC08(Zako *z, s16 vx, s16 vz) {
    z->velY = -0x2D;
    z->velX = vx;
    z->velZ = vz;
    z->flags.w = (z->flags.w & ~0x20) | 0x400;
}

void ZakoAI_Type67_SplitInto_8013FC30(Zako *z, s32 type) {
    s32 vz;
    s32 vx;
    void *twin;

    vx = (z->dir.vz * -15) >> 12;
    vz = (z->dir.vx * 15) >> 12;
    twin = ZakoAI_Type67_FindTwin_8013FB38(z, type, 0);
    if (twin != 0) {
        Zako_Respawn_80056B04(twin, &z->posX, z->slot);
        ZakoAI_Type67_Launch_8013FC08(twin, vx, vz);
    }

    z->type = type;
    ZakoAI_Type67_Launch_8013FC08(z, -vx, -vz);
    ZakoAI_Type67_InitSize_8013FA08(z);
}

void ZakoAI_Type67_Split_8013FCE4(Zako *z) {
    u8 type;

    type = z->type;
    if (type == 0x67) {
        ZakoAI_Type67_SplitInto_8013FC30(z, 0x68);
    } else if (type == 0x68) {
        ZakoAI_Type67_SplitInto_8013FC30(z, 0x69);
    }

    Zako_SpawnHitEffect_800573C0(z, 0, 0, 0);
}

void ZakoAI_Type67_Die_8013FD44(s32 z) {
    Zako_SpawnHitEffect_800573C0((Zako *)z, 0, 0, 0);
    Zako_Kill_80051EB8((Zako *)z, 1);
}

void ZakoAI_Type67_UpdateHeight_8013FD80(Zako *obj) {
    s32 base;

    if (obj->type == 0x67) {
        base = 0x118;
    } else if (obj->type == 0x68) {
        base = 0x8C;
    } else {
        base = 0x46;
    }

    if (obj->flags.bits.offscreen) {
        obj->height = base;
    } else {
        obj->height = (obj->posY - obj->rootTrans[1]) * 2 + base;
    }
}

void ZakoAI_Type67_StepEffects_8013FDE0(Zako *z) {
    s32 frame;

    if (z->state != 2) {
        frame = z->animFrame - z->animTable[z->anim * 2];
        if (frame == 6) {
            if (((s32 (*)(s32, s32, s32))Player_WithinXZ_80057114)(z->posX, z->posZ, 0x800) != 0) {
                Obj_PlaySE_80055424(z, 0x68);
                return;
            }
        }

        if (frame == 0x15) {
            Zako_SpawnEffect_80057524(z, 5, 0, 0, 0);
        }
    }
}

void ZakoAI_Type67_Update_8013FE8C(Zako *z) {
    u8 state;

    if (!((z->flags.w >> 3) & 1)) {
        if (((s32 (*)(void))ZakoAI_Type67_ParentAlive_8013FBD4)() != 0) { // takes z; it arrives through a0
            Zako_Kill_80051EB8(z, 0);
            return;
        }

        ZakoAI_Type67_InitSize_8013FA08(z);
        z->flags.w |= 8;
    }

    Zako_EmptyStub_80058154(z, z->radius);

    if ((z->flags.w >> 0x14) & 1) {
        ZakoAI_Type67_Split_8013FCE4(z);
        z->flags.w &= 0xFFEFFFFF;
    }

    ZakoAI_Type67_UpdateHeight_8013FD80(z);
    state = z->state;
    switch (state) {
    case 1:
        if (Zako_IsPlayerOutOfRange_8005656C(z, z->homeX, z->posY, z->homeZ, z->searchRadius) == 0) {
            Zako_ChasePlayer_80055C20(z, 0xE);
        } else {
            Zako_Wander_80055DE0(z, 0xE, 0);
        }

        Zako_WalkSnap_80055480(z);

        if (Zako_PopHitResult_8005830C(z, 0) == 6) {
            if (z->type == 0x69) {
                ZakoAI_Type67_Die_8013FD44((s32)z);
            } else {
                z->state = 3;
                Obj_Countdown_800558AC(z, 0x3C);
            }
        } else {
            z->hit[0] = ((s32 (*)(Zako *, s32, s32, s32, s32, s32, s32))Zako_AddHitSphereNear_80058240)(z, (s16) (z->radius + 0x32), (s16) z->posX,
                                        (s16) (z->posY - ((s16) z->height >> 1)),
                                        (s16) z->posZ, z->attack, z->collFlags);
        }
        break;
    case 3:
        Zako_RunFromPlayer_80056148(z, 0xE);
        Zako_WalkSnap_80055480(z);

        if (Obj_Countdown_800558AC(z, -1) == 0) {
            z->state = 1;
        }
        break;
    case 2:
        if (Zako_UpdateLeap_800572EC(z) != 0) {
            z->velZ = 0;
            z->velY = 0;
            z->velX = 0;
            z->state = 1;
            z->anim = 0;
            z->animFrame = *z->animTable;
        }
        break;
    }

    ZakoAI_Type67_StepEffects_8013FDE0(z);
}

// ---- Zako type 0x10 -------------------------------------------------------

void ZakoAI_Type10_ChargeBurst_801400D4(Zako *z) {
    int attach;
    attach = z->attach1;
    Effect_SpawnRings_800702E4(attach, (u8 *)&D_80141278_chargeBurstRing, 1, 0, &z->dir);
}

void ZakoAI_Type10_ChargeTrail_80140110(Zako *z) {
    Zako *p = z;
    int attach = p->attach1;

    if (D_800EC410_game.frame & 1) {
        Effect_SpawnRings_800702E4(attach, D_80141224_chargeTrailCone, 1, 0, &p->dir);
    }
}

void ZakoAI_Type10_Sparks_8014015C(Zako *z) {
    u32 rnd;

    if (!((z->flags.w >> 2) & 1)) {
        Effect_SpawnZigzag_80070BD0(&z->posX, 1, 0, 0x64);
    }

    rnd = (D_800AE9D0_rand1 * 5) + 1;
    D_800AE9D0_rand1 = rnd;

    if (!((rnd >> 8) & 0xF)) {
        Obj_PlaySE_80055424(z, 0x5B);
    }
}

void ZakoAI_Type10_AttachEffect_801401DC(Zako *z) {
    Pos3 pos;
    Pos3 *attach;

    attach = (Pos3 *)z->attach0;
    pos.x = attach->x;
    pos.y = attach->y + 0xDC;
    pos.z = attach->z;
    Effect_DrawGlow_8006AC50(&pos, 2, 1);
}

void ZakoAI_Type10_StartReturn_80140228(Zako *z) {
    s32 angle;
    s32 wrapped;
    s32 rounded;

    z->state = 4;
    z->anim = 0;
    z->animFrame = *z->animTable;
    z->flags.w = z->flags.w & 0xFF3FFFFF;
    angle = Math_AngleXZ_80046360(z->homeX - z->posX, z->homeZ - z->posZ);
    wrapped = angle + 0x1000;
    rounded = wrapped;

    if (wrapped < 0) {
        rounded = angle + 0x1FFF;
    }

    z->orbitAngle = (s16) (wrapped - ((rounded >> 12) << 12));
}

void ZakoAI_Type10_StartAttack_801402B4(Zako *z) {
    z->state = 2;
    Obj_PlaySE_80055424(z, 0x6F);
    z->flags.w &= ~1;
    Obj_Countdown_800558AC(z, 0xA);
}

void ZakoAI_Type10_KeepAboveGround_80140300(int z) {
    Zako_MoveAboveGround_80056400(z, 0x14); // also adds the velocity to the position
}

void ZakoAI_Type10_ReturnToOrbit_80140320(Zako *self) {
    s16 x;
    s16 z;

    x = self->homeX + ((rcos(self->orbitAngle) * self->areaRadius) >> 12);
    z = self->homeZ + ((rsin(self->orbitAngle) * self->areaRadius) >> 12);
    if (Zako_MoveToPoint_80055738(self, x, self->posY, z, 0x14) != 0) {
        self->state = 1;
        Obj_Countdown_800558AC(self, 0x1E);
    }

    Zako_ReturnToHomeY_80055BBC(self, 8);
    ZakoAI_Type10_KeepAboveGround_80140300((int)self);
}

void ZakoAI_Type10_Charge_801403E4(Zako *z) {
    SVECTOR *dir;

    if (Zako_PopHitResult_8005830C(z, 0) == 6) {
        Obj_PlaySE_80055424(z, 0x5F);
        ZakoAI_Type10_StartReturn_80140228(z);
        return;
    }

    if (z->flags.h[1] & 1) {
        Zako_StepSpeedRamp_80056DE4(z, 0x53, 0x37, 0);
    }

    if (Zako_MoveToPoint_80055738(z, z->unkBC, z->unkBE, z->unkC0, (s16)z->unkA8 >> 3) != 0) {
        ZakoAI_Type10_StartReturn_80140228(z);
    } else {
        z->dir.vx = z->velX;
        dir = &z->dir;
        dir->vy = z->velY;
        dir->vz = z->velZ;
        z->flags.w = (z->flags.w & 0xFF3FFFFF) | 0x800000;
        VectorNormalSS(dir, dir);
        Obj_ApplyVelocity_80055510(z);
        z->hit[0] = ((s32 (*)(Zako *, s32, s32, s32, s32, s32, s32))Zako_AddHitSphereNear_80058240)(z, (s16)(z->radius + 0x32), (s16)z->posX, (s16)(z->posY - 0x1E), (s16)z->posZ, 0x401, 0x103);
    }

    if (Zako_GetGroundY_80056C78(z, 0, 0, 0) < z->posY) {
        ZakoAI_Type10_StartReturn_80140228(z);
    }
}

s32 ZakoAI_Type10_CheckSpikeHit_80140548(Zako *e) {
    if ((e->contact >> 28) == 0xB) {
        e->flags.w &= 0xFF3FFFFF;
        e->prevAnim = e->anim;
        e->anim = e->hitAnim;
        e->animFrame = ((Unk88 *)e->animTable)[e->anim].start;
        Zako_TakeHit_80052600(e);
        Zako_PlayHitEffect_80052884(e);
        return 1;
    }

    return 0;
}

void ZakoAI_Type10_Update_801405CC(Zako *z) {
    s16 homeY;

    if (z->flags.bits.init == 0) {
        z->turnSpeed = 0x5B;
        homeY = z->homeY - 0xC8;
        z->homeY = homeY;
        z->posY = homeY;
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

    if (ZakoAI_Type10_CheckSpikeHit_80140548(z) != 0) {
        return;
    }

    switch (z->state) {
    case 1:
        Zako_OrbitHome_80055E8C(z, 8);
        Zako_ReturnToHomeY_80055BBC(z, 8);
        ZakoAI_Type10_KeepAboveGround_80140300((int)z);

        if (Obj_Countdown_800558AC(z, -1) == 0) {
            if (Zako_SeesPlayer_800567D8(z, 0x168, -0x1000, 0x400) != 0) {
                ZakoAI_Type10_StartAttack_801402B4(z);
            }
        }
        break;
    case 2:
        Zako_ClampAnimFrame_800570F4(z, ((Entry *)z->animTable)[z->anim].end);
        Obj_TurnToward_8005687C(z, D_800EC2A0_player.posX - z->posX, D_800EC2A0_player.posZ - z->posZ, 0, 0x1000);
        ZakoAI_Type10_AttachEffect_801401DC(z);
        ZakoAI_Type10_Sparks_8014015C(z);

        if (Obj_Countdown_800558AC(z, -1) == 0) {
            z->state = 3;
            z->unkA8 = 0;
            z->flags.bits.b16 = 1;
            z->unkBC = D_800EC2A0_player.posX;
            z->unkC0 = D_800EC2A0_player.posZ;
            z->unkBE = D_800EC2A0_player.posY - 0xC8;
            z->unk8F = 0;
            ZakoAI_Type10_ChargeBurst_801400D4(z);
        }
        break;
    case 3:
        Zako_ClampAnimFrame_800570F4(z, ((Entry *)z->animTable)[z->anim].end);

        if (z->unk8F < 3) {
            z->unk8F++;
            if (z->unk8F == 3) {
                Obj_PlaySE_80055424(z, 0xA6);
            }
        }

        ZakoAI_Type10_Charge_801403E4(z);
        ZakoAI_Type10_AttachEffect_801401DC(z);
        ZakoAI_Type10_Sparks_8014015C(z);
        ZakoAI_Type10_ChargeTrail_80140110(z);
        break;
    case 4:
        ZakoAI_Type10_ReturnToOrbit_80140320(z);
        break;
    }
}

// ---- Mechanisms -----------------------------------------------------------

s32 Mechanism_TipUpInit_801408E0(TipUpInitEntity *g) {
    SVECTOR rot;
    RoomObj *obj;
    Mechanism *spawn;

    obj = &D_800EC410_game.roomObjs[g->roomObj];
    obj->baseX = obj->x;
    obj->baseY = obj->y;
    obj->baseZ = obj->z;
    spawn = D_800EC410_game.mechanisms + g->watchEntry;
    if (spawn->unk6 != 0) {
        g->angle = 0x400;
        g->state = 1;
        obj->x = obj->baseX - obj->sizeX + 0x40;
        obj->sizeY = obj->sizeY + obj->sizeX * 2;
        obj->sizeX = 0x40;
        rot.vx = rot.vy = 0;
        rot.vz = -g->angle;

        if (g->model >= 0) {
            RotMatrixZYX(&rot, D_800B4E24_roomModels[g->model].rotOrMtx);
        }
    } else {
        g->state = 4;
        g->angle = 0;
    }

    return 0;
}

s32 Mechanism_TipUpUpdate_801409F8(TipUpInitEntity *g) {
    SVECTOR rot;
    RoomObj *obj;
    Mechanism *spawn;

    obj = &D_800EC410_game.roomObjs[g->roomObj];

    switch (g->state) {
    case 4:
        spawn = D_800EC410_game.mechanisms + g->watchEntry;
        if (spawn->unk6 != 0) {
            g->state = 5;
        }
        break;
    case 5:
        g->angle += g->angleStep;
        if ((s16)g->angle == g->angleStep * 3) {
            Sound_PlaySE_800878D0(0xB7);
        }

        if ((s16)g->angle > 0x400) {
            g->angle = 0x400;
            g->state = 1;
            obj->x = obj->baseX - obj->sizeX + 0x40;
            obj->sizeY = obj->sizeY + obj->sizeX * 2;
            obj->sizeX = 0x40;
            obj->flags &= 0x7FFF;
        }

        rot.vx = rot.vy = 0;
        rot.vz = -g->angle;

        if (g->model >= 0) {
            RotMatrixZYX(&rot, D_800B4E24_roomModels[g->model].rotOrMtx);
        }
        break;
    case 3:
        break;
    }

    return 0;
}

s32 Mechanism_SpinBarXInit_80140B78(Unk80140B78 *bar) {
    bar->angle = 0;
    return 0;
}

// SVECTOR (now SVECTOR): vx = SVECTOR vx; vy = SVECTOR vy; vz = SVECTOR vz
s32 Mechanism_SpinBarXUpdate_80140B84(Struct932A8 *bar) {
    SVECTOR rot;
    Vec3l hit;
    Vec2s barPos;
    Vec2s playerPos;
    Unk8005815CSub *shape;
    s16 ang;
    s16 i;

    if (bar->model < 0) {
        return 0;
    }

    ang = bar->angle + bar->speed;
    bar->angle = ang;

    if (ang > 0x1000) {
        bar->angle = ang - 0x1000;
    } else if (ang < 0) {
        bar->angle = ang + 0x1000;
    }

    rot.vz = 0;
    rot.vy = 0;
    rot.vx = bar->angle;
    RotMatrixZYX(&rot, (s32)((MATRIX *)D_800B4E24_roomModels[bar->model].rotOrMtx));

    if (bar->rangeX < (D_800B4E24_roomModels[bar->model].posX - D_800EC2C4_playerPosX >= 0 ?
        D_800B4E24_roomModels[bar->model].posX - D_800EC2C4_playerPosX :
        D_800EC2C4_playerPosX - D_800B4E24_roomModels[bar->model].posX)) return 0;

    barPos.x = D_800B4E24_roomModels[bar->model].posZ;
    barPos.z = D_800B4E24_roomModels[bar->model].posY;
    playerPos.x = D_800EC2A0_player.posZ;
    playerPos.z = D_800EC2A0_player.posY - D_800EC2A0_player.height / 2;

    for (i = 0; i < 2; i++) {
        ang = bar->angle + (i * 0x400);
        if (ang > 0x1000) ang -= 0x1000;
        if (Math_PointToLineXZ_800934D8(&barPos, &playerPos, -ang, &hit) > bar->length) continue;

        if (hit.d >= bar->hitRadius) continue;
        rot.vx = D_800EC2A0_player.posX - D_800B4E24_roomModels[bar->model].posX;
        rot.vy = D_800EC2A0_player.posY - hit.z;
        rot.vz = D_800EC2A0_player.posZ - hit.x;
        VectorNormalSS(&rot, &rot);

        if (D_800B4E24_roomModels[bar->model].posX < D_800EC2A0_player.posX) i = -1;
        else i = 1;
        shape = Collision_AllocShape_80072280();
        if (shape != 0) {
            shape->unk18 = rot;
            shape->x = D_800EC2A0_player.posX + (i << 6);
            shape->y = D_800EC2A0_player.posY;
            shape->z = D_800EC2A0_player.posZ;
            shape->radius = bar->hitRadius;
            shape->unk24 = 1;
            shape->flags = 0x203;
            Collision_Set_80071EA4(6, shape, 0);
        }
        break;
    }

    return 0;
}

// Mechanism init for D_800AF948_mechanismTables[0x37]/[0x67] entry 1. It sets the box mode (flags low nibble) to 1, hides the model (areaMask 0), and sets state 0 and timer 0.
s32 Mechanism_DelayedAppearInit_80140E68(Arg *e) {
    RoomObj *obj;
    s16 model;

    obj = D_800EC410_game.roomObjs + e->roomObj;
    obj->flags = (obj->flags & 0xFFF0) | 1;
    e->state = 0;
    e->timer = 0;
    model = obj->model;
    if (model >= 0) {
        D_800B4E24_roomModels[model].areaMask = 0;
    }

    return 0;
}

// Update paired with Mechanism_DelayedAppearInit_80140E68. After delay frames it shows the model and sets box mode 2 (state 1). Then, whenever the box's unk32 equals unkC*2+1, it spawns Effect_SpawnChunks(D_801414C8_boxChunks[chunkIdx]) with SE 0x4D and 0x5F.
s32 Mechanism_DelayedAppearUpdate_80140ED4(Msg *self) {
    Msg *msg;
    RoomObj *obj;
    s16 model;
    u16 timer;

    msg = self;
    obj = &D_800EC410_game.roomObjs[msg->roomObj];

    switch (msg->state) {
    case 0:
        timer = msg->timer + 1;
        msg->timer = timer;
        if (msg->delay < (s16)timer) {
            msg->state = 1;
            model = obj->model;
            if (model >= 0) {
                D_800B4E24_roomModels[model].areaMask = 0xFFFF;
            }

            obj->flags = (obj->flags & 0xFFF0) | 2;
        }
        break;
    case 1:
        if (obj->unk32 == ((msg->unkC * 2) + 1)) {
            Effect_SpawnChunks_80070310(obj, &D_801414C8_boxChunks[msg->chunkIdx]);
            Sound_PlaySEAt_80087AF8(0x4D, obj);
            Sound_PlaySEAt_80087AF8(0x5F, obj);
        }
        break;
    }

    return 0;
}

s32 Mechanism_TiltOnceInit_80140FF4(Arg0 *g) {
    RoomObj *obj;
    s32 sizeX;
    s32 sizeY;

    obj = D_800EC410_game.roomObjs + g->roomObj;
    obj->baseX = obj->x;
    obj->baseY = obj->y;
    obj->baseZ = obj->z;
    sizeX = ((u16)obj->sizeX);
    sizeY = ((u16)obj->sizeY);
    obj->unk32 = sizeX;
    obj->unk34 = sizeY;
    obj->unk36 = obj->sizeZ;
    g->state = 0;
    g->unk6 = 0;
    g->angle = 0;
    obj->shape = ((s32 (*)(Arg0 *, RoomObj *, s32, s32))TiltPanel_UpdateBox_80092404)(g, obj, sizeX, sizeY);
    return 0;
}

s32 Mechanism_TiltOnceUpdate_80141084(TiltOnceUpdateActor *a) {
    TiltOnceUpdateSub *s;

    s = &((struct BigThing *)&D_800EC410_game)->roomObjs[a->roomObj];

    if (a->state == 1) {
        if (a->angle == 0) {
            Sound_PlaySE_800878D0(0xB8);
        }

        a->angle += a->angleStep;
        if (a->angleMax < a->angle) {
            a->angle = a->angleMax;
            a->state = 2;
        }
    }

    s->shape = TiltPanel_UpdateBox_80092404(a, s);

    if (a->angleMax / 2 >= a->angle) {
        s->colFlags = 6;
    } else {
        s->colFlags = 0xE;
    }

    RoomModel_RotateByDir_80091CE4(7, a->model, a->angle);
    return 0;
}
