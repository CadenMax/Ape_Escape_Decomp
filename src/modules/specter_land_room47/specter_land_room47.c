// specter_land_room47.c: Specter Land room 0x47's room code: its enemies and mechanisms, 0x8013D000-0x80140848,
// SpecterLand_CameraHook_8013D000 .. Mechanism_ChainCollisionOn_801407AC in address order (75 functions). One of
// the developers' original files, recovered from the link layout: it opens the module, at its load address; it runs
// to the end of the module's code, where the data begins (build/tu-map/bns.tsv). Every object starts 16-aligned
// here, so only 21 of its function starts could begin an object unseen (16-aligned, no padding before them); the
// rodata order ties 2 of them to the functions before it and the other 19 show nothing either way, so it is one
// file as far as the layout shows. The file name is ours: no string in the module names a source file. It builds in
// 2 parts (docs/build.md), because no single setting of this build reproduces the whole file: most of it with GCC
// 2.8.1 -O2 -G0 and gas; SpecterLand_BurstFlashRings_8013D180: GCC 2.8.1 -O2 -G0 -mhard-float with gas.
#include "ctx.h"
#include "camera.h"
#include "zako.h"
#include "player.h"
#include "amusec1boss.h"
#include "game.h"
#include "collision.h"
#include "roommodel.h"
#include "roomobj.h"

#define RAND8() (t = D_800AE9D0_rand1 * 5 + 1, D_800AE9D0_rand1 = t, t >> 8)

#define RAND9() (t = D_800AE9D0_rand1 * 5 + 1, D_800AE9D0_rand1 = t, t >> 9)

typedef struct Actor {
    s8 pad0[0xA];
    s16 unkA;
    s16 unkC;
    s16 unkE;
} Actor;

typedef struct Scratch {
    s16 eyeTargetX;                     // camera scratchpad eyeTargetX
    s16 eyeTargetY;                     // camera scratchpad eyeTargetY
    s16 eyeTargetZ;                     // camera scratchpad eyeTargetZ
    s16 unk6;
    s16 atTargetX;                      // camera scratchpad atTargetX
    s16 atTargetY;                      // camera scratchpad atTargetY
    s16 atTargetZ;                      // camera scratchpad atTargetZ
    s16 unkE;
    u16 focusX;                         // camera scratchpad focusX
    u16 focusY;                         // camera scratchpad focusY
    u16 focusZ;                         // camera scratchpad focusZ
} Scratch;

typedef struct {
    u16 x;                              // low half of the caller's s32 posX
    u16 unk2;
    u16 y;                              // low half of the caller's s32 posY
    u16 unk6;
    u16 z;                              // low half of the caller's s32 posZ
} Src;

typedef struct {
    s16 x;
    s16 y;
    s16 z;
    s16 pad;
} Vec4s;

typedef struct Unk8013D88 {
    u16 start;                          // animTable entry start frame
    u16 end;                            // animTable entry end frame
} Unk8013D88;

typedef struct {
    s32 a, b, c, d, e, f, g, h;
} Mat32;

typedef struct Unaligned8 {
    char b[8];
} Unaligned8;

typedef struct Type56LaunchDir {
    u8 unk00[0x24];
    s32 posX;                           // Zako.posX of type 0x56
    u8 unk28[4];
    s32 posZ;                           // Zako.posZ of type 0x56
    u8 unk30[0x92];
    s16 launchDirX;                     // launch direction x (Zako.scaleX reused: rcos(heading + 0xC00), ZakoAI_Type56_UpdateLaunchDir_8013EBC0)
    s16 unkC4;
    s16 launchDirZ;                     // launch direction z (Zako.scaleZ reused: rsin(heading + 0xC00), ZakoAI_Type56_UpdateLaunchDir_8013EBC0)
} Type56LaunchDir;

typedef struct Vec3s {
    s16 x;
    s16 y;
    s16 z;
} Vec3s;

typedef struct Entity1 {
    u8 pad0[0x10];
    u16 anim4Start;                     // animTable[4].start
} Entity1;

typedef struct Sub8013E814 {
    char pad0[0x14];
    u16 anim5Start;                     // animTable[5].start
} Sub8013E814;

typedef struct {
    u16 start;                          // animTable entry start frame
    u16 end;                            // animTable entry end frame
} Type56UpdateEntry;

typedef struct Anim {
    u16 start;                          // animTable entry start frame
    u16 unk2;
} Anim;

typedef struct {
    unsigned char pad0[0x20];
    short field20, field22, field24, flags26;
} Effect;

typedef struct Sub8013F528 {
    u8 pad0[0xC];
    u16 anim3Start;                     // animTable[3].start
} Sub8013F528;

typedef struct SubEntity {
    u8 pad0[0x10];
    u16 anim4Start;                     // animTable[4].start
} SubEntity;

typedef struct Unk88Struct {
    char pad0[0xC];
    u16 anim3Start;                     // animTable[3].start
} Unk88Struct;

typedef struct SubObj {
    u8 unk0[4];
    u16 anim1Start;                     // animTable[1].start
} SubObj;

typedef struct Unk80140264 {
    s16 unk0; // 0x0
    s16 state;                          // Mechanism.state
    s16 unk4; // 0x4
    s16 unk6; // 0x6
    u16 unk8;                           // start state: Init copies it to state; on room load Mechanisms_LoadSaveProgress_8005B338 writes it last, from progress byte 4 (seen in PCSX-Redux, in-game tests round 14)
} Unk80140264;

typedef struct Arg {
    u8 pad0[0x2];
    s16 state;                          // Mechanism.state: 0 waits for Spike z >= -0x7FF, 1 plays cutscene 2 (Cutscene_Request_8009B890 sets D_800F5B60_cutsceneReq.scene), 2 waits for z, 3 waits for signaled, 4 plays cutscene 3, 5 done
    u8 pad4[0x2];
    s16 unk6;
    u8 pad8[0x6];
    s16 signaled;                       // set to 1 by Mechanism_Signal_8005B8A0 cmd 6 (ZakoAI_Type39_SignalFightEnd_8013E7A0, called as the type 0x39 zako is killed); state 3 waits for it
} Arg;

typedef struct Unk801403CC {
    s16 unk0;
    s16 state;                          // Mechanism.state
    s16 unk4;
    s16 unk6;
} Unk801403CC;

typedef struct Unk80140564 {
    s16 unk0;
    s16 state;                          // Mechanism.state
    s16 unk4;
    s16 unk6;
} Unk80140564;

extern CameraCtl D_800E6990_cameraCtl;
extern u16 D_800AE9D0_rand1;
extern u8 D_800B1D08_ringTemplate1[];
extern s32 D_800EC2C8_playerPosY;
extern Player D_800EC2A0_player;
extern u8 D_801409FC_effectScripts[];
extern Type56Satellite D_80140A60_satellites[];
extern Game D_800EC410_game;
extern Mat32 T_80140850;
extern u8 D_800E7DC0_projVerts[];
extern MATRIX D_800F48D0_poseMat7;
extern s32 D_80140CF4_satelliteCount;
extern s32 D_80140CF8_nextSatellite;
extern s32 D_80140D40_hittable;
extern CollisionShape D_80140D00_upperCollider;
extern SVECTOR D_80140D38_upperTarget;
extern u32 D_80140D2C_upperContact;
extern s32 D_80140D44_rearmTimer;
extern int D_80140D48_type39Spawned;
extern Zako *D_80140D4C_type39;
extern s32 D_80140D50_regroupFlag;
extern u8 D_800B1DB0_ringTemplate3[];
extern Zako D_800E6A20_zako[];
extern s32 D_800EC2CC_playerPosZ;
extern RoomModel *D_800B4E24_roomModels;

