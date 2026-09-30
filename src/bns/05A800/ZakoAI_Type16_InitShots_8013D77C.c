#include "ctx.h"

typedef struct Thing {
    u8 unk00[0x10];
    s8 unk10;
    s8 unk11;
    s8 unk12;
    s8 unk13;
} Thing;

typedef struct Obj {
    u8 unk00[0x5C];
    s16 unk5C;
    s16 unk5E;
    s16 unk60;
    s16 unk62;
    s16 unk64;
    s16 unk66;
} Obj;

extern s16 D_800E78A0_zakoCount;
extern u8 D_800E6A20_zako[];
extern s32 D_8013F8B0;
extern Thing *D_8013F8B4;
extern Obj D_8013F8B8;

extern void Zako_LoadModel_80052058(Obj *, int);
extern void Zako_LoadAnims_800520C8(Obj *, int);
extern void Zako_AddFrameHook_800575A8(void *);
extern void ZakoAI_Type16_UpdateShots_8013DAFC(void);

// // The shot pool reuses the unused tail of the ZAKO array: 20-byte entries from slot D_800E78A0_zakoCount on.
void ZakoAI_Type16_InitShots_8013D77C(void) {
    s32 i;

    D_8013F8B4 = (Thing *)&D_800E6A20_zako[D_800E78A0_zakoCount * 0xE4];
    D_8013F8B0 = (u32)((0x10 - D_800E78A0_zakoCount) * 0xE4) / 20;
    if (D_8013F8B0 >= 0x21) {
        D_8013F8B0 = 0x20;
    }
    for (i = D_8013F8B0 - 1; i >= 0; i--) {
        D_8013F8B4[i].unk10 = 0;
        D_8013F8B4[i].unk11 = 0;
        D_8013F8B4[i].unk12 = -1;
    }
    Zako_LoadModel_80052058(&D_8013F8B8, 0x6D);
    Zako_LoadAnims_800520C8(&D_8013F8B8, 0x6D);
    D_8013F8B8.unk5C = 0;
    D_8013F8B8.unk66 = 3;
    D_8013F8B8.unk62 = 0;
    Zako_AddFrameHook_800575A8(ZakoAI_Type16_UpdateShots_8013DAFC);
}
