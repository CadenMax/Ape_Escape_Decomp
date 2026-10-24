// dinosaur_valley.c: Dinosaur Valley's room code: its enemies and mechanisms, 0x8013D000-0x80140EB0,
// ZakoAI_Type00_IsStickShaken_8013D000 .. Mechanism_CounterSEUpdate_80140E40 in address order (72 functions). One
// of the developers' original files, recovered from the link layout: it opens the module, at its load address; it
// runs to the end of the module's code, where the data begins (build/tu-map/bns.tsv). Every object starts
// 16-aligned here, so only 15 of its function starts could begin an object unseen (16-aligned, no padding before
// them); the rodata order ties 4 of them to the functions before it and the other 11 show nothing either way, so it
// is one file as far as the layout shows. The file name is ours: no string in the module names a source file. One
// setting builds the whole file: GCC 2.8.1 -O2 -G0 -mhard-float with gas, pinned for each of its functions
// (tools/compiler_assignments.json).
#include "ctx.h"
#include "pad.h"
#include "zako.h"
#include "player.h"
#include "game.h"
#include "zakoshots.h"
#include "roomobj.h"

#define ABS(x) ((x) < 0 ? -(x) : (x))

typedef struct Unk74 {
    s16 x;                              // attach point x
    s16 y;                              // attach point y
    s16 z;                              // attach point z
} Unk74;

typedef struct SubD {
    u8 pad0[0x14];
    u16 anim5Start;                     // animTable[5].start
    u16 unk16;
    u16 anim6Start;                     // animTable[6].start
    u16 unk1A;
    u16 anim7Start;                     // animTable[7].start
} SubD;

typedef struct Node {
    u16 x;
    u16 y;                              // 0x02 path point y (not read here)
    u16 z;                              // 0x04 path point z (compared with posZ for Obj_TurnToward)
    u16 unk6;
} Node;

typedef struct SubB {
    u8 unk0[0x8];
    u16 anim2Start;                     // animTable[2].start
} SubB;

typedef struct Sub {
    char pad0[0x20];
    u16 anim8Start;                     // animTable[8].start
} Sub;

typedef struct SubD8AC {
    u8 pad0[0x10];
    u16 anim4Start;                     // animTable[4].start
} SubD8AC;

typedef struct Entry {
    u16 start;                          // animTable entry start frame
    u16 end;                            // animTable entry end frame
} Entry;

typedef struct Unk88 {
    u8 unk0[0x8];
    u16 anim2Start;                     // animTable[2].start
} Unk88;

typedef struct {
    s32 x;
    s32 y;
    s32 z;
    u8 pad0C[0x14];
    s16 radius;                         // 0x20 CollisionShape.radius
    s16 height;                         // 0x22 CollisionShape.height
} Struct80141168;

typedef struct {
    unsigned char pad0[0x24];
    int x;
    int y;
    int z;
    unsigned char pad30[0x30];
    SVECTOR rotation;                   // read as a direction (vx, vz) scaled by 0x1000
} Actor;

typedef struct {
    s16 x;                              // puff position x (local, then world)
    s16 y;                              // y
    s16 z;                              // z
} Vec3s;

typedef struct Type01PlayStepSENode {
    u16 start;                          // animTable entry start frame
    u16 end;                            // animTable entry end frame
} Type01PlayStepSENode;

typedef struct UnkStruct {
    u8 pad_00[0x20];
    s16 radius;                         // 0x20 CollisionShape.radius
    s16 height;                         // 0x22 CollisionShape.height
    s16 unk24;
    s16 flags;                          // 0x26 CollisionShape.flags
} UnkStruct;

typedef struct AnimEntry {
    u16 start;                          // animTable entry start frame
    u16 end;                            // animTable entry end frame
} AnimEntry;

typedef struct Vec8013F300 {
    s16 x;
    s16 y;
    s16 z;
} Vec8013F300;

typedef struct {
    s32 unk00;
    s32 unk04;
} Struct8013F300;

typedef struct {
    u8 b[8];
} Blk8;

typedef struct Thing {
    u8 pad0[0x14]; // 0x00
    s32 boneMats;                       // 0x14 MATRIX * (Zako.boneMats offset)
    u8 pad18[0x0C]; // 0x18
    u8 pos[0x3C];                       // 0x24 position (posX/Y/Z; the byte array runs on to 0x5F) passed to Obj_IsOffscreen_80051430
    u8 dir[0x10];                       // 0x60 facing (Zako.dir offset), the shot's normalised velocity
} Thing; // size 0x70

typedef struct Unk801402B4 {
    s16 x;                              // ZakoType28Shot.x
    s16 y;                              // ZakoType28Shot.y
    s16 z;                              // ZakoType28Shot.z
} Unk801402B4;

typedef struct ShotTarget {
    u8 pad0[0x24];
    s32 posX;                           // 0x24 position (Zako.posX offset)
    s32 posY;                           // 0x28
    s32 posZ;                           // 0x2C
    u8 pad30[0x30];
    SVECTOR dir;                        // 0x60 facing (Zako.dir offset), the shot's normalised velocity
} ShotTarget;

typedef struct {
    char pad0[0xA];
    s16 eyeX;                           // 0x0A CameraActor.eye.vx
    char pad1[2];
    s16 eyeZ;                           // 0x0E CameraActor.eye.vz
    char pad2[2];
    s16 atX;                            // 0x12 CameraActor.at.vx
    char pad3[2];
    s16 atZ;                            // 0x16 CameraActor.at.vz
} Entity;

typedef struct {
    u8 b[8];
} Bytes8;

extern Pad D_800E53E0_pad;
extern u16 D_800AE9D0_rand1;
extern u8 D_80141064_type04SmashChunks[];
extern u8 D_800B1DB0_ringTemplate3[];
extern s32 D_80141154_type04SmashPending;
extern Player D_800EC2A0_player;
extern s32 D_80141150;
extern s32 D_80141158_type01BombHit;
extern s32 D_80141160_type01StopAngle;
extern VECTOR D_80141168_type01BodyBox;
extern u8 D_800E78A5_zakoAreaDisp;
extern s32 D_8014115C_type01OrbitRadius;
extern Zako D_800E6A20_zako[];
extern s32 D_800EC2C4_playerPosX;
extern s32 D_800EC2C8_playerPosY;
extern s32 D_800EC2CC_playerPosZ;
extern u16 D_800AE9D2_rand2;
extern u8 D_80141058_type2FFlameEffect[];
extern u8 D_80140F10_type2FRingEffect[];
extern u8 D_800B1FFC_explosionDisc[];
extern u8 D_80141240_type28ShotModel[];
extern Game D_800EC410_game;
extern u8 D_800E7DC0_projVerts[];
extern ZakoType28Shot D_801411A0_type28Shots[];

extern void Obj_PlaySE_80055424(Zako *e, s32 b);
extern void Effect_SpawnChunks_80070310(SVECTOR *, u8 *);
extern void Camera_Shake_80048A20(int);
extern void Effect_Spawn_80069918(int, void *);
extern void Effect_SpawnRings_800702E4(SVECTOR *, void *, s32, s32, s32);
extern s32 Zako_AddHitSphere_8005815C(Zako *self, s32 a, s32 b, s32 c, s32 d, s32 e, s32 f);
extern s32 Zako_AddGrabHitSphere_80058344(Zako *, SVECTOR *, s16);
extern s32 Zako_PopHitResult_8005830C(Zako *, s32);
extern s16 Zako_IsNearPathPoint_8005848C(Zako *, u16 *, s32, s32);
extern void memset(void *, s32, s32);
extern void Sound_PlaySE_800878D0(s32);
extern s32 Math_AngleXZ_80046360(s32, s32);
extern s32 rcos(s32);
extern s32 rsin(s32);
extern void Zako_ShakeCamera_800553EC(Zako *, s32, s32, s32);
extern s32 Zako_SeesPlayer_800567D8(Zako *, s32, s32, s32);
extern s32 Zako_PlayerBehind_80056734(s32, s32, s32, s32);
extern void Zako_FollowPath_800585F0(Zako *, s32, s32, s32);
extern void Obj_ApplyVelocity_80055510(Zako *);
extern void Obj_TurnToward_8005687C(Zako *, s32, s32, s32, s32);
extern s32 Obj_Countdown_800558AC(Zako *, s32);
extern void Zako_NextPathPoint_800584E8(Zako *, s32, s32);
extern s32 Zako_AllocAttachPoint_80057160(Zako *, s32, s32);
extern void Zako_WarpToPathPoint_80058658(Zako *, s32);
extern void Zako_FacePathPoint_8005868C(Zako *, s32);
extern void Zako_EmptyStub_80058154(Zako *, s32);
extern void Zako_SpawnEffect_80057524(Zako *, s32, s32, s32, s32);
extern void Zako_DebugDrawBox_800590EC(Struct80141168 *, s16, s16);
extern void Zako_AddHitSphereNear_80058240(Zako *, s32, s32, s32, s32, s32, s32);
extern s32 Zako_AnimPhaseWave_80056030(Zako *, s32, s32, s32);
extern void Zako_OrbitPoint_80056258(Zako *, s32, s32, s32, s32);
extern void Zako_PlaceRandomAroundHome_80056D00(Zako *, s32);
extern void Collision_Set_80071EA4(s32, UnkStruct *, Zako *);
extern void Zako_SpawnType_80056BE4(s32, void *, s32);
extern s16 Zako_GetGroundY_80056C78(Zako *, s32, s32, s32);
extern void Zako_Kill_80051EB8(Zako *, s32);
extern int Collision_GetShape_800721D0(int);
extern void Zako_ApplyKnockback_8005242C(Zako *, int);
extern void Effect_DrawGlow_8006AC50(Vec3s *, s32, s32);
extern s32 Math_Sqrt_800465A4(s32);
extern void Zako_SetMoveDir_80055544(Zako *, s16 *, s32, s32);
extern s32 Player_WithinXZ_80057114(s16 a, s16 b, s16 c);
extern s32 VectorNormalSS(SVECTOR *, SVECTOR *);
extern s32 Zako_MoveToPoint_80055738(Zako *, s32, s32, s32, s32);
extern void Zako_SetStateAnim_80056E70(Zako *, s32, s32);
extern void Effect_SpawnFrom_8006974C(s32, SVECTOR *, void *, s32);
extern void Zako_SetTypeModel_80052058(u8 *a, s32 b);
extern void Zako_GetAnimTable_800520C8(u8 *a, s32 b);
extern s32 Obj_IsOffscreen_80051430(void *, s32, s32);
extern void Matrix_FromDir_8001486C(void *, s32);
extern void ScaleMatrix(s32, s32 *);
extern void Model_PoseBones_800157A0(Thing *, s32);
extern void Model_ProjectVerts_80016A80(Thing *);
extern void Model_DrawEnvOrLit_80016EDC(void *, void *, Thing *);
extern void Zako_AddFrameHook_800575A8(void *arg0);
extern s16 Ground_GetHeight_80043420(s16, s16, s16);
extern void Zako_SpawnHitEffect_800573C0(Zako *, int, int, int);
extern void Zako_TakeHit_80052600(Zako *);
extern void Zako_PlayHitEffect_80052884(Zako *);
extern void Zako_DisableCollision_80051E54(Zako *);
extern void Zako_TurnToPlayer_8005698C(Zako *);
extern void Shadow_Draw_8001F624(s32 *, s16, s16, s32);
extern s32 Zako_IsPlayerOutOfRange_8005656C(Zako *, s16, s32, s16, s32);
extern void Zako_EnableCollision_80051DEC(Zako *);
extern void Camera_GetAimPoint_8004B914(Entity *, s32, SVECTOR *);
extern s32 SquareRoot0(s32);
extern void Camera_EaseAt_80047578(Entity *, s32, s32, s32);
extern void Camera_EaseEye_80047484(Entity *, s32, s32, s32);
extern void Sound_PlaySEAt_80087AF8(s32, RoomObj *);

