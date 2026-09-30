#include "ctx.h"
#include "game.h"

typedef struct Header {
    s32 unk0;
    s32 unk4;
    s32 unk8;
} Header;

typedef struct Entry {
    u16 unk0;
    u8 pad2[0x1E];
} Entry;

typedef struct Actor {
    u8 pad0[0x24];
    s32 unk24;
    s32 unk28;
    s32 unk2C;
    u8 pad30[0x44 - 0x30];
    s16 unk44;
    s16 unk46;
    s16 unk48;
    s16 unk4A;
    u8 pad4C[0x60 - 0x4C];
    s16 unk60;
    s16 unk62;
    s16 unk64;
    u8 pad66[0x70 - 0x66];
    void *unk70;
    s32 unk74;
    u8 pad78[8];
} Actor;

typedef struct {
    s32 unk0;
    s32 unk4;
    u8 unk8;
    u8 pad9[3];
    s32 unkC;
    s32 unk10;
    u8 pad14[4];
    s16 unk18;
    s16 unk1A;
    u8 pad1C[0x3A - 0x1C];
    u8 unk3A;
    u8 unk3B;
    u8 unk3C;
} StructB;

extern Game D_800EC410_game;
extern Actor D_80140470_bossParts[];
extern StructB D_801408C0_bossCtl;
extern s16 D_800E6A7E_zako0Status[];

extern void SpecterLand_Boss1_BindPartModel_8013D10C(s32, Actor *, void **);
extern void Collision_Set_80071EA4(s32, s32 *, Actor *);
extern void SpecterLand_Boss1_ClearReadout_8013F4F0(void);
extern void SpecterLand_Boss1_ClearLockOns_8013E8C0(void);
extern void SpecterLand_Boss1_ClearMissiles_8013DE14(void);
extern void SpecterLand_Boss1_ClearZaps_8013E4D8(void);
extern void SpecterLand_Boss1_ResetShockwave_8013D804(void);

// // Room 0x53 (AMUSEF6) stage actor. The boss starts dormant (D_801408C0_bossCtl.unk3A = 1) with 6 hits (unk3B); Gimmick_BossTriggerUpdate wakes it through SpecterLand_Boss1_Activate.
void SpecterLand_Boss1_Init_8013D1AC(void) {
    s32 i;
    Actor *a;
    Entry *e;
    Header *h;

    i = 0;
    a = D_80140470_bossParts;
    h = D_800EC410_game.zakoData;
    D_800E6A7E_zako0Status[0] = 0;
    e = (Entry *)((u8 *)h + h->unk8);
    for (; i < 8; i++, a++) {
        SpecterLand_Boss1_BindPartModel_8013D10C(i, a, &a->unk70);
        a->unk28 = -0x3600;
        a->unk74 = 0;
        a->unk24 = 0;
        a->unk2C = 0x12B8;
        a->unk60 = 0;
        a->unk62 = 0;
        a->unk64 = -0x1000;
        if (e[i].unk0 == 0xD4) {
            Collision_Set_80071EA4(5, &a->unk24, a);
            a->unk48 = 0;
            a->unk4A = -0x4000;
            a->unk44 = 0x230;
            a->unk46 = 0x384;
        }
    }
    D_801408C0_bossCtl.unk8 = 1;
    D_801408C0_bossCtl.unk0 = 0;
    D_801408C0_bossCtl.unk4 = 0;
    D_801408C0_bossCtl.unkC = 0;
    D_801408C0_bossCtl.unk10 = 0;
    D_801408C0_bossCtl.unk18 = 0;
    D_801408C0_bossCtl.unk1A = 0;
    D_801408C0_bossCtl.unk3A = 1;
    D_801408C0_bossCtl.unk3B = 6;
    D_801408C0_bossCtl.unk3C = 0;
    SpecterLand_Boss1_ClearReadout_8013F4F0();
    SpecterLand_Boss1_ClearLockOns_8013E8C0();
    SpecterLand_Boss1_ClearMissiles_8013DE14();
    SpecterLand_Boss1_ClearZaps_8013E4D8();
    SpecterLand_Boss1_ResetShockwave_8013D804();
}
