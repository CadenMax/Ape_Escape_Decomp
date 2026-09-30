#include "ctx.h"
#include "zako.h"

typedef struct Entry {
    u8 unk00[0x10];
    u8 unk10;
    u8 unk11;
    s8 unk12;
    u8 unk13;
} Entry;

extern s16 D_800E78A0_zakoCount;
extern Zako D_800E6A20_zako[];
extern s32 D_80144F30;
extern Entry *D_80144F34;

extern void TrickCastle_UpdateFxSlots_8013DAFC(void);
extern void Zako_AddFrameHook_800575A8(void (*arg0)(void));

void TrickCastle_InitFxSlots_8013D13C(void) {
    s32 i;

    D_80144F30 = (16 - D_800E78A0_zakoCount) * sizeof(Zako) / sizeof(Entry);
    D_80144F34 = (Entry *)&D_800E6A20_zako[D_800E78A0_zakoCount];
    if (D_80144F30 > 32) {
        D_80144F30 = 32;
    }
    for (i = D_80144F30 - 1; i >= 0; i--) {
        D_80144F34[i].unk10 = 0;
        D_80144F34[i].unk11 = 0;
        D_80144F34[i].unk12 = -1;
    }
    Zako_AddFrameHook_800575A8(&TrickCastle_UpdateFxSlots_8013DAFC);
}