void ZakoAI_Type28_UpdateShots_801403C0(void);

// ---- Zako type 0x00 -------------------------------------------------------

s16 ZakoAI_Type00_IsStickShaken_8013D000(void) {
    if ((D_800E53E0_pad.rightTravel >= 0x321) || (D_800E53E0_pad.leftTravel >= 0x321)) {
        return 1;
    }

    return 0;
}

// ---- Zako type 0x04 -------------------------------------------------------

void ZakoAI_Type04_SmashEffect_8013D040(Zako *e) {
    SVECTOR pos;
    SVECTOR p2;
    s32 i;

    pos.vx = e->posX + (e->dir.vx * 5 >> 5);
    pos.vy = e->posY;
    pos.vz = e->posZ + (e->dir.vz * 5 >> 5);
    Obj_PlaySE_80055424(e, 0x4D);
    Effect_SpawnChunks_80070310(&pos, D_80141064_type04SmashChunks);
    Camera_Shake_80048A20(2);

    for (i = 0; i < 0x20; i++) {
        p2.vx = pos.vx + ((((u16)(D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1)) >> 8) - 0x80) * 4;
        p2.vy = pos.vy + ((((u16)(D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1)) >> 8) - 0x80) * 4;
        p2.vz = pos.vz + ((((u16)(D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1)) >> 8) - 0x80) * 4;
        Effect_Spawn_80069918(6, &p2);
    }

    Effect_Spawn_80069918(0x113, &pos);
    Effect_SpawnRings_800702E4(&pos, (void *)D_800B1DB0_ringTemplate3, 2, 0, (s32)&e->dir.vx);
}

// Empty. ZakoAI_Type04_Update_8013DA44 calls it every frame.
void ZakoAI_Type04_Nop_8013D1B0(void) {

}

void ZakoAI_Type04_AddHitSphere_8013D1B8(Zako *z) {
    Unk74 *att;

    att = (Unk74 *)z->attach0;
    z->hit[0] = Zako_AddHitSphere_8005815C(z, 0x12C, att->x, att->y, att->z, 1, 0x202);
}

void ZakoAI_Type04_AddHitSphereLowered_8013D208(Zako *z, s16 radius) {
    SVECTOR pos;
    SVECTOR *att;

    att = (SVECTOR *)z->attach1;
    pos.vx = att->vx;
    pos.vy = att->vy + 0x64;
    pos.vz = att->vz;
    z->hit[0] = Zako_AddGrabHitSphere_80058344(z, &pos, radius);
}

void ZakoAI_Type04_HandleHits_8013D260(Zako *z) {
    SVECTOR fxPos;
    SVECTOR pos;
    s32 hit;

    hit = Zako_PopHitResult_8005830C(z, 0);
    switch (hit) {
    // Hit result 0xA: stop, take a life (SE 0x4E at 0) and play the smash (anim 6, chunks,
    // Camera_Shake(2)). At life 0 ZakoAI_Type04_Update sets status 1, and MonkeyAct_InPlace_8003DC9C tests
    // Zako_GetStatusBySpawn == 1.
    case 0xA:
        z->velZ = 0;
        z->velY = 0;
        z->velX = 0;

        if (z->life != 0) {
            z->life--;
            if (z->life == 0) {
                Obj_PlaySE_80055424(z, 0x4E);
            }
        }

        z->state = 5;
        z->anim = 6;
        z->animFrame = ((SubD *)z->animTable)->anim6Start;
        ZakoAI_Type04_SmashEffect_8013D040(z);
        D_80141154_type04SmashPending = 1;
        break;
    case 6:
        if (Zako_IsNearPathPoint_8005848C(z, (u16 *)&z->posX, 0x2BC, z->pathIdx) != 0) {
            z->state = 5;
            z->anim = 5;
            z->animFrame = ((SubD *)z->animTable)->anim5Start;
            D_80141154_type04SmashPending = 1;
            ZakoAI_Type04_SmashEffect_8013D040(z);
        } else if (z->state == 3) {
            z->state = 8;
            z->anim = 7;
            z->animFrame = ((SubD *)z->animTable)->anim7Start;
            ZakoAI_Type04_AddHitSphereLowered_8013D208(z, 0x78);
            memset(&pos, 0, 8);
            pos.vx = z->posX + (s16) z->dir.vx / 6;
            pos.vy = z->posY - 0x100;
            pos.vz = z->posZ + (s16) z->dir.vz / 6;
            fxPos = pos;
            Effect_Spawn_80069918(0x114, &fxPos);
            Sound_PlaySE_800878D0(0x5F);
        }
        break;
    default:
        if (z->state == 3) {
            ZakoAI_Type04_AddHitSphereLowered_8013D208(z, 0x78);
        } else {
            ZakoAI_Type04_AddHitSphere_8013D1B8(z);
        }
        break;
    }
}

void ZakoAI_Type04_AttackHit_8013D468(Zako *z) {
    s32 angle;
    u16 base;

    base = z->animTable[z->anim * 2];
    if ((s32) z->animFrame < (s32) (base + 0x2C)) {
        ZakoAI_Type04_AddHitSphereLowered_8013D208(z, 300);
        return;
    }

    if (z->animFrame == base + 0x2D) {
        angle = Math_AngleXZ_80046360(z->dir.vx, z->dir.vz);
        angle = (angle + 0x1638) % 4096;
        Zako_AddHitSphere_8005815C(z, 300,
                      (s16) (D_800EC2A0_player.posX - ((rcos(angle) * 100) >> 12)),
                      (s16) (D_800EC2A0_player.posY + 100),
                      (s16) (D_800EC2A0_player.posZ - ((rsin(angle) * 100) >> 12)),
                      0, 0x100);
    }
}

void ZakoAI_Type04_StepSounds_8013D5A4(Zako *z) {
    u16 *entry;
    s32 diff;

    if (z->anim < 2) {
        ((void (*)(Zako *, s32))Zako_ShakeCamera_800553EC)(z, 0);
        entry = (u16 *)((s32)z->anim * 4 + (s32)z->animTable);
        diff = z->animFrame - entry[0];
        if (diff == 5) {
            Obj_PlaySE_80055424(z, 0xAC);
        } else if (diff == ((s32)(entry[1] - entry[0]) / 2) + 5) {
            Obj_PlaySE_80055424(z, 0xAD);
        }
    }
}

s32 ZakoAI_Type04_CheckSight_8013D648(s32 z, s16 radius, s32 checkBehind) {
    s32 sight;

    sight = Zako_SeesPlayer_800567D8((Zako *)z, 0x5A, 0xB50, radius);

    if (checkBehind != 0) {
        sight |= Zako_PlayerBehind_80056734(z, 0x5A, 0xB50, radius) * 2;
    }

    return sight;
}

s16 ZakoAI_Type04_ChasePath_8013D6C4(Zako *z, s16 speed, s16 range, s8 use3D) {
    Zako_FollowPath_800585F0(z, speed, 0, use3D);
    Obj_ApplyVelocity_80055510(z);
    return Zako_IsNearPathPoint_8005848C(z, (u16 *)((u8 *)&z->posX), (s32)range, (s32)z->pathIdx);
}

void ZakoAI_Type04_TurnToPathPoint_8013D730(Zako *z, s32 away) {
    Node *node;

    node = &((Node *)z->path)[z->pathIdx];

    if (away != 0) {
        Obj_TurnToward_8005687C(z, (s16)(z->posX - node->x), (s16)(z->posZ - node->z), 0, z->turnSpeed);
    } else {
        Obj_TurnToward_8005687C(z, (s16)(node->x - z->posX), (s16)(node->z - z->posZ), 0, z->turnSpeed);
    }
}

// z and the away flag pass through a0/a1; with away != 0 TurnToPathPoint turns AWAY from the point
void ZakoAI_Type04_FacePathPoint_8013D7B4(void) {
    ((int (*)())ZakoAI_Type04_TurnToPathPoint_8013D730)();
}