extern void Camera_GetAimPoint_8004B914(Actor *, s32, SVECTOR *);
extern void VectorNormalSS(SVECTOR *a, SVECTOR *b);
extern void Camera_EaseAt_80047578(Actor *, s32, s32, s32);
extern void Camera_EaseEye_80047484(Actor *, s32, s32, s32);
extern void Matrix_Identity_8004639C(MATRIX *);
extern void RotMatrixY(s32, MATRIX *);
extern void ApplyMatrixSV(MATRIX *m, void *arg1, SVECTOR *out);
extern void Effect_Spawn_80069918(int, SVECTOR *);
extern void Effect_SpawnRings_800702E4(SVECTOR *, u8 *, int, int, SVECTOR *);
extern s32 Save_ProgressByte_8009648C(s32);
extern s32 Mechanism_GetState_8005BB7C(s32);
extern void memset(void *, int, int);
extern void Items_Drop_80083B78(int, void *, int, int);
extern s32 Sound_AddLoopEntry_8008850C(s32 arg0, s32 arg1, void *arg2);
extern void Sound_FreeLoopSlot_800881F8(s32 arg0);
extern void Obj_PlaySE_80055424(Zako *, int);
extern void Sound_PlaySE_800878D0(s32);
extern void Zako_Kill_80051EB8(Zako *, int);
extern void Zako_AddHitSphere_8005815C(Type56Satellite *, s32, s32, s32, s32, s32, s32);
extern void Obj_TurnToward_8005687C(Zako *, s16, s16, s32, s32);
extern int abs(int);
extern void Effect_SpawnFrom_8006974C(s32 id, SVECTOR *pos, void *arg2, s32 arg3);
extern s32 Zako_AllocAttachPoint_80057160(Zako *, s32, s32);
extern void Zako_InitOrbit_80055F3C(Zako *, s32);
extern void Zako_EmptyStub_80058154(Zako *, s16);
extern s32 Player_WithinXZ_80057114(s32, s32, s32);
extern void Zako_OrbitPoint_80056258(Zako *, s16, s16, s16, s32);
extern s32 Zako_IsPlayerOutOfRange_8005656C(Zako *, s32, s32, s32, s32);
extern s32 Obj_Countdown_800558AC(Zako *, s32);
extern void Zako_ClampAnimFrame_800570F4(Zako *, s32);
extern void Zako_SetTypeModel_80052058(Zako *, s32);
extern s32 Zako_GetAnimTable_800520C8(Type56Satellite *, s32);
extern s32 Ground_GetHeight_80043420(s32, s32, s32);
extern void Shadow_Draw_8001F624(void *, s16, s32, s32);
extern void Matrix_FromDirXZ_80014824(void *, s32);
extern void RotMatrixX(s32, Mat32 *);
extern void CompMatrix(s32, Mat32 *, s32);
extern void ScaleMatrix(s32, s32 *);
extern void Model_PoseBones_800157A0(Type56Satellite *, s32);
extern void Model_ProjectVerts_80016A80(Type56Satellite *);
extern void Zako_DrawModel_80051AC4(void *, void *, Type56Satellite *, s32);
extern s32 rcos(s32);
extern s32 rsin(s32);
extern s32 Math_AngleXZ_80046360(s32, s32);
extern void Collision_Remove_80072078(void *);
extern void Target_Remove_8007CE24(void *);
extern void Collision_Set_80071EA4(int, void *, void *);
extern void Target_Add_8007CDE8(SVECTOR *);
extern void Zako_SpawnHitEffect_800573C0(void *, int, int, int);
extern s32 Obj_IsOffscreen_80051430(void *, s32, s32);
extern void Mechanism_Signal_8005B8A0(s32 arg0, s32 arg1, s32 arg2);
extern void Zako_SpawnType_80056BE4(s32 arg0, s32 arg1, s32 arg2);
extern void Zako_TakeHit_80052600(Zako *);
extern void Zako_PlayHitEffect_80052884(Zako *);
extern void Zako_EnableCollision_80051DEC(void);
extern s32 Zako_PopHitResult_8005830C(Zako *, s32);
extern void Zako_DisableCollision_80051E54(Zako *);
extern s32 Zako_AddHitSphereNear_80058240(Zako *, s32, s32, s32, s32, s32, s32);
extern s32 Zako_IsOutsideArea_80055390(Zako *, s32);
extern void Zako_StepOrbitAngle_80055A08(Zako *, s32);
extern void Zako_FacePathPoint_8005868C(Zako *, int);
extern void Zako_ChasePlayer_80055C20(Zako *, s32);
extern void Obj_ApplyVelocity_80055510(Zako *);
extern s32 Zako_WalkToXZ_80055AC0(Zako *, s16, s16, s32);
extern void Zako_TurnToPlayer_8005698C(Zako *);
extern int Collision_GetShape_800721D0(int);
extern void Zako_TakeDamage_800525C0(Zako *, int);
extern void Zako_SetForwardVel_80056220(Zako *, s32);
extern void Zako_ShakeCamera_800553EC(Zako *, s32);
extern s32 Zako_FindSlotByType_800569E4(s32, s32);
extern void Zako_OrbitHome_80055E8C(Zako *, s32);
extern void Zako_WalkSnap_80055480(Zako *);
extern void Sound_SetBGMVolume_80086488(s32, s32);
extern void Sound_StopAndUnload_800870A8(s32);
extern void Sound_StartBGM_80087534(void);
extern s32 Cutscene_IsActive_8009B880(void);
extern void Cutscene_Request_8009B890(s32);
extern void Camera_Shake_80048A20(s32);
extern void Pad_Vibrate_8001418C(s32, s32, s32);
extern void Effect_Break_8006AAC0(RoomObj *, s32, s32);
extern s32 Vec_Length_80046638(s32, s32, s32);
extern u32 SquareRoot0(s32);

s32 Mechanism_ChainCollisionOff_80140710(s16 entryIdx, s16 objIdx);
s32 Mechanism_ChainCollisionOn_801407AC(s16 entryIdx, s16 objIdx);

// ---- Specter Land ---------------------------------------------------------

// Camera motion hook (D_800AF220_camMotionHooks entries 1/4/5/6/10/12): when the focus is within 0xA00 (xz) of the zone point it forces the follow camera with eye y -0xD2 and distance 0x5E0; otherwise it eases the look-at to the focus (+0x1E y) and the eye to 0x12E0 from the zone point toward the focus (that direction turned by 0x2D), 0x348 above the look-at.
void SpecterLand_CameraHook_8013D000(Actor *actor) {
    Scratch *sc = (Scratch *)0x1F800000;
    SVECTOR pos;
    SVECTOR d;
    MATRIX m;
    s32 k;

    Camera_GetAimPoint_8004B914(actor, 2, &pos);
    d.vy = 0;
    d.vx = pos.vx - sc->focusX;
    d.vz = pos.vz - sc->focusZ;

    if (((s32 (*)(SVECTOR *, SVECTOR *))VectorNormalSS)(&d, &d) < 0x640000) {
        D_800E6990_cameraCtl.forceFollow = 1;
        D_800E6990_cameraCtl.eyeYOverride = -0xD2;
        D_800E6990_cameraCtl.useEyeY = 1;
        D_800E6990_cameraCtl.useDist = 1;
        D_800E6990_cameraCtl.distOverride = 0x5E0;
    } else {
        D_800E6990_cameraCtl.forceFollow = 0;
        D_800E6990_cameraCtl.useEyeY = 0;
        D_800E6990_cameraCtl.useDist = 0;
        sc->atTargetX = sc->focusX;
        sc->atTargetY = sc->focusY + 0x1E;
        sc->atTargetZ = sc->focusZ;
        Camera_EaseAt_80047578(actor, 2, 0x14, 2);
        // do/while(0): keeps &m and the later 0x12E0 in the same register (s0); needed for the byte match
        do { k = (s32)&m; } while (0);
        Matrix_Identity_8004639C((MATRIX *)k);
        RotMatrixY(0x2D, (MATRIX *)k);
        ApplyMatrixSV((MATRIX *)k, &d, &d);
        k = 0x12E0;
        sc->eyeTargetY = sc->atTargetY - 0x348;
        sc->eyeTargetX = pos.vx - ((d.vx * k) >> 12);
        sc->eyeTargetZ = pos.vz - ((d.vz * k) >> 12);
        Camera_EaseEye_80047484(actor, 2, 0x20, 2);
    }
}

void SpecterLand_BurstFlashRings_8013D180(Zako *e, s32 dx, s32 dy, s32 dz) {
    SVECTOR pos;
    SVECTOR rot;
    s32 i;

    pos.vx = e->posX + dx;
    pos.vy = e->posY + dy;
    pos.vz = e->posZ + dz;
    Effect_Spawn_80069918(0x113, &pos);

    for (i = 0; i < 3; i++) {
        rot.vx = ((u16)(D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1) >> 4) & 0xFF0;
        rot.vy = ((u16)(D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1) >> 4) & 0xFF0;
        rot.vz = ((u16)(D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1) >> 4) & 0xFF0;
        Effect_SpawnRings_800702E4(&pos, D_800B1D08_ringTemplate1, 1, i * 2, &rot);
    }
}

s32 SpecterLand_FightOver_8013D280(void) {
    s32 over = 0;

    if ((Save_ProgressByte_8009648C(4) >= 4) || ((Mechanism_GetState_8005BB7C(over) < 4) == 0)) {
        over = 1;
    }

    return over;
}

void SpecterLand_DropItems_8013D2D0(Src *src) {
    Vec4s dropPos;
    Vec4s pos;

    memset(&pos, 0, 8);
    pos.x = src->x;
    pos.y = src->y - 0x32;
    pos.z = src->z;
    dropPos = pos;
    Items_Drop_80083B78(1, &dropPos, 3, 1);
    Items_Drop_80083B78(3, &dropPos, 3, 0);
}

// ---- Zako type 0x5F -------------------------------------------------------

void ZakoAI_Type5F_StartLoopSE_8013D374(Zako *z) {
    if (z->loopSE == -1) {
        z->loopSE = Sound_AddLoopEntry_8008850C(0x70AF, 0x1000, &z->posX);
    }
}

void ZakoAI_Type5F_StopLoopSE_8013D3B4(Zako *z) {
    s8 slot;

    slot = z->loopSE;
    if (slot != -1) {
        Sound_FreeLoopSlot_800881F8(slot);
    }
}

void ZakoAI_Type5F_Pop_8013D3E4(s32 z) {
    SpecterLand_BurstFlashRings_8013D180((Zako *)z, 0, 0, 0);
    Obj_PlaySE_80055424((Zako *)z, 0x5F);
    Sound_PlaySE_800878D0(0x15);
    Zako_Kill_80051EB8((Zako *)z, 1);
    ZakoAI_Type5F_StopLoopSE_8013D3B4((Zako *)z);
}

