#include "ctx.h"

typedef struct Entry {
    u8 unk00[0x10];
    u8 unk10;
    u8 unk11;
    s8 unk12;
    u8 unk13;
} Entry;

typedef struct Slot {
    u8 unk00[0xE4];
} Slot;

extern s16 D_800E78A0;
extern Slot D_800E6A20_zako[16];
extern s32 D_80144F30;
extern Entry *D_80144F34;

extern void func_8013DAFC(void);
extern void func_800575A8(void (*arg0)(void));

void func_8013D13C(void) {
    s32 i;

    D_80144F30 = (16 - D_800E78A0) * sizeof(Slot) / sizeof(Entry);
    D_80144F34 = (Entry *)&D_800E6A20_zako[D_800E78A0];
    if (D_80144F30 > 32) {
        D_80144F30 = 32;
    }
    for (i = D_80144F30 - 1; i >= 0; i--) {
        D_80144F34[i].unk10 = 0;
        D_80144F34[i].unk11 = 0;
        D_80144F34[i].unk12 = -1;
    }
    func_800575A8(&func_8013DAFC);
}