void ZakoAI_Type04_StartAlert_8013D7D4(Zako *z) {
    z->state = 2;
    z->anim = 2;
    z->animFrame = ((SubB *)z->animTable)->anim2Start;
    Obj_PlaySE_80055424(z, 0xAE);
}

void ZakoAI_Type04_StartBrake_8013D80C(Zako *p) {
    s32 n;
    s32 temp;
    s32 v94;

    n = 1;
    p->state = 4;
    p->anim = 8;
    temp = ((Sub *)p->animTable)->anim8Start;
    v94 = p->velX / 2;
    p->velX = v94;
    p->velZ = p->velZ / 2;
    p->animFrame = temp;
    Zako_ShakeCamera_800553EC(p, n, v94, temp);
    Obj_PlaySE_80055424(p, 0x98);
    Obj_PlaySE_80055424(p, 0xB4);
    Obj_Countdown_800558AC(p, 0x1F);
}

void ZakoAI_Type04_LookForSpike_8013D8AC(Zako *z) {
    s32 sight;
    u32 flags;
    s32 frame;

    sight = ZakoAI_Type04_CheckSight_8013D648((s32)z, 0x600, 1);
    if (sight & 1) {
        ZakoAI_Type04_StartAlert_8013D7D4(z);
        ((void (*)(Zako *, s32))ZakoAI_Type04_FacePathPoint_8013D7B4)(z, 0);
        return;
    }

    if (sight & 2) {
        z->state = 6;
        z->anim = 4;
        flags = z->flags.w;
        frame = ((SubD8AC *)z->animTable)->anim4Start;
        z->flags.w = (flags & ~0x40) | ((((flags >> 6) & 1) ^ 1) << 6);
        z->animFrame = frame;
        Zako_NextPathPoint_800584E8(z, 0, frame);
        ((void (*)(Zako *, s32))ZakoAI_Type04_FacePathPoint_8013D7B4)(z, 1);
    }
}

void ZakoAI_Type04_Init_8013D95C(Zako *obj) {
    obj->turnSpeed = 0x2D;
    obj->collFlags = -0x4000;
    obj->height = 0x3E8;
    obj->shadowSize = 300;
    obj->life = 4;
    obj->radius = 300;
    obj->attack = 0;
    obj->flags.w &= ~0x1000;
    obj->flags.w &= ~0x8000;
    obj->unk8F = 0;
    obj->pathIdx = 0;
    obj->flags.w &= ~0x40;
    D_80141154_type04SmashPending = 0;
    obj->flags.w |= 0x2200;
    obj->attach0 = Zako_AllocAttachPoint_80057160(obj, 0xD, -1);
    obj->attach1 = Zako_AllocAttachPoint_80057160(obj, 6, 0x3E);
    Zako_WarpToPathPoint_80058658(obj, 0);
    Zako_FacePathPoint_8005868C(obj, 1);
    D_80141150 = 0;
    obj->anim = 0;
    obj->animFrame = *obj->animTable;
}

// A path walker (life 4) that charges Spike on sight. The help text says the T-Rex "won't be hurt by your
// weapons" (PAL .bin 0x2AB55B), and here only hit result 0xA takes a life (ZakoAI_Type04_HandleHits_8013D260).
// This type is the T-Rex: seen in PCSX-Redux in room 0x04, where it charges and rams its head into the rock step,
// and HandleHits plays the smash (in-game tests round 4, 2026-10-09-ingame-tests-round4/S3-verdicts.tsv). The room data agrees: the
// T-Rex letter (message 37) is room 0x04's MessageObj and room 0x04's .ZED places only type 0x04 plus three type 0x2F.
// At life 0 it sets status 1.
void ZakoAI_Type04_Update_8013DA44(Zako *obj) {
    s32 t;
    s32 t2;

    if (!((obj->flags.w >> 3) & 1)) {
        ZakoAI_Type04_Init_8013D95C(obj);
        obj->flags.w |= 8;
    }

    Zako_EmptyStub_80058154(obj, obj->radius);

    if (obj->monkeySignal == 4) {
        obj->life = 0;
        obj->monkeySignal = 0;
    }

    obj->turnSpeed = 0x2D;
    ZakoAI_Type04_StepSounds_8013D5A4(obj);
    ((void (*)(Zako *))ZakoAI_Type04_Nop_8013D1B0)(obj);

    switch (obj->state) {
    case 1:
        Zako_FollowPath_800585F0(obj, 0x14, 0, 1);
        Obj_ApplyVelocity_80055510(obj);

        if (Obj_Countdown_800558AC(obj, -1) == 0) {
            ZakoAI_Type04_LookForSpike_8013D8AC(obj);
        }
        break;
    case 6:
        if (obj->animFrame >= ((Entry *)obj->animTable)[obj->anim].end) {
            t = -obj->dir.vx;
            t2 = -obj->dir.vz;
            obj->dir.vx = t;
            obj->dir.vz = t2;
            obj->heading = (obj->heading + 0x800) % 0x1000;
            ZakoAI_Type04_StartAlert_8013D7D4(obj);
        }
        break;
    case 2:
        if (obj->animFrame >= ((Entry *)obj->animTable)[obj->anim].end) {
            obj->state = 3;
            obj->anim = 1;
            obj->animFrame = ((Entry *)obj->animTable)[1].start;
        }
        break;
    case 3:
        if (ZakoAI_Type04_ChasePath_8013D6C4(obj, 0x3E, 0x12C, 0) != 0 || ZakoAI_Type04_CheckSight_8013D648((s32)obj, 0xA00, 0) == 0) {
            ZakoAI_Type04_StartBrake_8013D80C(obj);
        } else {
            ZakoAI_Type04_HandleHits_8013D260(obj);
        }
        break;
    case 4:
        ZakoAI_Type04_HandleHits_8013D260(obj);
        Obj_ApplyVelocity_80055510(obj);
        Zako_SpawnEffect_80057524(obj, 6, 0, 0, 0);

        if (obj->anim == 8 && obj->animFrame == ((Entry *)obj->animTable)[obj->anim].end) {
            obj->anim = 3;
            obj->animFrame = ((Entry *)obj->animTable)[3].start;
        }

        if (obj->countdown == 0 || --obj->countdown == 0 || Zako_IsNearPathPoint_8005848C(obj, (u16 *)&obj->posX, 0x32, obj->pathIdx) != 0) {
            obj->state = 5;
            obj->velZ = 0;
            obj->velY = 0;
            obj->velX = 0;
            obj->anim = 9;
            obj->animFrame = ((Entry *)obj->animTable)[9].start;
        }
        break;
    case 5:
        if (obj->anim == 9) {
            ZakoAI_Type04_HandleHits_8013D260(obj);
        }

        if (obj->animFrame >= ((Entry *)obj->animTable)[obj->anim].end) {
            obj->state = 1;
            obj->anim = 0;
            obj->animFrame = ((Entry *)obj->animTable)[0].start;

            if (D_80141154_type04SmashPending != 0) {
                D_80141154_type04SmashPending = 0;
                Obj_Countdown_800558AC(obj, 0x5A);
            }
        }
        break;
    case 8:
        ZakoAI_Type04_AttackHit_8013D468(obj);

        if (obj->animFrame >= ((Entry *)obj->animTable)[obj->anim].end) {
            obj->state = 1;
            obj->anim = 0;
            obj->animFrame = ((Entry *)obj->animTable)[0].start;
        }
        break;
    }

    if (obj->life == 0) {
        obj->status = 1;
    }
}

// ---- Zako type 0x01 -------------------------------------------------------

void ZakoAI_Type01_TakeBombHit_8013DDF8(Zako *z) {
    Unk88 *anims;
    s32 life;
    u8 left;

    if ((D_80141158_type01BombHit != 0) && (z->state != 2)) {
        anims = (Unk88 *)z->animTable;
        life = z->life;
        z->state = 2;
        z->anim = 2;
        z->animFrame = anims->anim2Start;
        z->status = 2;

        if (life != 0) {
            left = life - 1;
            z->life = left;

            if (left == 0) {
                D_80141160_type01StopAngle = (z->orbitAngle + 0x800) % 0x1000;
                Obj_PlaySE_80055424(z, 0x4E);
            }
        }
    }

    D_80141158_type01BombHit = 0;
}

void ZakoAI_Type01_PlaceBodyBox_8013DE98(Zako *z) {
    ((Struct80141168 *)&D_80141168_type01BodyBox)->x = z->posX + ((z->dir.vx * 115) >> 10);
    ((Struct80141168 *)&D_80141168_type01BodyBox)->y = z->posY - 0x104;
    ((Struct80141168 *)&D_80141168_type01BodyBox)->z = z->posZ + ((z->dir.vz * 115) >> 10);

    if (D_800E78A5_zakoAreaDisp >= 2) {
        Zako_DebugDrawBox_800590EC(((Struct80141168 *)&D_80141168_type01BodyBox), ((Struct80141168 *)&D_80141168_type01BodyBox)->radius, ((Struct80141168 *)&D_80141168_type01BodyBox)->height);
    }
}

void ZakoAI_Type01_LocalToWorld_8013DF3C(Actor *actor, SVECTOR *vector)
{
    int rxVz = (actor->rotation.vx * vector->vz) >> 12;
    int rzVz = (actor->rotation.vz * vector->vz) >> 12;
    int rzVx = (actor->rotation.vz * vector->vx) >> 12;
    int rxVx = (actor->rotation.vx * vector->vx) >> 12;

    vector->vx = actor->x + rxVz - rzVx;
    vector->vy = actor->y + vector->vy;
    vector->vz = actor->z + rzVz + rxVx;
}

void ZakoAI_Type01_SpawnPuffAt_8013DFC4(s32 z, s32 step, s16 offX, s32 offZ) {
    Vec3s pos;
    s32 temp;

    temp = step * 20;
    pos.x = offX;
    pos.y = temp - 0x32;
    pos.z = offZ - temp;
    ZakoAI_Type01_LocalToWorld_8013DF3C((Actor *)z, (SVECTOR *)&pos);
    Effect_Spawn_80069918(5, &pos);
}

