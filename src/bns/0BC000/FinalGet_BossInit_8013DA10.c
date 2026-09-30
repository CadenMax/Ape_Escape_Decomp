#include "ctx.h"

typedef struct Actor {
    u8 pad0[0x24];
    s32 x;
    s32 y;
    s32 z;
    u8 pad30[0x44 - 0x30];
    s16 unk44;
    s16 unk46;
    s16 unk48;
    s16 unk4A;
    u8 pad4C[0x60 - 0x4C];
    s16 unk60;
    s16 unk62;
    s16 unk64;
    u8 pad66[0x74 - 0x66];
    u8 unk74[8];
    u8 unk7C;
    u8 pad7D;
    u8 unk7E;
    u8 pad7F[0x86 - 0x7F];
    s16 unk86;
    u8 unk88;
    u8 unk89;
    s16 unk8A;
    u8 pad8C[0xA0 - 0x8C];
} Actor;

typedef struct {
    u8 pad0[8];
    s16 x, y, z;
} Start;

typedef struct {
    u8 unk0;
    u8 pad1[2];
    u8 unk3;
    u8 pad4[4];
    u8 unk8;
    u8 pad9[5];
    s16 unkE;
} State;

extern s16 D_800E6A7E_zako0Status;
extern u8 D_800AF920_stageActorOff;
extern Actor D_80142338_boss[];
extern Start D_80141CC0_teleportPoints;
extern State D_80142320_bossCtl;

extern s32 Save_ProgressByte_8009648C(s32);
extern void FinalGet_BindModel_8013D000(s32, Actor *, u8 *);
extern void FinalGet_SetBossAnim_8013F3A4(Actor *, s32);
extern void Collision_Set_80071EA4(s32, s32 *, Actor *);
extern void FinalGet_SetBossState_8013F398(s32);
extern void FinalGet_ShockwaveClear_8013E020(void);
extern void FinalGet_ChunksClear_8013D33C(void);
extern void FinalGet_FloorDebrisClear_801407BC(void);
extern void FinalGet_LoopSEInit_8013D9A8(void);
extern void FinalGet_ChargeLinesClear_8013EE9C(void);

void FinalGet_BossInit_8013DA10(void) {
    s32 i;
    Actor *p;

    D_800E6A7E_zako0Status = 0;
    if (Save_ProgressByte_8009648C(0xC) == 5) {
        D_800AF920_stageActorOff = 1;
        return;
    }
    for (i = 0, p = D_80142338_boss; i < 1; i++, p++) {
        FinalGet_BindModel_8013D000(i, p, p->unk74);
        p->x = D_80141CC0_teleportPoints.x;
        p->y = D_80141CC0_teleportPoints.y;
        p->z = D_80141CC0_teleportPoints.z;
        p->unk88 = 1;
        p->unk86 = 0;
        p->unk7E = 4;
        p->unk89 = 2;
        p->unk8A = 0x5A;
        p->unk7C = 1;
        p->unk60 = 0;
        p->unk62 = 0;
        p->unk64 = 0x1000;
        FinalGet_SetBossAnim_8013F3A4(p, 0);
        Collision_Set_80071EA4(5, &p->x, p);
        p->unk48 = 1;
        p->unk4A = -0x3E00;
        p->unk44 = 0xB4;
        p->unk46 = 0x320;
    }
    FinalGet_SetBossState_8013F398(1);
    FinalGet_ShockwaveClear_8013E020();
    FinalGet_ChunksClear_8013D33C();
    FinalGet_FloorDebrisClear_801407BC();
    FinalGet_LoopSEInit_8013D9A8();
    FinalGet_ChargeLinesClear_8013EE9C();
    D_80142320_bossCtl.unk0 = 1;
    D_80142320_bossCtl.unk8 = 0;
    D_80142320_bossCtl.unk3 = 1;
    D_80142320_bossCtl.unkE = 100;
}
