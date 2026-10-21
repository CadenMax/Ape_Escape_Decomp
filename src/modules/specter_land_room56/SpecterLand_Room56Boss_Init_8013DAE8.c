#include "ctx.h"
#include "room56boss.h"
#include "game.h"

typedef struct {
    u8 pad0[8];
    s32 spawnsOfs;                      // .ZED header +8: file offset of the spawn entries
} MapHdr;

extern s16 D_800E6A7E_zako0Status;
extern u8 D_800AF920_bossOff;
extern Game D_800EC410_game;
extern Room56BossPart D_80144460_bossParts[];
extern Room56BossTipBox D_80144888_armTipBoxes[];
extern Room56BossCtl D_80144BE8_bossCtl;
extern s32 D_801444E4_bodyAnimTable;

extern s32 Save_ProgressByte_8009648C(s32);
extern void SpecterLand_Room56Boss_BindPartModel_8013D000(s32, Room56BossPart *, u8 *);
extern void Collision_Set_80071EA4(s32, s32 *, void *);
extern void SpecterLand_Room56Boss_SetAnim_801406F8(s32);
extern void SpecterLand_Room56Boss_InitDrones_8013F86C(void);
extern void SpecterLand_Room56Boss_ClearZaps_8013E4A8(void);
extern void SpecterLand_Room56Boss_ClearShards_8013D47C(void);
extern void SpecterLand_Room56Boss_ClearChargeSparks_8013E070(void);
extern void SpecterLand_Room56Boss_ClearBeams_8013E7F8(void);
extern void SpecterLand_Room56Boss_ClearMortars_8013F080(void);

// Room 0x56 (AMUSEF9) boss. Once story byte 3 (Save_ProgressByte(3)) is 5 the whole boss is switched off through D_800AF920_bossOff (that 5 means the boss was beaten is unverified).
void SpecterLand_Room56Boss_Init_8013DAE8(void) {
    MapHdr *hdr;
    u16 *e;
    s32 i;
    Room56BossPart *p;
    Room56BossTipBox *q;

    D_800E6A7E_zako0Status = 0;
    hdr = D_800EC410_game.zakoData;

    if (Save_ProgressByte_8009648C(3) == 5) {
        D_800AF920_bossOff = 1;
        return;
    }

    e = (u16 *)((u8 *)D_800EC410_game.zakoData + hdr->spawnsOfs);

    for (i = 0, p = D_80144460_bossParts; i < 7; i++, p++) {
        SpecterLand_Room56Boss_BindPartModel_8013D000(i, p, (u8 *)&p->animTable);
        p->attach = 1;
        p->maxHp = 6;
        p->hp = 6;
        p->unk8D = 0;
        p->unk88 = 0;
        p->posX = 0;
        p->posY = -0x3000;
        p->posZ = 0x10B8;
        p->dir.vx = 0;
        p->dir.vy = 0;
        p->dir.vz = -0x1000;

        if (*e == 0xD4) {
            Collision_Set_80071EA4(5, &p->posX, p);
            p->hitWord = 0;
            p->collFlags = -0x4000;
            p->radius = 0x258;
            p->height = 0x384;
        }

        e += 0x10;
    }

    for (i = 0, q = D_80144888_armTipBoxes, p = &D_80144460_bossParts[3]; i < 2; i++, p++, q++) {
        Collision_Set_80071EA4(5, &q->posX, q);
        q->stump.vx = 0x180 - i * 0x300;
        q->collFlags = -0x4000;
        q->hitWord = 0;
        q->radius = 0x62;
        q->height = 0xA0;
        q->stump.vy = -0x3334;
        q->stump.vz = 0x10B8;
        p->maxHp = 2;
        p->hp = 2;
    }

    {
        s32 v = D_801444E4_bodyAnimTable;
        D_80144BE8_bossCtl.animTable = (Room56BossAnimRange *)v;
    }

    SpecterLand_Room56Boss_SetAnim_801406F8(0);
    D_80144BE8_bossCtl.timer = 0x5A;
    D_80144BE8_bossCtl.lastAttack = 3;
    D_80144BE8_bossCtl.recoil = 0;
    D_80144BE8_bossCtl.hitTimer = 0;
    D_80144BE8_bossCtl.state = 0;
    D_80144BE8_bossCtl.flashTimer = 0;
    D_80144BE8_bossCtl.dormant = 1;
    D_80144BE8_bossCtl.phase = 0;
    D_80144BE8_bossCtl.itemDropped = 0;
    D_80144BE8_bossCtl.paletteFlash = 0;
    SpecterLand_Room56Boss_InitDrones_8013F86C();
    SpecterLand_Room56Boss_ClearZaps_8013E4A8();
    SpecterLand_Room56Boss_ClearShards_8013D47C();
    SpecterLand_Room56Boss_ClearChargeSparks_8013E070();
    SpecterLand_Room56Boss_ClearBeams_8013E7F8();
    SpecterLand_Room56Boss_ClearMortars_8013F080();
}
