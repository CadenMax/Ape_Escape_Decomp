#include "ctx.h"
#include "room53boss.h"
#include "game.h"

typedef struct Header {
    s32 unk0;
    s32 unk4;
    s32 spawnsOfs;                      // .ZED header +8: file offset of the spawn entries
} Header;

typedef struct Entry {
    u16 type;                           // ZakoSpawn.type (0xD4 = registered as a collision body)
    u8 pad2[0x1E];
} Entry;

extern Game D_800EC410_game;
extern Room53BossPart D_80140470_bossParts[];
extern Room53BossCtl D_801408C0_bossCtl;
extern s16 D_800E6A7E_zako0Status[];

extern void SpecterLand_Room53Boss_BindPartModel_8013D10C(s32, Room53BossPart *, void **);
extern void Collision_Set_80071EA4(s32, s32 *, Room53BossPart *);
extern void SpecterLand_Room53Boss_ClearReadout_8013F4F0(void);
extern void SpecterLand_Room53Boss_ClearLockOns_8013E8C0(void);
extern void SpecterLand_Room53Boss_ClearMissiles_8013DE14(void);
extern void SpecterLand_Room53Boss_ClearZaps_8013E4D8(void);
extern void SpecterLand_Room53Boss_ResetShockwave_8013D804(void);

// Room 0x53 (AMUSEF6) boss. The boss starts dormant (D_801408C0_bossCtl.dormant = 1) with 6 hits (hp); Mechanism_BossTriggerUpdate wakes it through SpecterLand_Room53Boss_Activate.
void SpecterLand_Room53Boss_Init_8013D1AC(void) {
    s32 i;
    Room53BossPart *a;
    Entry *e;
    Header *h;

    i = 0;
    a = D_80140470_bossParts;
    h = D_800EC410_game.zakoData;
    D_800E6A7E_zako0Status[0] = 0;
    e = (Entry *)((u8 *)h + h->spawnsOfs);

    for (; i < 8; i++, a++) {
        SpecterLand_Room53Boss_BindPartModel_8013D10C(i, a, &a->anims);
        a->posY = -0x3600;
        a->unk74 = 0;
        a->posX = 0;
        a->posZ = 0x12B8;
        a->dir.vx = 0;
        a->dir.vy = 0;
        a->dir.vz = -0x1000;

        if (e[i].type == 0xD4) {
            Collision_Set_80071EA4(5, &a->posX, a);
            a->hitWord = 0;
            a->collFlags = -0x4000;
            a->radius = 0x230;
            a->height = 0x384;
        }
    }

    D_801408C0_bossCtl.unk8 = 1;
    D_801408C0_bossCtl.frame = 0;
    D_801408C0_bossCtl.lockOnWait = 0;
    D_801408C0_bossCtl.hitTimer = 0;
    D_801408C0_bossCtl.roll = 0;
    D_801408C0_bossCtl.recoil = 0;
    D_801408C0_bossCtl.knockTimer = 0;
    D_801408C0_bossCtl.dormant = 1;
    D_801408C0_bossCtl.hp = 6;
    D_801408C0_bossCtl.lockOnCount = 0;
    SpecterLand_Room53Boss_ClearReadout_8013F4F0();
    SpecterLand_Room53Boss_ClearLockOns_8013E8C0();
    SpecterLand_Room53Boss_ClearMissiles_8013DE14();
    SpecterLand_Room53Boss_ClearZaps_8013E4D8();
    SpecterLand_Room53Boss_ResetShockwave_8013D804();
}