void ZakoAI_Type01_StepPuff_8013E010(Zako *z) {
    u8 mode;
    s32 diff;
    u32 step;

    mode = z->anim;
    diff = z->animFrame - z->animTable[mode * 2];

    switch (mode) {
    case 1:
        step = diff - 4;
        if (step < 5U) {
            ZakoAI_Type01_SpawnPuffAt_8013DFC4((s32)z, step, 0xBE, -0x6E);
            ZakoAI_Type01_SpawnPuffAt_8013DFC4((s32)z, step, -0xBE, 0xE6);
        } else {
            step = diff - 0x11;
            if (step < 5U) {
                ZakoAI_Type01_SpawnPuffAt_8013DFC4((s32)z, step, -0xBE, -0x6E);
                ZakoAI_Type01_SpawnPuffAt_8013DFC4((s32)z, step, 0xBE, 0xE6);
            }
        }
        break;
    case 2:
        step = diff - 0x46;
        if (step < 5U) {
            ZakoAI_Type01_SpawnPuffAt_8013DFC4((s32)z, step, -0xBE, 0xE6);
            ZakoAI_Type01_SpawnPuffAt_8013DFC4((s32)z, step, 0xBE, 0xE6);
        }
        break;
    case 4:
        ZakoAI_Type01_SpawnPuffAt_8013DFC4((s32)z, 0, -0xBE, 0xE6);
        ZakoAI_Type01_SpawnPuffAt_8013DFC4((s32)z, 0, 0xBE, 0xE6);
        ZakoAI_Type01_SpawnPuffAt_8013DFC4((s32)z, 0, -0xBE, -0x6E);
        ZakoAI_Type01_SpawnPuffAt_8013DFC4((s32)z, 0, 0xBE, -0x6E);
        break;
    }
}

void ZakoAI_Type01_PlayStepSE_8013E174(Zako *z, s32 arg1, s32 arg2) {
    s32 frame;

    frame = z->animFrame - ((Type01PlayStepSENode *)z->animTable)[z->anim].start;
    if (frame == arg1) {
        arg1 = 0xAC;
    } else if (frame == arg2) {
        arg1 = 0xAD;
    } else {
        return;
    }

    Obj_PlaySE_80055424(z, arg1);
}

void ZakoAI_Type01_StepSounds_8013E1C4(Zako *z) {
    switch (z->anim) {
    case 0:
        ZakoAI_Type01_PlayStepSE_8013E174(z, 0x10, 0x2E);
        break;
    case 1:
        ZakoAI_Type01_PlayStepSE_8013E174(z, 5, 0x12);
        break;
    }
}

void ZakoAI_Type01_AddBodyHitSphere_8013E214(Zako *z) {
    if (Zako_PopHitResult_8005830C(z, 0) == 6) {
        z->countdown = 0;
        return;
    }

    z->hit[0] = ((s32 (*)(Zako *, s32, s32, s32, s32, s32, s32))Zako_AddHitSphereNear_80058240)(z, 0x12C, (s16) D_80141168_type01BodyBox.vx, (s16) D_80141168_type01BodyBox.vy, (s16) D_80141168_type01BodyBox.vz, 1, 0x203);
}

void ZakoAI_Type01_Orbit_8013E284(Zako *z) {
    s32 phase;
    phase = (s16) Zako_AnimPhaseWave_80056030(z, 5, 2, 6);
    Zako_OrbitPoint_80056258(z, z->homeX, z->homeZ, D_8014115C_type01OrbitRadius, phase);
}

void ZakoAI_Type01_CheckRiderCaught_8013E2D8(Zako *z) {
    if (z->monkeySignal == 4) {
        z->state = 5;
        z->anim = 5;
        z->animFrame = z->animTable[10];
        z->life = 0;
        z->monkeySignal = 0;
        ZakoAI_Type01_Orbit_8013E284(z);
    }
}

void ZakoAI_Type01_Init_8013E320(Zako *z) {
    z->shadowSize = 0x12C;
    z->radius = 0x12C;
    z->height = 0x258;
    z->collFlags = -0x4000;
    z->turnSpeed = 0x16;
    z->life = 3;
    D_80141158_type01BombHit = 0;
    z->attack = 0;
    z->flags.w = (z->flags.w & ~0x1000) | 0x200;
    Zako_PlaceRandomAroundHome_80056D00(z, z->areaRadius);
    D_8014115C_type01OrbitRadius = 0x3E8;
    z->unkA8 = 0;
    ((UnkStruct *)&D_80141168_type01BodyBox)->radius = 0xA0;
    ((UnkStruct *)&D_80141168_type01BodyBox)->height = 0x118;
    ((UnkStruct *)&D_80141168_type01BodyBox)->unk24 = 1;
    ((UnkStruct *)&D_80141168_type01BodyBox)->flags = -0x7EFD;
    ZakoAI_Type01_PlaceBodyBox_8013DE98(z);
    Collision_Set_80071EA4(5, ((UnkStruct *)&D_80141168_type01BodyBox), z);
    z->anim = 0;
    z->animFrame = *z->animTable;
    Zako_SpawnType_80056BE4(0x30, &z->posX, z->slot);
}

// Type 0x01 orbits its home and carries a Collision_Set(5) body box. It spawns a type 0x30 rider, and the rider throws type 0x4F bombs. A bomb that Spike knocks back into the box (contact 5) damages it (life 3).
// The game's help text says to hit the bombs back at "that Triceratops" to knock the monkey off his back
// (PAL .bin 0x2C24D5 / 0x2C24F4). This type is that Triceratops: seen in PCSX-Redux in room 0x05, where a poked bomb hit
// makes it rear (in-game tests round 4, 2026-10-09-ingame-tests-round4/S3-verdicts.tsv). The room data agrees: the letter (message 77)
// is room 0x05's MessageObj and room 0x05's .ZED places exactly types 0x01, 0x30 and three 0x4F.
// Type 0x30 is a helmeted monkey riding this Triceratops, but a zako, not the catchable monkey: in room 0x05 the
// Monkey slot does not move with the Triceratops (seen in PCSX-Redux, in-game tests round 14).
void ZakoAI_Type01_Update_8013E40C(Zako *obj) {
    u16 t;

    if (!((obj->flags.w >> 3) & 1)) {
        ZakoAI_Type01_Init_8013E320(obj);
        obj->flags.w |= 8;
    }

    Zako_EmptyStub_80058154(obj, obj->radius);
    ZakoAI_Type01_CheckRiderCaught_8013E2D8(obj);
    ZakoAI_Type01_StepSounds_8013E1C4(obj);
    ZakoAI_Type01_StepPuff_8013E010(obj);
    ZakoAI_Type01_TakeBombHit_8013DDF8(obj);

    if (obj->life == 0) {
        obj->status = 1;
    }

    switch (obj->state) {
    case 1:
        ZakoAI_Type01_Orbit_8013E284(obj);

        if (obj->life == 0 && ABS(obj->orbitAngle - D_80141160_type01StopAngle) < 5) {
            obj->state = 5;
        }
        break;
    case 2:
        if (obj->animFrame == ((Entry *)obj->animTable)[obj->anim].start + 0x1E) {
            Obj_PlaySE_80055424(obj, 0xAF);
        }

        if (obj->animFrame >= ((Entry *)obj->animTable)[obj->anim].end) {
            obj->state = 3;
            obj->anim = 1;
            obj->animFrame = ((Entry *)obj->animTable)[1].start;
            Obj_Countdown_800558AC(obj, 0xB4);
        }
        break;
    case 3:
        Zako_OrbitPoint_80056258(obj, obj->homeX, obj->homeZ, D_8014115C_type01OrbitRadius, 7);
        ZakoAI_Type01_AddBodyHitSphere_8013E214(obj);

        if (Obj_Countdown_800558AC(obj, -1) == 0 && obj->animFrame >= ((Entry *)obj->animTable)[obj->anim].end) {
            obj->state = 4;
            obj->anim = 4;
            obj->animFrame = ((Entry *)obj->animTable)[4].start;
            obj->unkA8 = 0x38;
        }
        break;
    case 4:
        if (obj->unkA8 != 0) {
            obj->unkA8--;
        }

        Zako_OrbitPoint_80056258(obj, obj->homeX, obj->homeZ, D_8014115C_type01OrbitRadius, obj->unkA8 >> 3);

        if (obj->animFrame >= ((Entry *)obj->animTable)[obj->anim].end) {
            obj->state = 1;
            obj->anim = 0;
            obj->animFrame = ((Entry *)obj->animTable)[0].start;
        }
        break;
    case 5:
        switch (obj->anim) {
        case 0:
            ZakoAI_Type01_Orbit_8013E284(obj);
            break;
        case 7:
            if (obj->animFrame == ((Entry *)obj->animTable)[7].start + 0xA) {
                Obj_PlaySE_80055424(obj, 0xAF);
            }
            break;
        }

        if (obj->animFrame >= ((Entry *)obj->animTable)[obj->anim].end) {
            switch (obj->anim) {
            case 0:
                obj->anim = 6;
                obj->animFrame = ((Entry *)obj->animTable)[6].start;
                break;
            case 6:
                obj->anim = 5;
                obj->animFrame = ((Entry *)obj->animTable)[5].start;
                break;
            default:
                t = D_800AE9D0_rand1 * 5 + 1;
                D_800AE9D0_rand1 = t;

                if ((u16)((t >> 8) % 10U) < 4) {
                    obj->anim = 7;
                    obj->animFrame = ((Entry *)obj->animTable)[7].start;
                } else {
                    obj->anim = 5;
                    obj->animFrame = ((Entry *)obj->animTable)[5].start;
                }
                break;
            }
        }
        break;
    }

    ZakoAI_Type01_PlaceBodyBox_8013DE98(obj);
}

// ---- Zako type 0x4F -------------------------------------------------------

