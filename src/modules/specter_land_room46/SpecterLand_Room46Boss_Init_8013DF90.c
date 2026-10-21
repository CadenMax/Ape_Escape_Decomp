#include "ctx.h"
#include "room46boss.h"

extern Room46BossBody D_80142260_bossBody[1];
extern Room46BossWeakPoint D_801422F8_weakPoint;
extern Room46BossCtl D_80141880_bossCtl;
extern s16 D_800E6A7E_zako0Status;
extern u8 D_800AF920_bossOff;

extern s32 Save_ProgressByte_8009648C(s32);
extern void SpecterLand_BindModel_8013D440(s32, Room46BossBody *, void *);
extern void SpecterLand_Room46Boss_SetAnim_8013EF0C(Room46BossBody *, s32);
extern void Collision_Set_80071EA4(s32, void *, void *);
extern void SpecterLand_Room46Boss_SetState_8013EF00(s32);
extern void SpecterLand_Room46Boss_MissilesInit_8013F544(void);
extern void SpecterLand_Room46Boss_SeekersInit_8013E14C(void);
extern void SpecterLand_Room46Boss_FlungDriverInit_8013EC5C(void);
extern void SpecterLand_Room46Boss_DebrisClear_8013D8BC(void);
extern void SpecterLand_Room46Boss_LoopSEReset_8013DF28(void);
// Room 0x46 boss init: skipped (D_800AF920_bossOff = 1) once Save_ProgressByte(8) == 5; the boss stays dormant until Mechanism_BossGateUpdate calls SpecterLand_Room46Boss_StartFight (after cutscene 7, or at once from gate state 2).
void SpecterLand_Room46Boss_Init_8013DF90(void) {
    s32 i;
    Room46BossBody *p;

    if (Save_ProgressByte_8009648C(8) == 5) {
        D_800AF920_bossOff = 1;
        return;
    }

    D_800E6A7E_zako0Status = 0;

    for (i = 0, p = D_80142260_bossBody; i < 1; i++, p++) {
        SpecterLand_BindModel_8013D440(i, p, &p->anims);
        p->unk87 = 5;
        p->hp = 5;
        p->active = 1;
        p->posX = 0x600;
        p->posY = -0xA00;
        p->posZ = -0x1B40;
        p->dir.vx = 0;
        p->dir.vy = 0;
        p->dir.vz = 0x1000;
        SpecterLand_Room46Boss_SetAnim_8013EF0C(p, 0);
        p->spin = 0;
        p->recoil = 0;
        p->weakHitCooldown = 0;
        p->bodyHitCooldown = 0;
        Collision_Set_80071EA4(5, &p->posX, p);
        p->attack = 1;
        p->collFlags = -0x3E00;
        p->radius = 0x1C2;
        p->height = 0x168;
    }

    D_80141880_bossCtl.dormant = 1;
    SpecterLand_Room46Boss_SetState_8013EF00(0);
    D_80141880_bossCtl.farTimer = 0;
    D_80141880_bossCtl.itemDropped = 0;
    D_80141880_bossCtl.bodyGone = 0;
    D_80141880_bossCtl.camReleased = 0;
    Collision_Set_80071EA4(5, &D_801422F8_weakPoint.posX, &D_801422F8_weakPoint);
    D_801422F8_weakPoint.collFlags = 0x4000;
    D_801422F8_weakPoint.radius = 0x50;
    D_801422F8_weakPoint.attack = 0;
    D_801422F8_weakPoint.height = 0x80;
    SpecterLand_Room46Boss_MissilesInit_8013F544();
    SpecterLand_Room46Boss_SeekersInit_8013E14C();
    SpecterLand_Room46Boss_FlungDriverInit_8013EC5C();
    SpecterLand_Room46Boss_DebrisClear_8013D8BC();
    SpecterLand_Room46Boss_LoopSEReset_8013DF28();
}