void ZakoAI_Type5F_Explode_8013D43C(Zako *z) {
    s16 pos[3];

    pos[0] = z->posX;
    pos[1] = z->posY;
    pos[2] = z->posZ;
    Effect_Spawn_80069918(0x102, (SVECTOR *)pos);
    Obj_PlaySE_80055424(z, 0x6E);
    ((void (*)(Zako *, int, s16, s16, s32, s32, s32))Zako_AddHitSphere_8005815C)(z, 0x12C, z->rootTrans[0], z->rootTrans[1] - 0x64, z->rootTrans[2], 0x201, 0x201);
    Zako_Kill_80051EB8(z, 1);
    ZakoAI_Type5F_StopLoopSE_8013D3B4(z);
}

void ZakoAI_Type5F_CheckHit_8013D4D8(Zako *z) {
    u32 hit;

    hit = z->contact >> 0x1C;
    if (hit == 0xB) {
        SpecterLand_DropItems_8013D2D0((Src *)&z->posX);
        ZakoAI_Type5F_Pop_8013D3E4((s32)z);
        return;
    }

    if (hit == 1) {
        ZakoAI_Type5F_Explode_8013D43C(z);
    }
}

void ZakoAI_Type5F_Chase_8013D538(Zako *z) {
    s32 diff;

    diff = (D_800EC2C8_playerPosY - z->posY) - 0x32;
    if (abs(diff) >= 0xD) {
        if (diff > 0) {
            z->posY = z->posY + 0xC;
        } else if (diff < 0) {
            z->posY = z->posY - 0xC;
        }
    }

    Obj_TurnToward_8005687C(z, (s16) (D_800EC2A0_player.posX - z->posX), (s16) (D_800EC2A0_player.posZ - z->posZ), 0, z->turnSpeed);
    z->posX = z->posX + ((z->dir.vx * 35) >> 12);
    z->posZ = z->posZ + ((z->dir.vz * 35) >> 12);
}

void ZakoAI_Type5F_Trail_8013D62C(Zako *z) {
    s32 attach;

    attach = z->attach0;
    Effect_SpawnFrom_8006974C(0xCA, (SVECTOR *)attach, D_801409FC_effectScripts, 0);
    Effect_SpawnFrom_8006974C(0xCB, (SVECTOR *)attach, D_801409FC_effectScripts, 0);
}

void ZakoAI_Type5F_Init_8013D684(Zako *z) {
    z->shadowSize = 0x32;
    z->turnSpeed = 0x5B;
    z->size = 5;
    z->radius = 0x50;
    z->height = 0x82;
    z->flags.w &= ~0x1000;
    z->velY = 0;
    z->posY = z->homeY - 0x12C;
    z->flags.w &= ~0x2000;
    z->attach0 = Zako_AllocAttachPoint_80057160(z, 7, 0x5E);
    z->loopSE = -1;
    Zako_InitOrbit_80055F3C(z, 6);
    z->state = 1;
    z->anim = 0;
    z->animFrame = *z->animTable;
}

// ZAKO types 0x5F/0x61/0x63: orbiting flier that homes in on Spike with loop SE 0x70AF when he is in range and within 0x200 in y, and explodes when its 0x46 countdown runs out (the 71st frame of the chase) or on contact; shot down it drops items.
void ZakoAI_Type5F_Update_8013D738(Zako *z) {
    if (((z->flags.w >> 3) & 1) == 0) {
        ((void (*)(void))ZakoAI_Type5F_Init_8013D684)(); // takes z; it arrives through a0
        z->flags.w |= 8;
    }

    Zako_EmptyStub_80058154(z, z->radius);

    if (Player_WithinXZ_80057114(z->posX, z->posZ, 0x800) != 0) {
        z->size = 5;
    } else {
        z->size = 0;
    }

    switch (z->state) {
    case 1:
        ZakoAI_Type5F_CheckHit_8013D4D8(z);
        Zako_OrbitPoint_80056258(z, z->homeX, z->homeZ, z->areaRadius, 6);

        if (Zako_IsPlayerOutOfRange_8005656C(z, z->posX, z->posY, z->posZ, 0x400) != 0) {
            return;
        }

        if ((((D_800EC2C8_playerPosY - z->posY) < 0) ? (z->posY - D_800EC2C8_playerPosY) : (D_800EC2C8_playerPosY - z->posY)) < 0x200) {
            z->state = 2;
            z->anim = 1;
            z->animFrame = ((Unk8013D88 *)z->animTable)[1].start;
            Obj_Countdown_800558AC(z, 0x46);
            ZakoAI_Type5F_StartLoopSE_8013D374(z);
            z->flags.w |= 0x2000;
        }
        break;
    case 2:
        Zako_ClampAnimFrame_800570F4(z, ((Unk8013D88 *)z->animTable)[z->anim].end);

        if (z->countdown != 0) {
            z->countdown = z->countdown - 1;
        } else {
            ZakoAI_Type5F_Explode_8013D43C(z);
        }

        ZakoAI_Type5F_Chase_8013D538(z);
        ZakoAI_Type5F_Trail_8013D62C(z);
        ZakoAI_Type5F_CheckHit_8013D4D8(z);
        break;
    }
}

// ---- Zako type 0x56 -------------------------------------------------------

void ZakoAI_Type56_SatelliteSetAnim_8013D8F0(Type56Satellite *state, int animation)
{
    state->anim = animation;
    state->animFrame = state->anims[state->anim].start;
}

void ZakoAI_Type56_SatellitesInit_8013D910(void) {
    s32 i;
    s32 val;

    for (i = 4; i >= 0; i--) {
        switch (i % 3) {
        case 0:
            val = 0x5F;
            break;
        case 1:
            val = 0x61;
            break;
        case 2:
            val = 0x63;
            break;
        }

        Zako_SetTypeModel_80052058((Zako *)&D_80140A60_satellites[i], val);
        D_80140A60_satellites[i].anims = (Type56AnimRange *)Zako_GetAnimTable_800520C8(&D_80140A60_satellites[i], 0x5F);
        D_80140A60_satellites[i].radius = 0x50;
        D_80140A60_satellites[i].height = 0x82;
        D_80140A60_satellites[i].dir.pad = 3;
        D_80140A60_satellites[i].collFlags = -0x7EFD;
        D_80140A60_satellites[i].attack = 1;
        D_80140A60_satellites[i].id = i;
        D_80140A60_satellites[i].size = 0;
        D_80140A60_satellites[i].state = 1;
        D_80140A60_satellites[i].hasColl = 0;
        D_80140A60_satellites[i].timer = i * 0x33;
        D_80140A60_satellites[i].loopSE = -1;
        ZakoAI_Type56_SatelliteSetAnim_8013D8F0(&D_80140A60_satellites[i], 0);
    }
}

void ZakoAI_Type56_SatelliteStartLoopSE_8013DA44(Type56Satellite *sat) {
    if (sat->loopSE == -1) {
        sat->loopSE = Sound_AddLoopEntry_8008850C(0x70AF, 0x1000, &sat->posX);
    }
}

void ZakoAI_Type56_SatelliteStopLoopSE_8013DA84(Type56Satellite *sat) {
    s8 slot;

    slot = sat->loopSE;
    if (slot != -1) {
        Sound_FreeLoopSlot_800881F8(slot);
        sat->loopSE = -1;
    }
}

void ZakoAI_Type56_SatelliteDraw_8013DAC8(Type56Satellite *obj, s32 size, s8 *unk7C) {
    s32 scale[3];
    Mat32 mat;
    s32 tint;
    s32 phase;
    s32 temp;
    s32 temp2;
    s8 t;

    Shadow_Draw_8001F624(&obj->posX, (s16)Ground_GetHeight_80043420(obj->posX, obj->posY, obj->posZ), 100, *(s32 *)0x1F8003FC);
    Matrix_FromDirXZ_80014824(&obj->dir, obj->boneMats);

    if (*unk7C != 0) {
        mat = T_80140850;
        phase = D_800EC410_game.frame % 5;
        if (phase >= 3) {
            phase = 5 - phase;
        }

        tint = (phase * 255) / 2;
        t = *(u8 *)unk7C - 1;
        *unk7C = t;
        RotMatrixX(0x1000 - t * 10, &mat);
        temp2 = obj->boneMats;
        CompMatrix(temp2, &mat, temp2);
    } else {
        tint = 0;
    }

    temp = (size << 12) / 10;
    scale[2] = temp;
    scale[1] = temp;
    scale[0] = temp;
    ScaleMatrix(obj->boneMats, scale);
    Model_PoseBones_800157A0(obj, 3);
    Model_ProjectVerts_80016A80(obj);
    Zako_DrawModel_80051AC4(D_800EC410_game.db[D_800EC410_game.bufIdx].ot, D_800E7DC0_projVerts, obj, tint);
}

void ZakoAI_Type56_SatelliteTrail_8013DCC4(Type56Satellite *sat) {
    SVECTOR pos;

    ApplyMatrixSV(&D_800F48D0_poseMat7, sat->verts + 0x2F0, &pos);
    pos.vx += D_800F48D0_poseMat7.t[0];
    pos.vy += D_800F48D0_poseMat7.t[1];
    pos.vz += D_800F48D0_poseMat7.t[2];
    Effect_SpawnFrom_8006974C(0xCA, &pos, &D_801409FC_effectScripts, 0);
    Effect_SpawnFrom_8006974C(0xCB, &pos, &D_801409FC_effectScripts, 0);
}

