#include "ctx.h"
#include "game.h"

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
    u8 pad66[0x84 - 0x66];
    u8 unk84[4];
    s32 unk88;
    u8 unk8C;
    u8 unk8D;
    u8 unk8E;
    u8 unk8F;
    u8 pad90[0x98 - 0x90];
} Actor;

typedef struct Actor2 {
    u8 pad0[0x24];
    s32 x;
    s32 y;
    s32 z;
    u8 pad30[0x44 - 0x30];
    s16 unk44;
    s16 unk46;
    s16 unk48;
    s16 unk4A;
    u8 pad4C[0x70 - 0x4C];
    s16 unk70;
    s16 unk72;
    s16 unk74;
    u8 pad76[2];
} Actor2;

typedef struct {
    u8 pad0[8];
    s32 unk8;
    u8 unkC;
    u8 unkD;
    u8 unkE;
    u8 unkF;
    s16 unk10;
    u8 pad12[2];
    u8 unk14;
    u8 pad15[7];
    u8 unk1C;
    u8 pad1D;
    u8 unk1E;
    u8 unk1F;
    u8 pad20[4];
    s16 unk24;
} Ctrl;

typedef struct {
    u8 pad0[8];
    s32 unk8;
} MapHdr;

extern s16 D_800E6A7E_zako0Status;
extern u8 D_800AF920_stageActorOff;
extern Game D_800EC410_game;
extern Actor D_80144460_bossParts[];
extern Actor2 D_80144888_armTipBoxes[];
extern Ctrl D_80144BE8_bossCtl;
extern s32 D_801444E4_bodyAnimTable;

extern s32 Save_ProgressByte_8009648C(s32);
extern void SpecterLand_Boss2_BindPartModel_8013D000(s32, Actor *, u8 *);
extern void Collision_Set_80071EA4(s32, s32 *, void *);
extern void SpecterLand_Boss2_SetAnim_801406F8(s32);
extern void SpecterLand_Boss2_InitDrones_8013F86C(void);
extern void SpecterLand_Boss2_ClearZaps_8013E4A8(void);
extern void SpecterLand_Boss2_ClearShards_8013D47C(void);
extern void SpecterLand_Boss2_ClearChargeSparks_8013E070(void);
extern void SpecterLand_Boss2_ClearBeams_8013E7F8(void);
extern void SpecterLand_Boss2_ClearMortars_8013F080(void);

// // Room 0x56 (AMUSEF9) stage actor. Once story byte 3 is 5 (boss beaten) the whole actor is switched off through D_800AF920_stageActorOff.
void SpecterLand_Boss2_Init_8013DAE8(void) {
    MapHdr *hdr;
    u16 *e;
    s32 i;
    Actor *p;
    Actor2 *q;

    D_800E6A7E_zako0Status = 0;
    hdr = D_800EC410_game.zakoData;
    if (Save_ProgressByte_8009648C(3) == 5) {
        D_800AF920_stageActorOff = 1;
        return;
    }
    e = (u16 *)((u8 *)D_800EC410_game.zakoData + hdr->unk8);
    for (i = 0, p = D_80144460_bossParts; i < 7; i++, p++) {
        SpecterLand_Boss2_BindPartModel_8013D000(i, p, p->unk84);
        p->unk8C = 1;
        p->unk8F = 6;
        p->unk8E = 6;
        p->unk8D = 0;
        p->unk88 = 0;
        p->x = 0;
        p->y = -0x3000;
        p->z = 0x10B8;
        p->unk60 = 0;
        p->unk62 = 0;
        p->unk64 = -0x1000;
        if (*e == 0xD4) {
            Collision_Set_80071EA4(5, &p->x, p);
            p->unk48 = 0;
            p->unk4A = -0x4000;
            p->unk44 = 0x258;
            p->unk46 = 0x384;
        }
        e += 0x10;
    }
    for (i = 0, q = D_80144888_armTipBoxes, p = &D_80144460_bossParts[3]; i < 2; i++, p++, q++) {
        Collision_Set_80071EA4(5, &q->x, q);
        q->unk70 = 0x180 - i * 0x300;
        q->unk4A = -0x4000;
        q->unk48 = 0;
        q->unk44 = 0x62;
        q->unk46 = 0xA0;
        q->unk72 = -0x3334;
        q->unk74 = 0x10B8;
        p->unk8F = 2;
        p->unk8E = 2;
    }
    {
        s32 v = D_801444E4_bodyAnimTable;
        D_80144BE8_bossCtl.unk8 = v;
    }
    SpecterLand_Boss2_SetAnim_801406F8(0);
    D_80144BE8_bossCtl.unk10 = 0x5A;
    D_80144BE8_bossCtl.unk1E = 3;
    D_80144BE8_bossCtl.unk14 = 0;
    D_80144BE8_bossCtl.unkD = 0;
    D_80144BE8_bossCtl.unkC = 0;
    D_80144BE8_bossCtl.unk1C = 0;
    D_80144BE8_bossCtl.unkE = 1;
    D_80144BE8_bossCtl.unkF = 0;
    D_80144BE8_bossCtl.unk1F = 0;
    D_80144BE8_bossCtl.unk24 = 0;
    SpecterLand_Boss2_InitDrones_8013F86C();
    SpecterLand_Boss2_ClearZaps_8013E4A8();
    SpecterLand_Boss2_ClearShards_8013D47C();
    SpecterLand_Boss2_ClearChargeSparks_8013E070();
    SpecterLand_Boss2_ClearBeams_8013E7F8();
    SpecterLand_Boss2_ClearMortars_8013F080();
}