void ZakoAI_Type4F_SpawnFuseSpark_8013E7D8(Zako *z) {
    Vec3s pos;

    if (z->size != 0) {
        pos.x = z->posX;
        pos.y = z->posY - 0xAA;
        pos.z = z->posZ;
        Effect_Spawn_80069918(0x10B, &pos);
    }
}

void ZakoAI_Type4F_Bounce_8013E82C(Zako *z) {
    s16 groundY;

    groundY = Zako_GetGroundY_80056C78(z, 0, 0, 0);
    z->velY += 7;
    Obj_ApplyVelocity_80055510(z);

    if (groundY < z->posY) {
        z->posY = groundY;

        if (z->unk8F == 2) {
            z->state = 2;
            z->velY = 0;
            Obj_Countdown_800558AC(z, 0x28);
        } else {
            z->velY = -z->velY / 3;
            z->unk8F++;
            z->velX = z->velX / 2;
            z->velZ = z->velZ / 2;
            Obj_PlaySE_80055424(z, 0x51);
        }
    }
}

void ZakoAI_Type4F_PlaceAtThrower_8013E934(Zako *z, Zako *thrower) {
    SVECTOR *hand = (SVECTOR *)thrower->attach0;
    z->posX = hand->vx - (-(thrower->dir.vz * 40) >> 12);
    z->posY = hand->vy;
    z->posZ = hand->vz + (-(thrower->dir.vx * 40) >> 12);
}

void ZakoAI_Type4F_Explode_8013E994(Zako *z) {
    s16 pos[3];

    pos[0] = z->posX;
    pos[1] = z->posY;
    pos[2] = z->posZ;
    Effect_Spawn_80069918(0x102, pos);
    Zako_Kill_80051EB8(z, 0);
    z->kbMode = 0;
    z->flags.w = z->flags.w & 0xFFEFFFFF;
    Obj_PlaySE_80055424(z, 0x6E);
    Zako_AddHitSphereNear_80058240(z, 0x12C, (s16)z->posX, (s16)z->posY, (s16)z->posZ, 0x201, 0x202);
}

void ZakoAI_Type4F_CheckHitMount_8013EA38(Zako *z) {
    if ((z->contact >> 0x1C) == 5) {
        D_80141158_type01BombHit = 1;
        ((void (*)(void))ZakoAI_Type4F_Explode_8013E994)();
        return;
    }

    if (z->state == 1) {
        z->state = 2;
    }
}

void ZakoAI_Type4F_Init_8013EA8C(Zako *z) {
    Zako *thrower;

    z->shadowSize = 0x64;
    z->attack = 0x800;
    z->collFlags = 0xC101;
    z->kbForce = 4;
    z->kbIndex = 2;
    z->radius = 0x50;
    z->height = 0xC8;
    z->life = 0xA;
    z->unk8F = 0;
    z->flags.w &= ~0x1000;
    thrower = &D_800E6A20_zako[z->parent];
    z->flags.w |= 0x200000;
    ZakoAI_Type4F_PlaceAtThrower_8013E934(z, thrower);
    z->dir = thrower->dir;
    z->size = 0;
    Obj_Countdown_800558AC(z, 0x23);
    z->state = 1;
    z->anim = 0;
    z->animFrame = *z->animTable;
}

void ZakoAI_Type4F_KnockBack_8013EB8C(Zako *z) {
    if ((z->contact >> 0x1C) == 0xB) {
        Zako_ApplyKnockback_8005242C(z, Collision_GetShape_800721D0(*(u16 *)&z->contact & 0xFFF));
        Sound_PlaySE_800878D0(0x5F);
        Sound_PlaySE_800878D0(0x15);
    }
}

s32 ZakoAI_Type4F_KillUnlessMountState1_8013EBE8(s32 z, Zako *thrower) {
    Zako *p;

    p = &D_800E6A20_zako[thrower->parent];
    if (p->state == 1 && p->life != 0) {
        return 0;
    }

    Zako_Kill_80051EB8((Zako *)z, 0);
    return 1;
}

// The bomb the type 0x30 rider throws; Spike can knock it back (contact kind 0xB) into the type 0x01 mount's body box
// (contact kind 5). The help text (PAL .bin 0x2C24D5) says to hit the bombs back at the Triceratops; type 0x01 is that
// Triceratops: seen in PCSX-Redux in room 0x05, with this bomb as a black round bomb with a lit fuse that explodes
// (in-game tests round 4, 2026-10-09-ingame-tests-round4/S3-verdicts.tsv; room 0x05's .ZED is 01 30 4F 4F 4F).
void ZakoAI_Type4F_Update_8013EC54(Zako *z) {
    Zako *thrower;
    s16 ang;
    s32 rem;
    u8 count;

    thrower = &D_800E6A20_zako[z->parent];

    if (!((z->flags.w >> 3) & 1)) {
        ZakoAI_Type4F_Init_8013EA8C(z);
        z->flags.w |= 8;
    }

    Zako_EmptyStub_80058154(z, z->radius);

    if (z->kbMode != 0) {
        ZakoAI_Type4F_CheckHitMount_8013EA38(z);
        z->hitFlash = 0;
        return;
    }

    if ((z->flags.w >> 20) & 1) {
        z->flags.w &= 0xFFEFFFFF;
        ZakoAI_Type4F_Explode_8013E994(z);
    }

    ZakoAI_Type4F_SpawnFuseSpark_8013E7D8(z);
    ZakoAI_Type4F_KnockBack_8013EB8C(z);

    switch (z->state) {
    case 2:
        if (Obj_Countdown_800558AC(z, -1) == 0) {
            ZakoAI_Type4F_Explode_8013E994(z);
        }
        break;
    case 1:
        if (ZakoAI_Type4F_KillUnlessMountState1_8013EBE8((s32)z, thrower) == 0) {
            if (z->countdown != 0) {
                ZakoAI_Type4F_PlaceAtThrower_8013E934(z, thrower);
                count = z->countdown - 1;
                z->countdown = count;

                if (count == 0x1B) {
                    z->size = 0xA;
                }

                if (z->countdown == 0) {
                    ang = thrower->heading;
                    rem = (ang + 0x14A) % 0x1000;
                    z->velX = (s16)((u32)(rcos(rem) * 5) >> 9);
                    z->velZ = (s16)((u32)(rsin(rem) * 5) >> 9);
                    z->velY = -0x38;
                }
            } else {
                ZakoAI_Type4F_Bounce_8013E82C(z);
            }
        }
        break;
    }
}

// ---- Zako type 0x30 -------------------------------------------------------

void ZakoAI_Type30_DrawLampGlow_8013EE34(Zako *z) {
    Vec3s pos;
    Vec3s *att;

    att = (Vec3s *)z->attach1;
    pos.x = att->x;
    pos.y = att->y + 0xDC;
    pos.z = att->z;
    Effect_DrawGlow_8006AC50(&pos, 2, 0);
}

void ZakoAI_Type30_CopyMountPose_8013EE80(Zako *destination, Zako *source)
{
    destination->posX = source->posX;
    destination->posY = source->posY;
    destination->posZ = source->posZ;
    destination->dir = source->dir;
    destination->heading = source->heading;
}

// The rider: copies its mount's (type 0x01, zako[parent]) pose and plays the mount's anim + 4; when it sees Spike
// (tested on the mount's animFrame 0) it spawns a type 0x4F bomb at its hand (SE 0x53); it is killed (not knocked off)
// when the mount's life reaches 0. The help text (PAL .bin 0x2C24F4) puts a monkey on the Triceratops's back; this
// rider is a zako, not that catchable monkey: in room 0x05 the Monkey slot does not move with the Triceratops
// (seen in PCSX-Redux, in-game tests round 14). Room 0x05's letter (message 77) and .ZED (types 0x01, 0x30 and
// three 0x4F) are unverified.
void ZakoAI_Type30_Update_8013EED0(Zako *e) {
    Zako *other;

    other = &D_800E6A20_zako[e->parent];

    if (!(((u32) e->flags.w >> 3) & 1)) {
        e->shadowSize = 0x32;
        e->turnSpeed = 0x5B;
        ZakoAI_Type30_CopyMountPose_8013EE80(e, other);
        e->flags.w |= 0x2000;
        e->attach0 = Zako_AllocAttachPoint_80057160(e, 0x12, -1);
        e->attach1 = Zako_AllocAttachPoint_80057160(e, 6, 0x45);
        e->state = 1;
        e->anim = 4;
        e->animFrame = ((AnimEntry *)e->animTable)[4].start;
        e->flags.w |= 8;
    }

    ZakoAI_Type30_CopyMountPose_8013EE80(e, other);
    ZakoAI_Type30_DrawLampGlow_8013EE34(e);

    if (other->life == 0) {
        Zako_Kill_80051EB8(e, 0);
    }

    switch (e->state) {
    case 1:
        if (e->anim != other->anim + 4) {
            e->anim = other->anim + 4;
            e->animFrame = ((AnimEntry *)e->animTable)[e->anim].start;
        }

        if (other->animFrame == 0) {
            if (Zako_SeesPlayer_800567D8(e, 0x5A, 0xB50, 0x600) != 0) {
                ZakoAI_Type4F_PlaceAtThrower_8013E934((Zako *)(((s32 (*)(s32, s32, s32))Zako_SpawnType_80056BE4)(0x4F, 0, e->slot)), e);
                e->state = 2;
                e->anim = 9;
                e->animFrame = ((AnimEntry *)e->animTable)[e->anim].start;
                Obj_PlaySE_80055424(e, 0x53);
            }
        }
        break;
    case 2:
        if (other->state != 1) {
            e->state = 1;
        } else if (e->animFrame >= ((AnimEntry *)e->animTable)[e->anim].end) {
            e->state = other->state;
        } else {
            break;
        }

        e->anim = other->anim + 4;
        e->animFrame = other->animFrame + ((AnimEntry *)e->animTable)[4].start;
        break;
    }
}

// ---- Zako type 0x00 -------------------------------------------------------

void ZakoAI_Type00_FlapSE_8013F100(Zako *z) {
    if (z->animFrame == ((AnimEntry *)z->animTable)[z->anim].start + 5) {
        Obj_PlaySE_80055424(z, 0xB2);
    }
}