void ZakoAI_Type56_SatelliteStepAnim_8013DD64(Type56Satellite *sat) {
    Type56Satellite *e;
    Type56AnimRange *step;
    u16 frame;

    e = sat;
    frame = e->animFrame + 1;
    step = (Type56AnimRange *)(e->anim * sizeof(Type56AnimRange) + (u32)e->anims);
    e->animFrame = frame;

    if (step->end < frame) {
        e->animFrame = step->start;
    }
}

void ZakoAI_Type56_SatelliteOrbit_8013DDAC(Type56Satellite *a, Zako *b) {
    s32 ang;
    s32 y;
    s32 *p;

    p = &a->posX;
    ang = (b->orbitAngle + ((a->id << 12) / D_80140CF4_satelliteCount)) % 4096;
    p[0] = b->posX + ((rcos(ang) * 300) >> 12);
    p[2] = b->posZ + ((rsin(ang) * 300) >> 12);
    y = ((rsin((ang + (((D_800EC410_game.frame % 60) << 12) / 60)) & 0xFFF) * 100) >> 12) - 600;
    p[1] = b->posY + y;
}

void ZakoAI_Type56_SatelliteFollow_8013DF10(Type56Satellite *a, Zako *b) {
    ZakoAI_Type56_SatelliteOrbit_8013DDAC(a, b);
    *(Unaligned8 *)&a->dir = *(Unaligned8 *)&b->dir;
}

s32 ZakoAI_Type56_SatelliteAtLaunchAngle_8013DF60(Type56Satellite *sat, Type56LaunchDir *boss) {
    SVECTOR dir;
    s32 dx;
    s32 dz;
    s32 dot;

    dx = sat->posX - boss->posX;
    dz = sat->posZ - boss->posZ;
    dir.vy = 0;
    dir.vx = dx;
    dir.vz = dz;
    VectorNormalSS(&dir, &dir);
    dot = (dir.vx * boss->launchDirX) + (dir.vz * boss->launchDirZ);
    if (dot < 0) {
        dot += 0xFFF;
    }

    return ((dot >> 0xC) < 0xF77) ^ 1;
}

void ZakoAI_Type56_SatelliteLaunch_8013DFF4(Type56Satellite *sat) {
    sat->state = 2;
    sat->timer = 0x46;
    ZakoAI_Type56_SatelliteSetAnim_8013D8F0(sat, 1);
    ZakoAI_Type56_SatelliteStartLoopSE_8013DA44(sat);
}

void ZakoAI_Type56_SatelliteCheckLaunch_8013E034(Type56Satellite *sat) {
    s32 ready;
    u8 delay;

    // SatellitesUpdate passes (sat, boss); the boss reaches AtLaunchAngle through a1
    ready = ((s32 (*)(Type56Satellite *))ZakoAI_Type56_SatelliteAtLaunchAngle_8013DF60)(sat);
    if (ready != 0) {
        D_80140CF8_nextSatellite = sat->id;
    }

    delay = sat->timer;
    if (delay != 0) {
        sat->timer = delay - 1;
        return;
    }

    if (ready != 0) {
        ZakoAI_Type56_SatelliteLaunch_8013DFF4(sat);
    }
}

void ZakoAI_Type56_SatelliteTurnToward_8013E098(Type56Satellite *sat, s16 dx, s16 dz) {
    s32 angle;
    s32 delta;
    s32 magnitude;
    s32 direction;
    s32 step;
    s32 base;
    s32 target;

    angle = Math_AngleXZ_80046360(sat->dir.vx, sat->dir.vz);
    target = Math_AngleXZ_80046360(dx, dz);
    base = angle - 0x3000;
    delta = (target - base) % 0x1000;
    if (delta != 0) {
        direction = delta > 0 ? 1 : -1;
        magnitude = abs(delta);
        if (magnitude > 0x800) {
            magnitude = 0x1000 - magnitude;
            direction = -direction;
        }

        step = 0x5B;
        if (magnitude < step) {
            step = magnitude;
        }

        step = angle + direction * step + 0x1000;
        angle = step % 0x1000;
        sat->dir.vx = rcos(angle);
        sat->dir.vz = rsin(angle);
    }
}

void ZakoAI_Type56_SatelliteChase_8013E1A4(Type56Satellite *sat) {
    s32 now;
    s32 base;
    s32 diff;

    now = D_800EC2C8_playerPosY;
    base = sat->posY;
    diff = (now - base) - 0x32;
    if (abs(diff) >= 0xD) {
        if (diff > 0) {
            sat->posY = base + 0xC;
        } else if (diff < 0) {
            sat->posY = base - 0xC;
        }
    }

    ZakoAI_Type56_SatelliteTurnToward_8013E098(sat, (s16) (D_800EC2A0_player.posX - sat->posX), (s16) (D_800EC2A0_player.posZ - sat->posZ));
    sat->posX += (sat->dir.vx * 5) >> 9;
    sat->posZ += (sat->dir.vz * 5) >> 9;
}

void ZakoAI_Type56_SatelliteRemoveCollision_8013E27C(Type56Satellite *sat) {
    sat->size = 0;

    if (sat->hasColl != 0) {
        Collision_Remove_80072078(&sat->posX);
        Target_Remove_8007CE24(sat->rootTrans);
        sat->hasColl = 0;
        sat->contact = 0;
    }
}

void ZakoAI_Type56_SatelliteAddCollision_8013E2C4(Type56Satellite *sat) {
    if (sat->hasColl == 0) {
        Collision_Set_80071EA4(4, &sat->posX, sat);
        Target_Add_8007CDE8((SVECTOR *)&sat->rootTrans);
        sat->hasColl = 1;
    }
}

void ZakoAI_Type56_SatelliteLaunchNext_8013E310(s32 satelliteId) {
    s32 id;
    s32 idx;
    s32 last;
    s32 cnt;
    Type56Satellite *p;

    id = satelliteId & 0xFF;
    idx = D_80140CF8_nextSatellite;
    last = D_80140CF4_satelliteCount - 1;
    if (id == last) {
        return;
    }

    if (id >= idx) {
        idx = id + 1;
    }

    cnt = last;
    while (id < cnt) {
        p = &D_80140A60_satellites[idx];
        if (p->size != 0 && p->state == 1) {
            p->timer = 0;
            return;
        }

        idx++;
        if (idx >= D_80140CF4_satelliteCount) {
            idx = id + 1;
        }

        cnt--;
    }
}

void ZakoAI_Type56_SatelliteExplode_8013E3B8(Type56Satellite *sat) {
    u16 pos[3];

    pos[0] = (u16)sat->posX;
    pos[1] = (u16)sat->posY;
    pos[2] = (u16)sat->posZ;
    Effect_Spawn_80069918(0x102, (SVECTOR *)pos);
    Sound_PlaySE_800878D0(0x6E);
    Zako_AddHitSphere_8005815C(sat, 0x12C, sat->rootTrans[0], (s16)(sat->rootTrans[1] - 0x64), sat->rootTrans[2], 0x201, 0x201);
    ZakoAI_Type56_SatelliteRemoveCollision_8013E27C(sat);
    ZakoAI_Type56_SatelliteStopLoopSE_8013DA84(sat);
}

void ZakoAI_Type56_SatelliteCheckHit_8013E44C(Type56Satellite *sat) {
    u32 hit;

    hit = sat->contact >> 0x1C;
    if (hit == 0xB) {
        Zako_SpawnHitEffect_800573C0(sat, 0, 0, 0);
        Sound_PlaySE_800878D0(0x5F);
        Sound_PlaySE_800878D0(0x15);
        ZakoAI_Type56_SatelliteRemoveCollision_8013E27C(sat);
        ZakoAI_Type56_SatelliteLaunchNext_8013E310(sat->id);
        SpecterLand_DropItems_8013D2D0((Src *)&sat->posX);
        ZakoAI_Type56_SatelliteStopLoopSE_8013DA84(sat);
        return;
    }

    if (hit == 1) {
        ZakoAI_Type56_SatelliteExplode_8013E3B8(sat);
    }
}

void ZakoAI_Type56_SatellitesUpdate_8013E4E0(void *boss) {
    s32 i;
    Type56Satellite *sat;
    u16 frame;

    for (i = D_80140CF4_satelliteCount - 1; i >= 0; i--) {
        sat = &D_80140A60_satellites[i];
        if (sat->size != 0) {
            switch (sat->state) {
            case 1:
                ZakoAI_Type56_SatelliteFollow_8013DF10(sat, boss);
                ZakoAI_Type56_SatelliteCheckHit_8013E44C(sat);
                ((void (*)(Type56Satellite *, void *))ZakoAI_Type56_SatelliteCheckLaunch_8013E034)(sat, boss);
                break;
            case 2:
                if (sat->timer != 0) {
                    sat->timer = sat->timer - 1;
                } else {
                    ZakoAI_Type56_SatelliteExplode_8013E3B8(sat);
                }

                frame = sat->animFrame;
                if (frame == sat->anims[sat->anim].end) {
                    sat->animFrame = frame - 1;
                }

                ZakoAI_Type56_SatelliteChase_8013E1A4(sat);
                ZakoAI_Type56_SatelliteCheckHit_8013E44C(sat);
                break;
            }

            ZakoAI_Type56_SatelliteStepAnim_8013DD64(sat);

            if (sat->size != 0) {
                if (Obj_IsOffscreen_80051430(&sat->posX, 0, 0) == 0) {
                    ZakoAI_Type56_SatelliteDraw_8013DAC8(sat, sat->size, &sat->unk7C);

                    if (sat->state == 2) {
                        ZakoAI_Type56_SatelliteTrail_8013DCC4(sat);
                    }
                }
            }
        }
    }
}

