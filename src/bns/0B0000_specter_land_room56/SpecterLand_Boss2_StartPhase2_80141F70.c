#include "ctx.h"
#include "specterboss2.h"

extern Boss2Part D_80144A10_coreBox, D_80144978_phase2Body;
extern Boss2Ctl D_80144BE8_bossCtl;
extern void Collision_Set_80071EA4(s32, void *, Boss2Part *);
extern void SpecterLand_Boss2_BindPartModel_8013D000(s32, Boss2Part *, void *);
extern void SpecterLand_Boss2_SetAnim_801406F8(s32);
extern void SpecterLand_Boss2_RestoreFloor_801423E8(void);
extern void SpecterLand_Boss2_InitFloorPieces_801428A4(void);

void SpecterLand_Boss2_StartPhase2_80141F70(void) {
    Boss2Part *a;
    Boss2Ctl *s;

    a = &D_80144A10_coreBox;
    a->unk88 = 0;
    a->posX = 0;
    a->posY = -0x3200;
    a->posZ = 0xF28;
    a->dir.vx = 0;
    a->dir.vy = 0;
    a->dir.vz = -0x1000;
    Collision_Set_80071EA4(5, &a->posX, a);
    a->collFlags = -0x4000;
    a->radius = 0x100;
    a->height = 0x100;
    a->hitWord = 0;
    a = &D_80144978_phase2Body;
    SpecterLand_Boss2_BindPartModel_8013D000(7, a, &a->animTable);
    a->maxHp = 3;
    a->hp = 3;
    a->attach = 1;
    a->unk8D = 0;
    a->unk88 = 0;
    a->posX = 0;
    a->posY = -0x3000;
    a->posZ = 0x10B8;
    a->radius = 0x200;
    a->dir.vx = 0;
    a->dir.vy = 0;
    a->dir.vz = -0x1000;
    a->base.vx = 0;
    a->base.vy = -0x3200;
    a->base.vz = 0xEB8;
    a->tip.vx = 0;
    a->tip.vy = -0x3100;
    a->tip.vz = 0xEB8;
    s = &D_80144BE8_bossCtl;
    s->phase = 1;
    s->animTable = a->animTable;
    s->state = 0;
    SpecterLand_Boss2_SetAnim_801406F8(0);
    s->recoil = 0;
    s->hitTimer = 0;
    s->timer = 0x5A;
    s->flashTimer = 0;
    s->frameCount = 0;
    s->itemDropped = 0;
    s->phase2BodyGone = 0;
    SpecterLand_Boss2_RestoreFloor_801423E8();
    SpecterLand_Boss2_InitFloorPieces_801428A4();
}