void ZakoAI_Type00_Circle_8013F144(Zako *z) {
    s32 dx;
    s16 dy;
    s32 dist;

    z->orbitAngle = (z->orbitAngle + 0xB) % 0x1000;
    dx = (rcos(z->orbitAngle) * z->areaRadius) >> 12;
    z->velX = z->homeX + dx - z->posX;
    z->velZ = z->homeZ + ((rsin(z->orbitAngle) * z->areaRadius) >> 12) - z->posZ;
    dy = (u16)z->homeY + 0x1F4 - z->posY;
    z->velY = dy;
    dist = Math_Sqrt_800465A4(z->velX * z->velX + z->velZ * z->velZ + dy * dy);
    if (dist >= 0x15) {
        dist = 0x14;
    }

    Zako_SetMoveDir_80055544(z, &z->velX, dist, 0);
    Obj_ApplyVelocity_80055510(z);
}

void ZakoAI_Type00_CheckSwoop_8013F26C(Zako *e) {
    if ((u32) (e->state - 2) >= 2U) {
        if (Player_WithinXZ_80057114(e->homeX, e->homeZ, e->areaRadius) != 0) {
            e->state = 2;
            e->anim = 2;
            e->animFrame = e->animTable[4];
            Obj_PlaySE_80055424(e, 0xB3);
            e->scaleX = D_800EC2A0_player.posX;
            e->scaleZ = D_800EC2A0_player.posZ;
        }
    }
}

void ZakoAI_Type00_GrabPoint_8013F300(Zako *z, Vec8013F300 *out) {
    Unk74 *att;

    att = (Unk74 *)z->attach0;
    out->x = (z->posX + (att->x * 2)) / 3;
    out->y = z->posY - 0x1A4;
    out->z = (z->posZ + (att->z * 2)) / 3;
}

void ZakoAI_Type00_AddGrabHitSphere_8013F368(Zako *z) {
    Struct8013F300 pt;

    ZakoAI_Type00_GrabPoint_8013F300(z, (Vec8013F300 *)&pt);
    z->hit[0] = Zako_AddGrabHitSphere_80058344(z, (SVECTOR *)&pt, 0xC8);
}

s32 ZakoAI_Type00_IsSpikeInGrab_8013F3A4(Zako *z) {
    s16 grab[4];
    s32 dx, dy, dz;
    s32 spikeY;
    s32 ret;

    ZakoAI_Type00_GrabPoint_8013F300(z, (Vec8013F300 *)grab);
    ret = 0;
    dx = D_800EC2C4_playerPosX - grab[0];
    if (dx >= 0 ? (dx < 0x80) : ((grab[0] - D_800EC2C4_playerPosX) < 0x80)) {
        spikeY = D_800EC2C8_playerPosY + 0x1F4;
        dy = spikeY - z->posY;
        if (dy >= 0 ? (dy < 0x80) : ((z->posY - spikeY) < 0x80)) {
            dz = D_800EC2CC_playerPosZ - grab[2];
            if (dz >= 0 ? (dz < 0x80) : ((grab[2] - D_800EC2CC_playerPosZ) < 0x80)) {
                ret = 1;
            }
        }
    }

    return ret;
}

// arg1..arg3 are never read; the only caller (Update) passes z alone
void ZakoAI_Type00_Swoop_8013F484(Zako *z, s16 arg1, s16 arg2, s16 arg3) {
    s16 dir[3];
    s16 grab[3];
    s32 groundY;
    s32 targetY;
    s32 dy;

    ZakoAI_Type00_GrabPoint_8013F300(z, (Vec8013F300 *)grab);
    groundY = Zako_GetGroundY_80056C78(z, 0, 0, 0);
    targetY = groundY + 0x1F4;
    dy = (targetY - z->posY) >> 2;
    if (dy >= 0x33) {
        dy = 0x32;
    }

    z->velY = dy;
    dir[0] = z->scaleX - grab[0];
    dir[1] = 0;
    dir[2] = z->scaleZ - grab[2];
    if (dir[0] * dir[0] + dir[2] * dir[2] >= 0xE11) {
        VectorNormalSS((SVECTOR *)dir, (SVECTOR *)dir);
        z->velX = (dir[0] * 15) >> 10;
        z->velZ = (dir[2] * 15) >> 10;
    } else {
        z->velX = dir[0];
        z->velZ = dir[2];
    }

    Obj_ApplyVelocity_80055510(z);

    if (ZakoAI_Type00_IsSpikeInGrab_8013F3A4(z) != 0) {
        z->state = 4;
        z->orbitAngle = 0;
        z->flags.w |= 1;
    } else if (groundY < z->posY - 0x1B4) {
        z->state = 4;
        z->flags.w &= ~1;
    }

    ZakoAI_Type00_FlapSE_8013F100(z);
}

void ZakoAI_Type00_UpdateCarry_8013F5FC(Zako *z) {
    if (z->flags.w & 1) {
        if ((z->state == 7) && (ZakoAI_Type00_IsStickShaken_8013D000() != 0)) {
            z->state = 1;
            z->anim = 0;
            z->flags.w &= ~1;
            z->animFrame = *z->animTable;
            Obj_Countdown_800558AC(z, 0x3C);
            return;
        }

        ZakoAI_Type00_AddGrabHitSphere_8013F368(z);
    }
}

// Type 0x00 circles below home (homeY + 0x1F4; y grows down). When Spike is in range it swoops to where he stood; if he is in the grab box (flags bit 0) it rises and flies to (-0xEC2, homeY, 0x731), clearing bit 0 on arrival, and UpdateCarry keeps a grab hit sphere on it while bit 0 is set. In state 7, stick travel (rightTravel/leftTravel >= 0x321) clears bit 0 and returns it to circling.
void ZakoAI_Type00_Update_8013F694(Zako *obj) {
    u16 t;

    if (!((obj->flags.w >> 3) & 1)) {
        obj->shadowSize = 0x64;
        obj->turnSpeed = 0x16;
        t = D_800AE9D0_rand1 * 5 + 1;
        D_800AE9D0_rand1 = t;
        obj->orbitAngle = (((t >> 8) * 3 << 12) / 360) % 0x1000;
        obj->collFlags = -0x3F00;
        obj->attack = 0;
        obj->flags.w &= ~0x1000;
        obj->size = 0x1E;
        obj->flags.w |= 0x2000;
        obj->attach0 = Zako_AllocAttachPoint_80057160(obj, 0x11, 0xA1);
        obj->anim = 0;
        obj->animFrame = ((Entry *)obj->animTable)[0].start;
        obj->flags.w |= 8;
    }

    switch (obj->state) {
    case 1:
        ZakoAI_Type00_Circle_8013F144(obj);

        if (Obj_Countdown_800558AC(obj, -1) == 0) {
            ZakoAI_Type00_CheckSwoop_8013F26C(obj);
        }
        break;
    case 2:
        if (obj->animFrame >= ((Entry *)obj->animTable)[obj->anim].end) {
            obj->state = 3;
            obj->anim = 1;
            obj->animFrame = ((Entry *)obj->animTable)[1].start;
        }
        break;
    case 3:
        ((void (*)(Zako *))ZakoAI_Type00_Swoop_8013F484)(obj);
        break;
    case 4:
        ZakoAI_Type00_FlapSE_8013F100(obj);

        if (ZakoAI_Type00_IsSpikeInGrab_8013F3A4(obj) != 0) {
            obj->orbitAngle = 0;
            obj->flags.w |= 1;
        }

        if (obj->animFrame >= ((Entry *)obj->animTable)[obj->anim].end) {
            obj->state = 5;
            obj->anim = 4;
            obj->animFrame = ((Entry *)obj->animTable)[4].start;
        }
        break;
    case 5:
        obj->posY -= 0x32;
        if (obj->posY - 0x1F4 < obj->homeY - 0x334) {
            if (obj->flags.w & 1) {
                obj->state = 7;
                obj->anim = 1;
                obj->animFrame = ((Entry *)obj->animTable)[1].start;
            } else {
                obj->state = 6;
                obj->anim = 3;
                obj->animFrame = ((Entry *)obj->animTable)[3].start;
            }
        }

        ZakoAI_Type00_FlapSE_8013F100(obj);
        break;
    case 6:
        if (obj->animFrame >= ((Entry *)obj->animTable)[obj->anim].end) {
            obj->state = 1;
            obj->anim = 0;
            obj->animFrame = ((Entry *)obj->animTable)[0].start;
        }
        break;
    case 7:
        ZakoAI_Type00_FlapSE_8013F100(obj);

        if (Zako_MoveToPoint_80055738(obj, -0xEC2, obj->homeY, 0x731, 0x2C) != 0) {
            obj->state = 8;
            obj->anim = 1;
            obj->animFrame = ((Entry *)obj->animTable)[1].start;
            obj->flags.w &= ~1;
            obj->velY = 0x3E;
        } else {
            Obj_ApplyVelocity_80055510(obj);
        }
        break;
    case 8:
        obj->posY += obj->velY;
        obj->velY -= 5;

        if (obj->animFrame >= ((Entry *)obj->animTable)[obj->anim].end) {
            obj->state = 1;
            obj->anim = 0;
            obj->animFrame = ((Entry *)obj->animTable)[0].start;
        }
        break;
    }

    ZakoAI_Type00_UpdateCarry_8013F5FC(obj);
}

// ---- Zako type 0x41 -------------------------------------------------------

