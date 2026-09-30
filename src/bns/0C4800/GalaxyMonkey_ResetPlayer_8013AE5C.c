#include "ctx.h"

typedef struct {
    u8 pad0[0xD];
    s8 unkD;
    u8 pad2[0x28 - 0xE];
    s32 unk28;
    u8 pad3[0x30 - 0x2C];
    s16 unk30;
    u8 pad4[0x38 - 0x32];
} StructA;

typedef struct {
    u8 pad0[0x54];
    s32 unk54;
    u8 pad1[0x74 - 0x58];
} StructB;

extern StructA D_8013FC48[];
extern StructB D_8013FDB0_ships[];

void GalaxyMonkey_ResetPlayer_8013AE5C(s32 player) {
    StructA *a;
    StructB *b;

    a = &D_8013FC48[player];
    a->unkD = 0;
    b = &D_8013FDB0_ships[player];
    b->unk54 = 0;
    a->unk30 = 3;
    a->unk28 = 0;
}