void ZakoAI_Type56_SatelliteEmerge_8013E650(s32 boss, s32 arg1) {
    Type56Satellite *p;
    s32 idx;
    Vec3s pos;

    idx = arg1 / 5;
    arg1 = 5 - (arg1 % 5);
    p = &D_80140A60_satellites[idx];
    p->size = arg1;
    p->state = 1;
    ZakoAI_Type56_SatelliteSetAnim_8013D8F0(p, 0);

    if (arg1 == 5) {
        pos.x = (u16)p->posX;
        pos.y = (u16)p->posY;
        pos.z = (u16)p->posZ;
        Effect_Spawn_80069918(5, (SVECTOR *)&pos);
        ZakoAI_Type56_SatelliteAddCollision_8013E2C4(p);
        p->timer = idx * 0x33;
    }
}

void ZakoAI_Type56_SatellitesExplodeAll_8013E730(void) {
    s32 i;

    for (i = D_80140CF4_satelliteCount - 1; i >= 0; i--) {
        if (D_80140A60_satellites[i].size != 0) {
            ZakoAI_Type56_SatelliteExplode_8013E3B8(&D_80140A60_satellites[i]);
        }
    }
}

// ---- Zako type 0x39 -------------------------------------------------------

void ZakoAI_Type39_SignalFightEnd_8013E7A0(void) {
    Mechanism_Signal_8005B8A0(6, 0, 0);
}

// ---- Zako type 0x56 -------------------------------------------------------

void ZakoAI_Type56_StartJuggle_8013E7C8(Zako *z) {
    z->turnSpeed = 0x38;
    z->state = 2;
    z->anim = 4;
    z->animFrame = ((Entity1 *)z->animTable)->anim4Start;
}

void ZakoAI_Type56_StartChase_8013E7F0(Zako *z) {
    z->state = 6;
    z->anim = 0;
    z->animFrame = *z->animTable;
    z->turnSpeed = 0x5B;
}

void ZakoAI_Type56_StartSummon_8013E814(Zako *z) {
    Sub8013E814 *sub = (Sub8013E814 *)z->animTable;
    z->state = 3;
    z->anim = 5;
    D_80140D40_hittable = 0;
    z->animFrame = sub->anim5Start;
}

void ZakoAI_Type56_SpawnType39_8013E83C(Zako *z) {
    Zako_SpawnType_80056BE4(0x39, 0, z->slot);
}

void ZakoAI_Type56_SignalDefeated_8013E864(void) {
    Mechanism_Signal_8005B8A0(11, 1, 0);
}

void ZakoAI_Type56_Remove_8013E88C(int z) {
    Zako_Kill_80051EB8((Zako *)z, 0);
    Collision_Remove_80072078(&D_80140D00_upperCollider);
    Target_Remove_8007CE24(&D_80140D38_upperTarget);
    ZakoAI_Type56_SatellitesExplodeAll_8013E730();
}

void ZakoAI_Type56_CheckHit_8013E8CC(Zako *obj) {
    if (D_80140D40_hittable != 0 && (D_80140D2C_upperContact >> 28) == 0xB) {
        obj->contact = D_80140D2C_upperContact;
        Zako_TakeHit_80052600(obj);
        Zako_PlayHitEffect_80052884(obj);
        Obj_PlaySE_80055424(obj, 0xAD);
        obj->contact = 0;

        if (obj->life < 13) {
            D_80140CF4_satelliteCount = 5;
        }

        if (obj->life == 0) {
            obj->anim = 0xB;
            obj->animFrame = ((Type56UpdateEntry *)obj->animTable)[0xB].start;
        } else if (obj->state == 4 || obj->state == 5) {
            obj->anim = 9;
            obj->animFrame = ((Type56UpdateEntry *)obj->animTable)[9].start;
            obj->prevAnim = 10;
        } else if (obj->state == 6 || obj->state == 7) {
            obj->anim = 1;
            obj->animFrame = ((Type56UpdateEntry *)obj->animTable)[1].start;
            obj->prevAnim = 0;
        } else {
            obj->anim = 1;
            obj->animFrame = ((Type56UpdateEntry *)obj->animTable)[1].start;
            obj->prevAnim = 4;
        }

        D_80140D40_hittable = 0;
        Zako_SetTypeModel_80052058(obj, 0xA5);
    } else if ((obj->flags.w >> 20) & 1) {
        obj->flags.w &= 0xFFEFFFFF;
        Zako_SetTypeModel_80052058(obj, 0x56);

        if (obj->life == 0) {
            ZakoAI_Type56_SpawnType39_8013E83C(obj);
            ZakoAI_Type56_Remove_8013E88C((int)obj);
        } else if (obj->state == 4 || obj->state == 5) {
            obj->state = 5;
            obj->countdown = 0;
        } else if (obj->state == 6 || obj->state == 7) {
            D_80140D44_rearmTimer = 30;
        } else {
            ZakoAI_Type56_StartJuggle_8013E7C8(obj);
        }
    }

    if (D_80140D44_rearmTimer != 0) {
        if (--D_80140D44_rearmTimer == 0) {
            D_80140D40_hittable = 1;
        }
    }
}

void ZakoAI_Type56_BodyHitSphere_8013EAD4(Zako *z) {
    u8 temp;

    temp = z->unk8F;
    if (temp != 0) {
        z->unk8F = temp - 1;
        if (z->unk8F == 0) {
            Zako_EnableCollision_80051DEC();
        }

        return;
    }

    if (Zako_PopHitResult_8005830C(z, 0) == 6) {
        Obj_PlaySE_80055424(z, 0x1C);
        z->unk8F = 0x1E;
        z->state = 7;
        z->turnSpeed = 0x38;
        z->countdown = 0x14;
        Zako_DisableCollision_80051E54(z);
        return;
    }

    if ((u32) (z->state - 6) < 2U) {
        z->hit[0] = Zako_AddHitSphereNear_80058240(z, 0x10E, (s16)z->posX, (s16) (z->posY - 0xA0), (s16)z->posZ, 1, 0x203);
    }
}

void ZakoAI_Type56_UpdateLaunchDir_8013EBC0(Zako *z) {
    s32 angle;
    s32 q;

    angle = z->heading + 0xC00;
    q = angle / 0x1000;
    q = angle - q * 0x1000;
    z->scaleX = rcos(q);
    z->scaleZ = rsin(q);
}

void ZakoAI_Type56_PlaceUpperCollider_8013EC24(Zako *self) {
    s32 z;
    D_80140D00_upperCollider.x = self->posX;
    D_80140D00_upperCollider.y = self->posY - 0x1A4;
    z = self->posZ;
    D_80140D38_upperTarget.vx = D_80140D00_upperCollider.x;
    D_80140D00_upperCollider.z = z;
    D_80140D38_upperTarget.vy = D_80140D00_upperCollider.y - 0xB4;
    D_80140D38_upperTarget.vz = D_80140D00_upperCollider.z;
}

s32 ZakoAI_Type56_UpdateKnockback_8013EC70(Zako *z) {
    s32 frame;

    if (SpecterLand_FightOver_8013D280() != 0) {
        ZakoAI_Type56_Remove_8013E88C((int)z);
        return 1;
    }

    if (z->kbMode != 0) {
        frame = z->animFrame - ((Anim *)z->animTable)[z->anim].start;

        if (Zako_IsOutsideArea_80055390(z, 0) != 0) {
            z->velX = 0;
            z->velZ = 0;
        }

        ZakoAI_Type56_PlaceUpperCollider_8013EC24(z);
        Zako_StepOrbitAngle_80055A08(z, 0x1C);
        ZakoAI_Type56_UpdateLaunchDir_8013EBC0(z);
        ZakoAI_Type56_SatellitesUpdate_8013E4E0(z);

        if (z->life == 0 && frame == 0x20) {
            ZakoAI_Type56_SignalDefeated_8013E864();
            z->size = 0;
            return 1;
        }

        return 1;
    }

    return 0;
}

void ZakoAI_Type56_Init_8013ED4C(Zako *actor)
{
    actor->shadowSize = 180;
    actor->attack = 1;
    actor->collFlags = 0x8103;
    actor->radius = 220;
    actor->height = 40;
    actor->turnSpeed = 56;
    actor->weight = 10;
    actor->life = 24;
    actor->size = 15;
    actor->hitAnim = 1;
    D_80140D40_hittable = 1;
    D_80140D44_rearmTimer = 0;
    D_80140D48_type39Spawned = 0;
    actor->flags.w = (actor->flags.w & ~0x1000) | 0x200000;
    ((Effect *)&D_80140D00_upperCollider)->field20 = 160;
    ((Effect *)&D_80140D00_upperCollider)->field22 = 360;
    ((Effect *)&D_80140D00_upperCollider)->field24 = 1;
    ((Effect *)&D_80140D00_upperCollider)->flags26 = 0x8103;
    ZakoAI_Type56_PlaceUpperCollider_8013EC24(actor);
    Collision_Set_80071EA4(4, ((Effect *)&D_80140D00_upperCollider), actor);
    Target_Add_8007CDE8(&D_80140D38_upperTarget);

    if (actor->pathLen != 0) {
        Zako_FacePathPoint_8005868C(actor, 1);
    }
}