void ZakoAI_Type41_Update_8013FA24(Zako *obj) {
    u16 t;

    if (!((obj->flags.w >> 3) & 1)) {
        obj->collFlags = -0x3EFF;
        obj->height = 0xDC;
        obj->radius = 0x78;
        obj->shadowSize = 0x96;
        obj->attack = 0;
        obj->anim = 0;
        obj->flags.w &= ~1;
        obj->size = 0x10;
        obj->flags.w &= ~0x1000;
        obj->animFrame = ((Entry *)obj->animTable)[0].start;
        obj->flags.w |= 8;
    }

    Zako_EmptyStub_80058154(obj, obj->radius);

    if ((obj->contact >> 28) == 0xB && obj->anim != 4) {
        obj->flags.w &= ~1;
        Zako_SetStateAnim_80056E70(obj, 2, 4);
        Obj_PlaySE_80055424(obj, 0x15);
    }

    if (obj->state == 1) {
        switch (obj->monkeySignal) {
        case 1:
            if (!(obj->flags.w & 1)) {
                obj->flags.w |= 1;
                Zako_SetStateAnim_80056E70(obj, 2, 6);
            } else {
                obj->flags.w &= ~1;
                Zako_SetStateAnim_80056E70(obj, 2, 4);
            }
            break;
        case 3:
            t = D_800AE9D2_rand2 * 5 + 1;
            D_800AE9D2_rand2 = t;
            Zako_SetStateAnim_80056E70(obj, 2, (s32)(((t >> 8) * 5U) >> 7) < 5 ? 1 : 3);
            break;
        }
    }

    obj->monkeySignal = 0;

    if (obj->state == 2) {
        if (obj->animFrame >= ((Entry *)obj->animTable)[obj->anim].end) {
            obj->state = 1;

            if (obj->anim == 4) {
                obj->anim = 5;
                obj->animFrame = ((Entry *)obj->animTable)[5].start;
            } else {
                obj->anim = 0;
                obj->animFrame = ((Entry *)obj->animTable)[0].start;
            }
        }
    }
}

// ---- Zako type 0x2F -------------------------------------------------------

void ZakoAI_Type2F_PlaySENearSpike_8013FC44(Zako *z, s32 se) {
    if (((s32 (*)(s32, s32, s32))Player_WithinXZ_80057114)(z->posX, z->posZ, 0xA00) != 0) {
        Obj_PlaySE_80055424(z, se);
    }
}

// Empty. Nothing in the module calls it, and no pointer to it was found in the module or the main EXE.
void Unused_EmptyStub_8013FC90(void) {

}

// Type 0x2F is an endless projectile. It is launched upward from near home, lands with emitters, effect 0xCA and SE 0x94/0x43 (played only near Spike), and relaunches at once from a random point around home (the 30-frame countdown only skips the landing test). main's ZakoAI_Type2F_80054C7C calls this address for levels 3 and 33; level 33 (attract demo 0, room 0x63) loads this module, bns.033000, and calls it (seen in PCSX-Redux, in-game tests round 14).
void ZakoAI_Type2F_Update_8013FC98(Zako *z) {
    SVECTOR pos;
    s32 groundY;
    s32 i;

    if (((z->flags.w >> 3) & 1) == 0) {
        z->shadowSize = 0x32;
        z->turnSpeed = 0x5B;
        z->attack = 0x201;
        z->collFlags = -0x7DFE;
        Zako_PlaceRandomAroundHome_80056D00(z, 100);
        z->velY = -0x78 - (s32)((((D_800AE9D2_rand2 = D_800AE9D2_rand2 * 5 + 1) >> 8) * 5U) >> 5);
        z->posY += 100;
        z->anim = 0;
        z->animFrame = ((Entry *)z->animTable)[0].start;
        z->flags.w |= 8;
    }

    z->velY += 4;
    Obj_ApplyVelocity_80055510(z);

    if (((z->flags.w >> 2) & 1) == 0) {
        pos.vx = z->posX;
        pos.vy = z->posY;
        pos.vz = z->posZ;
        ((s32 (*)(Zako *, s32, s16, s16, s16, s32, s32))Zako_AddHitSphereNear_80058240)(z, 100, z->posX, z->posY, z->posZ, z->attack, z->collFlags);
        Effect_SpawnFrom_8006974C(0xC8, &pos, D_80141058_type2FFlameEffect, 0);
        Effect_SpawnFrom_8006974C(0xC8, &pos, D_80141058_type2FFlameEffect, 0);

        if ((((D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1) >> 8) & 7) == 0) {
            Effect_SpawnFrom_8006974C(0xC9, &pos, D_80141058_type2FFlameEffect, 0);
        }
    }

    if (z->countdown == 0) {
        if ((groundY = Zako_GetGroundY_80056C78(z, 0, 0, 0)) < z->posY) {
            pos.vx = z->posX;
            pos.vy = groundY;
            pos.vz = z->posZ;
            Effect_SpawnRings_800702E4(&pos, D_80140F10_type2FRingEffect, 1, 0, 0);
            Effect_SpawnRings_800702E4(&pos, D_800B1FFC_explosionDisc, 1, 0, 0);

            for (i = 0; i < 16; i++) {
                Effect_SpawnFrom_8006974C(0xCA, &pos, D_80141058_type2FFlameEffect, 0);
            }

            Zako_PlaceRandomAroundHome_80056D00(z, z->areaRadius);
            z->velZ = 0;
            z->velX = 0;
            z->posY = z->homeY;
            z->velY = -0x78 - (s32)((((D_800AE9D2_rand2 = D_800AE9D2_rand2 * 5 + 1) >> 8) * 5U) >> 5);
            Obj_Countdown_800558AC(z, 0x1E);
            ZakoAI_Type2F_PlaySENearSpike_8013FC44(z, 0x94);
            ZakoAI_Type2F_PlaySENearSpike_8013FC44(z, 0x43);
        }
    } else {
        z->countdown--;
    }
}

// ---- Zako type 0x28 -------------------------------------------------------

void ZakoAI_Type28_LoadShotModel_8013FF84(s32 src, u8 *model, s32 id) {
    Zako_SetTypeModel_80052058(model, id);
    Zako_GetAnimTable_800520C8(model, id);
    *(s16 *)(model + 0x5C) = 0;
    *(s16 *)(model + 0x66) = 3;
    *(Blk8 *)(model + 0x60) = *(Blk8 *)(src + 0x60);
    *(s32 *)(model + 0x24) = *(s32 *)(src + 0x24);
    *(s32 *)(model + 0x28) = *(s32 *)(src + 0x28);
    *(s32 *)(model + 0x2C) = *(s32 *)(src + 0x2C);
}

void ZakoAI_Type28_DrawShot_80140024(s32 idx, s32 scale) {
    s32 scaleVec[3];
    Thing *model;

    model = &((Thing *)&D_80141240_type28ShotModel)[idx];
    if (Obj_IsOffscreen_80051430(model->pos, 0, 0) == 0) {
        scaleVec[2] = scale << 8;
        scaleVec[1] = scale << 8;
        scaleVec[0] = scale << 8;
        Matrix_FromDir_8001486C(model->dir, model->boneMats);
        ScaleMatrix(model->boneMats, scaleVec);
        Model_PoseBones_800157A0(model, 3);
        Model_ProjectVerts_80016A80(model);
        Model_DrawEnvOrLit_80016EDC(D_800EC410_game.db[D_800EC410_game.bufIdx].ot, D_800E7DC0_projVerts, model);
    }
}

void ZakoAI_Type28_InitShots_801400EC(s32 z) {
    s32 i;

    ZakoAI_Type28_LoadShotModel_8013FF84(z, D_80141240_type28ShotModel, 0x83);

    for (i = 7; i >= 0; i--) {
        D_801411A0_type28Shots[i].timer = 0;
    }

    Zako_AddFrameHook_800575A8(&ZakoAI_Type28_UpdateShots_801403C0);
}

s32 ZakoAI_Type28_FindFreeShot_80140140(void) {
    s32 i;

    for (i = 7; i >= 0; i--) {
        if (D_801411A0_type28Shots[i].timer == 0) {
            return i;
        }
    }

    return -1;
}

void ZakoAI_Type28_FireShot_8014017C(Zako *z, s32 height, s16 reach) {
    s32 idx;
    ZakoType28Shot *shot;
    s16 c;
    s16 s;

    idx = ZakoAI_Type28_FindFreeShot_80140140();
    if (idx != -1) {
        shot = &D_801411A0_type28Shots[idx];
        c = rcos(z->heading);
        s = rsin(z->heading);
        shot->x = z->posX + ((c * reach) >> 12);
        shot->y = z->posY - height;
        shot->z = z->posZ + ((s * reach) >> 12);
        shot->vx = c / 48;
        shot->vz = s / 48;
        shot->vy = -0x28;
        shot->timer = shot->timer + 1;
        shot->owner = z->slot;
    }
}

s32 ZakoAI_Type28_ShotHitGround_801402B4(Unk801402B4 *shot) {
    return Ground_GetHeight_80043420(shot->x, shot->y, shot->z) < shot->y;
}

void ZakoAI_Type28_ShotTrail_801402F8(Vec3s *shot) {
    Vec3s pos;

    pos.x = shot->x;
    pos.y = shot->y;
    pos.z = shot->z;
    Effect_Spawn_80069918(4, &pos);
}

void ZakoAI_Type28_ShotBurst_80140338(u16 *shot) {
    u16 pos[3];
    s32 i;

    pos[0] = shot[0];
    pos[1] = shot[1];
    pos[2] = shot[2];
    i = 0;
    do {
        Effect_Spawn_80069918(0xA, pos);

        if (i & 1) {
            Effect_Spawn_80069918(0x16, pos);
        }

        i += 1;
    } while (i < 0x10);

    Effect_Spawn_80069918(5, pos);
    Effect_Spawn_80069918(0x108, pos);
}

