#include "ctx.h"

typedef struct {
    u8 unk0;
    u8 unk1;
    u8 unk2;
    u8 unk3;
    u8 unk4;
    u8 unk5[11];
} Unk800A6CB0;

extern Unk800A6CB0 D_800A6CB0_defaultSaveName;

typedef struct {
    u8 unk0[0x180];
    s16 unk180;
    s16 unk182;
    u8 unk184[0x14];
    u8 unk198[0x10];
    u8 unk1A8[0x7A0 - 0x1A8];
} Unk80010720;

s32 Card_ClearSlots_80010720(Unk80010720 *slots) {
    s32 i;
    s32 j;
    s32 ofs;

    for (i = 0; i < 4; i++) {
        slots[i].unk180 = -1;
        slots[i].unk182 = 0;
        D_800A6CB0_defaultSaveName.unk4 = i + 0x6B;
        ofs = i * 0x7A0;
        for (j = 0; j < 0x10; j++) {
            *((j + ofs) + (u8 *)slots + 0x198) = ((u8 *)&D_800A6CB0_defaultSaveName)[j];
        }
    }
    return 0;
}