// ZAKO type 0x56 (room 0x47): 24 life; summons 3 (5 below 13 life) orbiting satellites that it launches at Spike (they chase him and explode); at 0 life it respawns the room's inactive type 0x39 (Zako_SpawnType_80056BE4, parent = this slot) and removes itself.
void ZakoAI_Type56_Update_8013EE4C(Zako *z) {
    if (((z->flags.w >> 3) & 1) == 0) {
        ZakoAI_Type56_Init_8013ED4C(z);
        z->areaRadius = 0x600;
        ZakoAI_Type56_SatellitesInit_8013D910();
        D_80140CF4_satelliteCount = 3;
        z->state = 8;
        z->anim = 12;
        z->animFrame = ((Type56UpdateEntry *)z->animTable)[z->anim].start;
        z->flags.w |= 8;
    }

    Zako_EmptyStub_80058154(z, z->radius);

    if (ZakoAI_Type56_UpdateKnockback_8013EC70(z) != 0) {
        return;
    }

    ZakoAI_Type56_CheckHit_8013E8CC(z);
    ZakoAI_Type56_BodyHitSphere_8013EAD4(z);

    if (((D_800EC2C8_playerPosY - z->posY) < 0 ? -(D_800EC2C8_playerPosY - z->posY) : (D_800EC2C8_playerPosY - z->posY)) < 0x600) {
        z->size = 15;
    } else {
        z->size = 0;
    }

    switch (z->state) {
    case 8:
        Zako_ClampAnimFrame_800570F4(z, ((Type56UpdateEntry *)z->animTable)[z->anim].start + 1);

        if (Zako_IsPlayerOutOfRange_8005656C(z, z->homeX, z->posY, z->homeZ, z->searchRadius) == 0) {
            z->state = 9;
            Obj_PlaySE_80055424(z, 0xAC);
        }
        break;
    case 9:
        if (z->animFrame >= ((Type56UpdateEntry *)z->animTable)[z->anim].end) {
            switch (z->anim) {
            case 3:
                ZakoAI_Type56_StartChase_8013E7F0(z);
                break;
            case 12:
                z->anim = 13;
                z->animFrame = ((Type56UpdateEntry *)z->animTable)[z->anim].start;
                break;
            case 13:
                z->anim = 2;
                z->animFrame = ((Type56UpdateEntry *)z->animTable)[z->anim].start;
                break;
            case 2:
                z->anim = 3;
                z->animFrame = ((Type56UpdateEntry *)z->animTable)[z->anim].start;
                break;
            }
        }
        break;
    case 6:
        Zako_ChasePlayer_80055C20(z, 0xC);
        Obj_ApplyVelocity_80055510(z);

        if (Zako_IsOutsideArea_80055390(z, 0) != 0) {
            z->state = 7;
            z->turnSpeed = 0x38;
        }
        break;
    case 7:
        if (z->countdown != 0) {
            z->countdown--;
        }

        if (Zako_WalkToXZ_80055AC0(z, z->homeX, z->homeZ, 0x14) != 0 && z->countdown == 0) {
            if (z->life >= 13) {
                ZakoAI_Type56_StartChase_8013E7F0(z);
            } else {
                ZakoAI_Type56_StartJuggle_8013E7C8(z);
            }
        } else {
            Obj_ApplyVelocity_80055510(z);
        }
        break;
    case 1:
        Zako_TurnToPlayer_8005698C(z);

        if (z->anim == 3 && z->animFrame == ((Type56UpdateEntry *)z->animTable)[z->anim].start + 0x29) {
            ZakoAI_Type56_StartJuggle_8013E7C8(z);
        }
        break;
    case 2:
        Zako_TurnToPlayer_8005698C(z);

        if (z->animFrame >= ((Type56UpdateEntry *)z->animTable)[z->anim].end) {
            ZakoAI_Type56_StartSummon_8013E814(z);
        }
        break;
    case 3:
        if (((Type56UpdateEntry *)z->animTable)[z->anim].end - z->animFrame <= D_80140CF4_satelliteCount * 5 - 1) {
            ZakoAI_Type56_SatelliteEmerge_8013E650((s32)z, ((Type56UpdateEntry *)z->animTable)[z->anim].end - z->animFrame);
        }

        if (z->animFrame >= ((Type56UpdateEntry *)z->animTable)[z->anim].end) {
            z->state = 4;
            z->anim = 6;
            z->animFrame = ((Type56UpdateEntry *)z->animTable)[z->anim].start;
        }
        break;
    case 4:
        Zako_StepOrbitAngle_80055A08(z, 0x1C);
        Zako_TurnToPlayer_8005698C(z);
        ZakoAI_Type56_UpdateLaunchDir_8013EBC0(z);

        if (z->animFrame >= ((Type56UpdateEntry *)z->animTable)[z->anim].end) {
            z->state = 5;
            z->anim = 7;
            z->animFrame = ((Type56UpdateEntry *)z->animTable)[z->anim].start;
            Obj_Countdown_800558AC(z, D_80140CF4_satelliteCount * 51);
            D_80140D40_hittable = 1;
        }
        break;
    case 5:
        Zako_StepOrbitAngle_80055A08(z, 0x1C);
        ZakoAI_Type56_UpdateLaunchDir_8013EBC0(z);

        if (Obj_Countdown_800558AC(z, -1) == 0 && z->animFrame >= ((Type56UpdateEntry *)z->animTable)[z->anim].end) {
            switch (z->anim) {
            case 7:
                z->anim = 8;
                z->animFrame = ((Type56UpdateEntry *)z->animTable)[z->anim].start;
                break;
            case 8:
                z->anim = 10;
                z->animFrame = ((Type56UpdateEntry *)z->animTable)[z->anim].start;
                break;
            case 10:
                ZakoAI_Type56_StartSummon_8013E814(z);
                break;
            }
        }
        break;
    }

    ZakoAI_Type56_PlaceUpperCollider_8013EC24(z);
    ZakoAI_Type56_SatellitesUpdate_8013E4E0(z);
}

// ---- Zako type 0x39 -------------------------------------------------------

void ZakoAI_Type39_BodyHitSphere_8013F37C(Zako *z) {
    if (z->unk8F != 0) {
        z->unk8F--;
        if (z->unk8F == 0) {
            Zako_EnableCollision_80051DEC();
        }

        return;
    }

    if (Zako_PopHitResult_8005830C(z, 0) == 6) {
        Obj_PlaySE_80055424(z, 0x1C);
        z->unk8F = 0x1E;
        Zako_DisableCollision_80051E54(z);
        z->countdown = 0;
        return;
    }

    if (z->anim == 1) {
        z->hit[0] = Zako_AddHitSphereNear_80058240(z, 0xC8, (s16)z->posX, (s16)(z->posY - 0xA0), (s16)z->posZ, 0xA01, 0x101);
    }
}

void ZakoAI_Type39_Dust_8013F450(Zako *z) {
    SVECTOR pos;

    pos.vx = z->posX;
    pos.vy = z->posY;
    pos.vz = z->posZ;
    Effect_Spawn_80069918(5, &pos);
}

void ZakoAI_Type39_StopLoopSE_8013F490(Zako *z) {
    s8 slot;

    slot = z->loopSE;
    if (slot != -1) {
        Sound_FreeLoopSlot_800881F8(slot);
    }

    z->loopSE = -1;
}

void ZakoAI_Type39_SetLoopSE_8013F4D4(Zako *z, s32 se) {
    if (z->loopSE != -1) {
        ((void (*)(void))ZakoAI_Type39_StopLoopSE_8013F490)(); // takes z; it arrives through a0
    }

    z->loopSE = Sound_AddLoopEntry_8008850C(se | 0x7000, 0x1000, &z->posX);
}

void ZakoAI_Type39_Init_8013F528(Zako *z) {
    z->shadowSize = 0xB4;
    z->turnSpeed = 0x2D;
    z->attack = 1;
    z->collFlags = -0x7EFD;
    z->radius = 0x8C;
    z->height = 0x168;
    z->weight = 0xA;
    z->life = 0xE;
    z->hitAnim = 3;
    z->size = 0xF;
    z->loopSE = -1;
    D_80140D40_hittable = 1;
    D_80140D48_type39Spawned = 1;
    z->flags.w = z->flags.w & ~0x1000;
    ZakoAI_Type39_SetLoopSE_8013F4D4(z, 0xB1);
    z->state = 1;
    z->anim = 3;
    D_80140D4C_type39 = z;
    z->animFrame = ((Sub8013F528 *)z->animTable)->anim3Start;
}

void ZakoAI_Type39_StartTurn_8013F5F8(Zako *z) {
    z->state = 3;
    z->anim = 4;
    D_80140D40_hittable = 0;
    z->animFrame = ((SubEntity *)z->animTable)->anim4Start;
    Zako_SetTypeModel_80052058(z, 0x56);
    ZakoAI_Type39_StopLoopSE_8013F490(z);
}

void ZakoAI_Type39_CheckHit_8013F64C(Zako *actor)
{
    if (D_80140D40_hittable && (actor->contact >> 28) == 11 &&
        Player_WithinXZ_80057114(actor->homeX, actor->homeZ, actor->areaRadius)) {
        Zako_TakeDamage_800525C0(actor, Collision_GetShape_800721D0((unsigned short)actor->contact & 0xFFF));
        ZakoAI_Type39_StartTurn_8013F5F8(actor);
        D_80140D40_hittable = 0;
        actor->turnLeft = 0;
        actor->hitFlash = 20;
        Zako_PlayHitEffect_80052884(actor);
        SpecterLand_BurstFlashRings_8013D180(actor, 0, 0, 0);
    }
}