void ZakoAI_Type28_UpdateShots_801403C0(void) {
    ZakoType28Shot *p;
    Zako *owner;
    s32 i;
    ShotTarget *g = ((ShotTarget *)&D_80141240_type28ShotModel);

    for (i = 7; i >= 0; i--) {
        p = &D_801411A0_type28Shots[i];
        if (p->timer != 0) {
            p->timer++;
            p->vy += 4;
            owner = &D_800E6A20_zako[p->owner];
            ZakoAI_Type28_ShotTrail_801402F8((Vec3s *)p);
            p->x += p->vx;
            p->y += p->vy;
            p->z += p->vz;

            if (Zako_PopHitResult_8005830C(owner, 0) == 6) {
                p->timer = 0;
                ZakoAI_Type28_ShotBurst_80140338((u16 *)p);
                Obj_PlaySE_80055424(owner, 0x6B);
                continue;
            }

            if (ZakoAI_Type28_ShotHitGround_801402B4((Unk801402B4 *)p) != 0 || owner->posY + 0x600 < p->y) {
                p->timer = 0;
                ZakoAI_Type28_ShotBurst_80140338((u16 *)p);
                continue;
            }

            g->posX = p->x;
            g->posY = p->y;
            g->posZ = p->z;
            g->dir.vx = p->vx;
            g->dir.vy = p->vy;
            g->dir.vz = p->vz;
            VectorNormalSS(&g->dir, &g->dir);
            ZakoAI_Type28_DrawShot_80140024(0, 3);
            owner->hit[0] = Zako_AddHitSphere_8005815C(owner, 0x1E, p->x, p->y, p->z, 1, 0x203);
        }
    }
}

void ZakoAI_Type28_SpawnEffect_8014059C(int z) {
    Zako_SpawnEffect_80057524((Zako *)z, 0x106, 0, 0, 0);
}

void ZakoAI_Type28_CheckSpikeHit_801405C8(Zako *z) {
    if ((z->contact >> 0x1C) == 0xB && !((z->flags.w >> 1) & 1)) {
        z->prevAnim = z->anim;
        z->anim = z->hitAnim;
        z->animFrame = z->animTable[z->anim * 2];
        Zako_SpawnHitEffect_800573C0(z, 0, 0, 0);
        Zako_TakeHit_80052600(z);
        Zako_PlayHitEffect_80052884(z);
    }
}

void ZakoAI_Type28_StartEmerge_80140658(Zako *z) {
    z->state = 3;
    z->anim = 1;
    z->animFrame = z->animTable[2];
    z->velZ = 0;
    z->velY = 0;
    z->velX = 0;
    ZakoAI_Type28_SpawnEffect_8014059C((int)z);
    Obj_TurnToward_8005687C(z, (s16)(D_800EC2A0_player.posX - z->posX), (s16)(D_800EC2A0_player.posZ - z->posZ), 0, 0x1000);
}

void ZakoAI_Type28_Fire_801406E8(Zako *z) {
    z->unk8F++;
    if ((u8) z->unk8F < 2) {
        ZakoAI_Type28_FireShot_8014017C(z, 0x46, 0xA0);
        Obj_PlaySE_80055424(z, 0x4B);
    } else {
        Obj_PlaySE_80055424(z, 0x48);
    }
}

void ZakoAI_Type28_InitStats_8014074C(Zako *obj) {
    s16 temp;

    temp = obj->homeX;
    obj->radius = 0xC8;
    obj->turnSpeed = 0x5B;
    obj->collFlags = -0x7EFD;
    obj->hitAnim = 5;
    obj->weight = 8;
    obj->size = 0xE;
    obj->drops = 1;
    obj->anim = 1;
    obj->shadowSize = 0;
    obj->attack = 0;
    obj->flags.w &= ~0x1000;
    obj->animFrame = obj->animTable[2];
    Obj_Countdown_800558AC(obj, (s16)(temp % 60) + 60);
    Zako_DisableCollision_80051E54(obj);
}

s32 ZakoAI_Type28_CheckShotHit_80140824(Zako *z) {
    u32 hit;

    Zako_TurnToPlayer_8005698C(z);
    hit = z->contact >> 0x1C;
    if (hit == 6) {
        z->state = (s8) hit;
        z->anim = 0;
        z->animFrame = *z->animTable;
        ZakoAI_Type28_SpawnEffect_8014059C((int)z);
    } else {
        return 0;
    }

    return 1;
}

void ZakoAI_Type28_Update_80140880(Zako *z) {
    s32 anim;
    s32 state;

    if (!((z->flags.w >> 3) & 1)) {
        ((void (*)(void))ZakoAI_Type28_InitStats_8014074C)();
        z->shadowSize = 0x64;
        z->size = 0;
        z->countdown = 0;
        z->flags.w = z->flags.w & ~1;
        ZakoAI_Type28_InitShots_801400EC((s32)z);
        z->flags.w = z->flags.w | 8;
    }

    Zako_EmptyStub_80058154(z, z->radius);
    state = z->state;
    switch (state) {
    case 1:
        z->size = 0;
        Shadow_Draw_8001F624(&z->posX, Zako_GetGroundY_80056C78(z, 0, 0, 0), z->shadowSize, z->groundTilt);

        if (Obj_Countdown_800558AC(z, -1) == 0) {
            if (Zako_IsPlayerOutOfRange_8005656C(z, z->homeX, z->posY, z->homeZ, 0x5DC) == 0) {
                ZakoAI_Type28_StartEmerge_80140658(z);
                z->size = 0xE;
                Zako_EnableCollision_80051DEC(z);
            }
        }
        break;
    case 3:
        Zako_TurnToPlayer_8005698C(z);
        anim = z->anim;
        if (z->animFrame >= ((AnimEntry *)z->animTable)[anim].end) {
            if (anim == 1) {
                z->anim = 4;
                z->animFrame = ((AnimEntry *)z->animTable)[4].start;
            } else {
                z->state = 4;
                z->anim = state;
                z->animFrame = ((AnimEntry *)z->animTable)[state].start;
                z->unk8F = 0;
            }
        }
        break;
    case 4:
        if (ZakoAI_Type28_CheckShotHit_80140824(z) == 0) {
            if (z->animFrame == ((AnimEntry *)z->animTable)[z->anim].start + 0x14) {
                ZakoAI_Type28_Fire_801406E8(z);
            }

            if (z->unk8F >= 3) {
                z->state = 6;
                z->anim = 0;
                z->animFrame = ((AnimEntry *)z->animTable)[0].start;
                ZakoAI_Type28_SpawnEffect_8014059C((int)z);
            }
        }
        break;
    case 6:
        Zako_DisableCollision_80051E54(z);

        if (z->animFrame >= ((AnimEntry *)z->animTable)[z->anim].end) {
            z->state = 1;
            z->anim = 1;
            z->animFrame = ((AnimEntry *)z->animTable)[1].start;
            ZakoAI_Type28_SpawnEffect_8014059C((int)z);
            Obj_Countdown_800558AC(z, 0x3C);
        }
        break;
    }

    ZakoAI_Type28_CheckSpikeHit_801405C8(z);
}

// ---- Dinosaur Valley ------------------------------------------------------

// A camera script selects it with op 23 (CameraActor.motionHook = 11, D_800AF220_camMotionHooks[11]). It eases the eye and look-at onto the line from aim point 2 through Spike. When the eye comes within 1400 of the aim point, it also sets the actor's eye and at X/Z to (aim + dir * 1400) >> 12 and (aim + dir * 350) >> 12; the >> 12 applies to the aim point too, so these land on that line only when the aim point is near (0, 0) (it was (0, 0) in the running game).
void DinosaurValley_CameraFaceZone_80140B0C(Entity *cam) {
    SVECTOR pos;
    SVECTOR dir;
    SVECTOR delta;
    SVECTOR sp28;
    SVECTOR *sc = (SVECTOR *)0x1F800000;
    s32 dist;
    s32 scale;
    s32 len;

    sc[2].vx = D_800EC2A0_player.posX;
    sc[2].vy = D_800EC2A0_player.posY;
    sc[2].vz = D_800EC2A0_player.posZ;
    Camera_GetAimPoint_8004B914(cam, 2, &pos);
    dir.vy = 0;
    dir.vx = pos.vx - sc[2].vx;
    dir.vz = pos.vz - sc[2].vz;
    VectorNormalSS(&dir, &dir);
    memset(&sp28, 0, 8);
    sp28.vx = sc[2].vx - pos.vx;
    sp28.vz = sc[2].vz - pos.vz;
    *(Bytes8 *)&delta = *(Bytes8 *)&sp28;
    scale = 2000;
    dist = SquareRoot0(delta.vx * delta.vx + delta.vz * delta.vz);
    if (dist >= 1001) {
        scale = dist * 2;
    }

    if (scale >= 0xD49) {
        scale = 0xD48;
    }

    sc[1].vx = pos.vx - ((dir.vx * scale / 4) >> 12);
    sc[1].vy = sc[2].vy - 0x82;
    sc[1].vz = pos.vz - ((dir.vz * scale / 4) >> 12);
    sc[0].vx = pos.vx - ((dir.vx * scale) >> 12);
    sc[0].vy = sc[2].vy - 0x35C;
    sc[0].vz = pos.vz - ((dir.vz * scale) >> 12);
    Camera_EaseAt_80047578(cam, 8, 8, 8);
    Camera_EaseEye_80047484(cam, 8, 0x10, 8);
    memset(&sp28, 0, 8);
    sp28.vx = cam->eyeX - pos.vx;
    sp28.vz = cam->eyeZ - pos.vz;
    *(Bytes8 *)&delta = *(Bytes8 *)&sp28;
    len = VectorNormalSS(&delta, &delta);
    if (len < 1960000) {
        cam->atX = (pos.vx + delta.vx * 350) >> 12;
        cam->atZ = (pos.vz + delta.vz * 350) >> 12;
        cam->eyeX = (pos.vx + delta.vx * 1400) >> 12;
        cam->eyeZ = (pos.vz + delta.vz * 1400) >> 12;
    }
}

// ---- Mechanisms -----------------------------------------------------------

s32 Mechanism_CounterSEUpdate_80140E40(Mechanism *entry) {
    RoomObj *e;
    s16 id;

    e = &D_800EC410_game.roomObjs[entry->roomObj];
    id = e->unk32;
    if ((id == 1) || (id == 0x3D) || (id == 0xA1) || (id == 0xDD)) {
        Sound_PlaySEAt_80087AF8(0x9C, e);
    }

    return 0;
}
