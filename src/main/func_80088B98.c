#include "ctx.h"

typedef struct Thing {
    s16 unk0[9];
    u8 unk12;
    u8 unk13;
    s16 unk14[2];
    u16 unk18;
    s16 unk1A[11];
    s16 unk30;
    s16 unk32[3];
} Thing;

typedef struct {
    u8 pad[0x8100];
    s32 unk8100;
    u8 pad8104[0x8214 - 0x8104];
    Thing *unk8214;
    u8 pad8218[0x828C - 0x8218];
    s16 unk828C;
    u8 pad828E[0x8298 - 0x828E];
    s16 unk8298;
} Unk800EC410;

extern Unk800EC410 D_800EC410;
extern Thing *D_800B3400;
extern void (*D_800B3404[])(Thing *, s16);
extern s32 D_800B3440;
extern s32 func_8008B8D8(Thing *, s16);

s32 func_80088B98(void) {
    s32 i;
    u8 k;

    if (D_800EC410.unk8100 & 8) {
        return 0;
    }
    for (i = D_800EC410.unk828C - 1; i >= 0; i--) {
        D_800B3440 = i;
        if ((D_800EC410.unk8214[i].unk18 & 0xF) == 3) {
            continue;
        }
        if ((D_800EC410.unk8214[i].unk18 & 0xF) == 1) {
            if (D_800EC410.unk8214[i].unk30 >= 0) {
                func_8008B8D8(&D_800EC410.unk8214[i], i);
            }
            continue;
        }
        *D_800B3400 = D_800EC410.unk8214[i];
        k = D_800B3400->unk12;
        if (k < 2) {
            D_800EC410.unk8298 = i;
        }
        D_800B3404[k](D_800B3400, i);
        func_8008B8D8(D_800B3400, i);
        D_800EC410.unk8214[i] = *D_800B3400;
    }
    return 0;
}