// Was Exhaust. Called only in states 1 and 2, while the clown lies on its back (anim 3, when Spike can hit it): in
// the running game it draws small yellow twinkles above its head, nothing from its rear (2026-10-09-ingame-tests-round4/S5-verdicts.tsv).
void ZakoAI_Type39_DownedSparkles_8013F6FC(Zako *z) {
    Vec3s pos;
    s32 phase;

    pos.x = z->posX - ((s32) (z->dir.vx * 0x7D) >> 0xB);
    pos.y = z->posY - 0xC8;
    phase = D_800EC410_game.frame & 3;
    pos.z = z->posZ - ((s32) (z->dir.vz * 0x7D) >> 0xB);

    if (phase == 0) {
        Effect_SpawnFrom_8006974C(0xC8, (SVECTOR *)&pos, (void *)&D_801409FC_effectScripts, 0);
    } else if (phase == 2) {
        Effect_SpawnFrom_8006974C(0xC9, (SVECTOR *)&pos, (void *)&D_801409FC_effectScripts, 0);
    }
}

// ZAKO type 0x39, the second form of type 0x56: 14 life; it starts on its back, open to hits; after a hit, or when Spike is level with it and more than 0x600 away, it turns and charges at him until it leaves its area, bounces back and lies open to hits again for 0x3C frames; its death signals the end of the fight (cutscene 3).
void ZakoAI_Type39_Update_8013F7A8(Zako *z) {
    Vec3s v;
    s32 i;
    u16 t;

    if (((z->flags.w >> 3) & 1) == 0) {
        ZakoAI_Type39_Init_8013F528(z);
        z->flags.w |= 8;
    }

    Zako_EmptyStub_80058154(z, z->radius);
    ZakoAI_Type39_BodyHitSphere_8013F37C(z);

    switch (z->state) {
    case 1:
        ZakoAI_Type39_DownedSparkles_8013F6FC(z);

        if (((D_800EC2C8_playerPosY - z->posY) < 0 ? -(D_800EC2C8_playerPosY - z->posY) : (D_800EC2C8_playerPosY - z->posY)) < 30 &&
            Player_WithinXZ_80057114(z->posX, z->posZ, 0x600) == 0) {
            ZakoAI_Type39_StartTurn_8013F5F8(z);
        } else {
            ZakoAI_Type39_CheckHit_8013F64C(z);
        }
        break;
    case 2:
        ZakoAI_Type39_DownedSparkles_8013F6FC(z);
        ZakoAI_Type39_CheckHit_8013F64C(z);

        if (Obj_Countdown_800558AC(z, -1) == 0) {
            ZakoAI_Type39_StartTurn_8013F5F8(z);
        }
        break;
    case 3:
        Obj_TurnToward_8005687C(z, D_800EC2A0_player.posX - z->posX, D_800EC2A0_player.posZ - z->posZ, 0, 0x1000);

        if (z->animFrame >= ((Type56UpdateEntry *)z->animTable)[z->anim].end) {
            if (z->life != 0) {
                z->state = 4;
                z->anim = 0;
                z->animFrame = ((Type56UpdateEntry *)z->animTable)[z->anim].start;
                Obj_Countdown_800558AC(z, 0x1E);
                ZakoAI_Type39_Dust_8013F450(z);
            } else {
                z->state = 6;
                z->anim = 5;
                z->animFrame = ((Type56UpdateEntry *)z->animTable)[z->anim].start;
            }
        }
        break;
    case 4:
        if (z->countdown != 0) {
            z->countdown--;
            Zako_TurnToPlayer_8005698C(z);
        }

        Zako_SetForwardVel_80056220(z, 0x2D);

        if (Zako_IsOutsideArea_80055390(z, 0) != 0) {
            z->state = 5;
            z->anim = 2;
            z->animFrame = ((Type56UpdateEntry *)z->animTable)[2].start;
            z->velX /= -2;
            z->velZ /= -2;
            z->turnLeft = 0;
            Zako_ShakeCamera_800553EC(z, 1);
            Zako_SetTypeModel_80052058(z, 0x39);
            Obj_PlaySE_80055424(z, 0xB2);
            ZakoAI_Type39_StopLoopSE_8013F490(z);
            D_80140D50_regroupFlag = 1;
            Sound_PlaySE_800878D0(0x79);

            for (i = 0; i < 32; i++) {
                D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1;
                v.x = z->posX + (((D_800AE9D0_rand1 >> 8) - 0x80) * 2);
                D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1;
                v.y = z->posY - (D_800AE9D0_rand1 >> 8);
                D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1;
                v.z = z->posZ + (((D_800AE9D0_rand1 >> 8) - 0x80) * 2);
                Effect_Spawn_80069918(6, (SVECTOR *)&v);
            }

            v.x = z->posX + z->dir.vx / 16;
            v.y = z->posY - 0x100;
            v.z = z->posZ + z->dir.vz / 16;
            Effect_SpawnRings_800702E4((SVECTOR *)&v, (u8 *)D_800B1DB0_ringTemplate3, 1, 0, (SVECTOR *)&z->dir.vx);
        } else {
            if (z->anim == 1) {
                ZakoAI_Type39_Dust_8013F450(z);
            }

            Obj_ApplyVelocity_80055510(z);
        }

        if (z->animFrame >= ((Type56UpdateEntry *)z->animTable)[z->anim].end && z->anim == 0) {
            z->anim = 1;
            z->animFrame = ((Type56UpdateEntry *)z->animTable)[z->anim].start;
            ZakoAI_Type39_SetLoopSE_8013F4D4(z, 0x7C);
        }
        break;
    case 5:
        Obj_ApplyVelocity_80055510(z);

        if (z->animFrame >= ((Type56UpdateEntry *)z->animTable)[z->anim].end) {
            z->state = 2;
            z->anim = 3;
            z->animFrame = ((Type56UpdateEntry *)z->animTable)[z->anim].start;
            Obj_Countdown_800558AC(z, 0x3C);
            D_80140D40_hittable = 1;
            ZakoAI_Type39_SetLoopSE_8013F4D4(z, 0xB1);
        }
        break;
    case 6:
        if (z->animFrame == ((Type56UpdateEntry *)z->animTable)[z->anim].end - 10) {
            Zako_ShakeCamera_800553EC(z, 2);

            for (i = 0; i < 24; i++) {
                D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1;
                v.x = z->posX + (((D_800AE9D0_rand1 >> 8) - 0x80) * 4);
                D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1;
                v.y = z->posY - (D_800AE9D0_rand1 >> 9);
                D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1;
                v.z = z->posZ + (((D_800AE9D0_rand1 >> 8) - 0x80) * 4);
                Effect_Spawn_80069918(0x16, (SVECTOR *)&v);
                Effect_Spawn_80069918(6, (SVECTOR *)&v);
            }

            v.x = z->posX;
            v.y = z->posY - 0x20;
            v.z = z->posZ;
            Effect_SpawnRings_800702E4((SVECTOR *)&v, (u8 *)D_800B1DB0_ringTemplate3, 1, 0, (SVECTOR *)0);
            Sound_PlaySE_800878D0(0x79);
        }

        if (z->animFrame >= ((Type56UpdateEntry *)z->animTable)[z->anim].end) {
            ZakoAI_Type39_SignalFightEnd_8013E7A0();
            Zako_Kill_80051EB8(z, 0);
        }
        break;
    }
}

// ---- Zako type 0x22 -------------------------------------------------------

void ZakoAI_Type22_RemoveAfterFight_8013FE04(void) {
    s32 slot;

    slot = Zako_FindSlotByType_800569E4(0x22, 1);
    if (slot != -1) {
        Zako_Kill_80051EB8(&D_800E6A20_zako[slot], 0);
    }
}

s32 ZakoAI_Type22_NearType39_8013FE5C(Zako *z, s32 radius) {
    s32 dx;
    s32 dz;
    s32 r;

    dx = z->posX - D_80140D4C_type39->posX;
    dz = z->posZ - D_80140D4C_type39->posZ;
    r = radius + 0x800;
    return ((dx * dx) + (dz * dz)) < (r * r);
}

void ZakoAI_Type22_Dust_8013FEB0(Zako *z) {
    SVECTOR pos;

    pos.vx = z->posX;
    pos.vy = z->posY;
    pos.vz = z->posZ;
    Effect_Spawn_80069918(4, &pos);
}

void ZakoAI_Type22_PickOrbitSide_8013FEF0(Zako *self) {
    s32 h1;
    s32 x;
    s32 z;
    s32 dz;
    Zako *o;

    h1 = self->homeX;
    x = self->posX;
    o = D_80140D4C_type39;
    z = self->posZ;
    dz = self->homeZ - z;
    self->flags.w = (self->flags.w & 0xFFF7FFFF) |
        ((u32) (((h1 - x) * (o->posZ - z)) - ((o->posX - x) * dz)) >> 0x1F) << 0x13;
}

