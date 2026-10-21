#include "ctx.h"

typedef struct {
    u8 unk0;
    u8 unk1;
    u8 unk2;
    u8 unk3;
    u8 digit;                           // slot digit of "File1".. (disc font 0x6B = '1')
    u8 unk5[11];
} Unk800A6CB0;

extern Unk800A6CB0 D_800A6CB0_defaultSaveName;

typedef struct {
    u8 unk0[0x180];
    s16 room;                           // CardSlot.room
    s16 livesChipsPacked;                    // CardSlot.livesChipsPacked
    u8 unk184[0x14];
    u8 name[0x10];                      // CardSlot.name
    u8 unk1A8[0x7A0 - 0x1A8];
} Unk80010720;

s32 Card_ClearSlots_80010720(Unk80010720 *slots) {
    s32 i;
    s32 j;
    s32 ofs;

    for (i = 0; i < 4; i++) {
        slots[i].room = -1;
        slots[i].livesChipsPacked = 0;
        D_800A6CB0_defaultSaveName.digit = i + 0x6B;
        ofs = i * 0x7A0;

        for (j = 0; j < 0x10; j++) {
            *((j + ofs) + (u8 *)slots + 0x198) = ((u8 *)&D_800A6CB0_defaultSaveName)[j];
        }
    }

    return 0;
}
