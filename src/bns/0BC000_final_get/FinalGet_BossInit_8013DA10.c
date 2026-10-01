#include "ctx.h"
#include "finalget.h"

typedef struct {
    u8 pad0[8];
    s16 x, y, z;
} Start;

extern s16 D_800E6A7E_zako0Status;
extern u8 D_800AF920_stageFinalGetBossOff;
extern FinalGetBoss D_80142338_boss[];
extern Start D_80141CC0_teleportPoints;
extern FinalGetCtl D_80142320_bossCtl;

extern s32 Save_ProgressByte_8009648C(s32);
extern void FinalGet_BindModel_8013D000(s32, FinalGetBoss *, FinalGetAnim **);
extern void FinalGet_SetBossAnim_8013F3A4(FinalGetBoss *, s32);
extern void Collision_Set_80071EA4(s32, s32 *, FinalGetBoss *);
extern void FinalGet_SetBossState_8013F398(s32);
extern void FinalGet_ShockwaveClear_8013E020(void);
extern void FinalGet_ChunksClear_8013D33C(void);
extern void FinalGet_FloorDebrisClear_801407BC(void);
extern void FinalGet_LoopSEInit_8013D9A8(void);
extern void FinalGet_ChargeLinesClear_8013EE9C(void);

void FinalGet_BossInit_8013DA10(void) {
    s32 i;
    FinalGetBoss *p;

    D_800E6A7E_zako0Status = 0;
    if (Save_ProgressByte_8009648C(0xC) == 5) {
        D_800AF920_stageFinalGetBossOff = 1;
        return;
    }
    for (i = 0, p = D_80142338_boss; i < 1; i++, p++) {
        FinalGet_BindModel_8013D000(i, p, &p->anims);
        p->posX = D_80141CC0_teleportPoints.x;
        p->posY = D_80141CC0_teleportPoints.y;
        p->posZ = D_80141CC0_teleportPoints.z;
        p->point = 1;
        p->bob = 0;
        p->hp = 4;
        p->idleMode = 2;
        p->idleTimer = 0x5A;
        p->undefeated = 1;
        p->dir.vx = 0;
        p->dir.vy = 0;
        p->dir.vz = 0x1000;
        FinalGet_SetBossAnim_8013F3A4(p, 0);
        Collision_Set_80071EA4(5, &p->posX, p);
        p->attack = 1;
        p->collFlags = -0x3E00;
        p->radius = 0xB4;
        p->height = 0x320;
    }
    FinalGet_SetBossState_8013F398(1);
    FinalGet_ShockwaveClear_8013E020();
    FinalGet_ChunksClear_8013D33C();
    FinalGet_FloorDebrisClear_801407BC();
    FinalGet_LoopSEInit_8013D9A8();
    FinalGet_ChargeLinesClear_8013EE9C();
    D_80142320_bossCtl.inactive = 1;
    D_80142320_bossCtl.capture = 0;
    D_80142320_bossCtl.drawDefeated = 1;
    D_80142320_bossCtl.introTimer = 100;
}