void ZakoAI_Type22_JoinOrbit_8013FF58(Zako *z) {
    s32 angle;

    z->areaRadius = D_80140D4C_type39->areaRadius - 0x200;
    z->homeX = D_80140D4C_type39->homeX;
    z->homeZ = D_80140D4C_type39->homeZ;
    Zako_InitOrbit_80055F3C(z, 0x28);
    ZakoAI_Type22_PickOrbitSide_8013FEF0(z);
    angle = Math_AngleXZ_80046360(z->posX - D_80140D4C_type39->homeX, z->posZ - D_80140D4C_type39->homeZ);
    z->orbitAngle = angle % 0x1000;
    z->state = 2;
    z->anim = 3;
    z->animFrame = ((Unk88Struct *)z->animTable)->anim3Start;
    Obj_Countdown_800558AC(z, 0x14);
}

void ZakoAI_Type22_CheckRegroup_8014001C(Zako *z) {
    if (D_80140D50_regroupFlag != 0) {
        ((void (*)(void))ZakoAI_Type22_JoinOrbit_8013FF58)(); // takes z; it arrives through a0
        z->anim = 1;
        D_80140D50_regroupFlag = 0;
        z->animFrame = ((SubObj *)z->animTable)->anim1Start;
    }
}

// ZAKO type 0x22: circles the type 0x39 home once it exists; removed when the fight is over.
void ZakoAI_Type22_Update_80140070(Zako *obj) {
    s32 d;

    if (!((obj->flags.w >> 3) & 1)) {
        obj->shadowSize = 100;
        obj->turnSpeed = 0xB6;
        obj->state = 1;
        obj->anim = 0;
        obj->flags.w &= ~0x1000;
        D_80140D50_regroupFlag = 0;
        obj->animFrame = ((Type56UpdateEntry *)obj->animTable)[0].start;
        obj->flags.w |= 8;
    }

    d = D_800EC2C8_playerPosY - obj->posY;
    if ((d >= 0 ? d : obj->posY - D_800EC2C8_playerPosY) < 0x600) {
        obj->size = 10;
    } else {
        obj->size = 0;
    }

    if (SpecterLand_FightOver_8013D280() != 0) {
        Zako_Kill_80051EB8(obj, 0);
        return;
    }

    Zako_EmptyStub_80058154(obj, obj->radius);
    ZakoAI_Type22_CheckRegroup_8014001C(obj);

    switch (obj->state) {
    case 1:
        Zako_TurnToPlayer_8005698C(obj);

        if (D_80140D48_type39Spawned != 0) {
            ZakoAI_Type22_JoinOrbit_8013FF58(obj);
        }
        break;
    case 2:
        Zako_TurnToPlayer_8005698C(obj);

        if (Obj_Countdown_800558AC(obj, -1) == 0) {
            if (ZakoAI_Type22_NearType39_8013FE5C(obj, 0) != 0) {
                obj->state = 3;
                obj->anim = 2;
                obj->animFrame = ((Type56UpdateEntry *)obj->animTable)[2].start;
            }
        }
        break;
    case 3:
        if (ZakoAI_Type22_NearType39_8013FE5C(obj, 0x12C) != 0) {
            ZakoAI_Type22_PickOrbitSide_8013FEF0(obj);
            Zako_OrbitHome_80055E8C(obj, 0x28);
            Zako_WalkSnap_80055480(obj);
            ZakoAI_Type22_Dust_8013FEB0(obj);
        } else {
            ZakoAI_Type22_JoinOrbit_8013FF58(obj);
        }
        break;
    }
}

// ---- Mechanisms -----------------------------------------------------------

s32 Mechanism_FightCutscenesInit_80140264(Unk80140264 *e) {
    e->unk6 = 0;
    e->state = e->unk8;
    return 0;
}

s32 Mechanism_FightCutscenesUpdate_80140278(Arg *e) {
    if (D_800EC410_game.gameMode == 0x13) {
        return 0;
    }

    switch (e->state) {
    case 0:
        if (D_800EC2CC_playerPosZ >= -0x7FF) {
            e->state = 1;
            e->unk6 = 0;
            Sound_SetBGMVolume_80086488(2, 0x28);
            Cutscene_Request_8009B890(2);
        }
        break;
    case 1:
        if (Cutscene_IsActive_8009B880() == 0) {
            Sound_SetBGMVolume_80086488(0, 0);
            e->state = 3;
            e->signaled = 0;
        }
        break;
    case 2:
        if (D_800EC2CC_playerPosZ >= -0x7FF) {
            e->state = 3;
            e->signaled = 0;
        }
        break;
    case 3:
        if (e->signaled != 0) {
            e->state = 4;
            Sound_StopAndUnload_800870A8(2);
            Cutscene_Request_8009B890(3);
        }
        break;
    case 4:
        if (Cutscene_IsActive_8009B880() == 0) {
            e->state = 5;
            Sound_StartBGM_80087534();
        }
        break;
    case 5:
        break;
    }

    return 0;
}

// Empty mechanism init (D_800AF948_mechanismTables[0x47] entry 3); returns 0.
s32 Mechanism_EmptyInit_801403BC(void) {
    return 0;
}

// Empty mechanism update (D_800AF948_mechanismTables[0x47] entry 3); returns 0.
s32 Mechanism_EmptyUpdate_801403C4(void) {
    return 0;
}

s32 Mechanism_BreakAwayInit_801403CC(Unk801403CC *e) {
    e->state = 0;
    e->unk6 = 0;
    return 0;
}

// Breaks its room object away (debris, shake, rumble) when its entry is set to state 1; in the running game that happens when type 0x56 is defeated (ledger: 2026-10-08-ingame-tests-round2 L3, defeat56 records). Does nothing while entry 0 is in state 5 or gameMode is 0x13.
// State 2 instead restores its collision and model once Spike is near (0, -0xA00, 0xD00) at y >= -0xC2F.
s32 Mechanism_BreakAwayUpdate_801403DC(Mechanism *e) {
    RoomObj *obj;
    s32 unused[2];

    if (D_800EC410_game.mechanisms->state == 5) {
        return 0;
    }

    if (D_800EC410_game.gameMode == 0x13) {
        return 0;
    }

    obj = &D_800EC410_game.roomObjs[e->roomObj];

    switch (e->state) {
    case 0:
        break;
    case 1:
        e->state = 3;
        Camera_Shake_80048A20(0);
        Pad_Vibrate_8001418C(0, 1, 3);
        obj->flags |= 0x8000;

        if (obj->model >= 0) {
            D_800B4E24_roomModels[obj->model].areaMask = 0;
            Effect_Break_8006AAC0(obj, obj->model, 1);
        }
        break;
    case 2:
        if (Vec_Length_80046638(D_800EC2A0_player.posX, D_800EC2A0_player.posY + 0xA00, D_800EC2A0_player.posZ - 0xD00) < 0x9D0) {
            if (D_800EC2A0_player.posY >= -0xC2F) {
                obj->flags &= 0x7FFF;

                if (obj->model >= 0) {
                    D_800B4E24_roomModels[obj->model].areaMask = 0xFFFF;
                }

                e->state = 3;
            }
        }
        break;
    }

    return 0;
}

s32 Mechanism_ZoneChainOffInit_80140564(Unk80140564 *e) {
    e->state = 0;
    e->unk6 = 0;
    return 0;
}

s32 Mechanism_ZoneChainOffUpdate_80140574(Mechanism *e) {
    RoomObj *obj;
    s32 dx, dz;

    switch (e->state) {
    case 0:
        obj = &D_800EC410_game.roomObjs[e->roomObj];
        dx = D_800EC2A0_player.posX - obj->x;
        dz = D_800EC2A0_player.posZ - obj->z;
        if (SquareRoot0(dx * dx + dz * dz) < obj->sizeX) {
            if (D_800EC2A0_player.posY - D_800EC2A0_player.height > obj->y - obj->sizeY) {
                Mechanism_ChainCollisionOff_80140710(e->unk8, e->unkA);
                e->state = 1;
            }
        }
        break;
    case 1:
        obj = &D_800EC410_game.roomObjs[e->roomObj];
        dx = D_800EC2A0_player.posX - obj->x;
        dz = D_800EC2A0_player.posZ - obj->z;
        if (SquareRoot0(dx * dx + dz * dz) > obj->sizeX) {
            Mechanism_ChainCollisionOn_801407AC(e->unk8, e->unkA);
            e->state = 0;
        }
        break;
    }

    return 0;
}

s32 Mechanism_ChainCollisionOff_80140710(s16 entryIdx, s16 objIdx) {
    RoomObj *obj;

    if (objIdx >= 0) {
        obj = &D_800EC410_game.roomObjs[objIdx];
        obj->flags |= 0x8000;
    }

    if (entryIdx < 0) {
        return 0;
    }

    Mechanism_ChainCollisionOff_80140710(D_800EC410_game.mechanisms[entryIdx].unk8, D_800EC410_game.mechanisms[entryIdx].unkA);
    return 0;
}

s32 Mechanism_ChainCollisionOn_801407AC(s16 entryIdx, s16 objIdx) {
    RoomObj *obj;

    if (objIdx >= 0) {
        obj = &D_800EC410_game.roomObjs[objIdx];
        obj->flags &= 0x7FFF;
    }

    if (entryIdx < 0) {
        return 0;
    }

    Mechanism_ChainCollisionOn_801407AC(D_800EC410_game.mechanisms[entryIdx].unk8,
                  D_800EC410_game.mechanisms[entryIdx].unkA);
    return 0;
}
