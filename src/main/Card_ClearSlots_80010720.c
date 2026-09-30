#include "ctx.h"

typedef struct {
    u8 unk0;
    u8 unk1;
    u8 unk2;
    u8 unk3;
    u8 unk4;
    u8 unk5[11];
} Unk800A6CB0;

extern Unk800A6CB0 D_800A6CB0;

typedef struct {
    u8 unk0[0x180];
    s16 unk180;
    s16 unk182;
    u8 unk184[0x14];
    u8 unk198[0x10];
    u8 unk1A8[0x7A0 - 0x1A8];
} Unk80010720;

s32 Card_ClearSlots_80010720(Unk80010720 *arg0) {
    s32 i;
    s32 j;
    s32 k;

    for (i = 0; i < 4; i++) {
        arg0[i].unk180 = -1;
        arg0[i].unk182 = 0;
        D_800A6CB0.unk4 = i + 0x6B;
        k = i * 0x7A0;
        for (j = 0; j < 0x10; j++) {
            *((j + k) + (u8 *)arg0 + 0x198) = ((u8 *)&D_800A6CB0)[j];
        }
    }
    return 0;
}
