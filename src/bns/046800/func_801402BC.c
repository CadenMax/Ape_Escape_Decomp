#include "ctx.h"

typedef struct Entity {
    char unk00[0x24];
    s32 unk24;
    s32 unk28;
    s32 unk2C;
    char unk30[0x5C - 0x30];
    s16 unk5C;
    char unk5E[0x7F - 0x5E];
    s8 unk7F;
    s8 unk80;
    char unk81[0x88 - 0x81];
    u16 *unk88;
    char unk8C[0x9A - 0x8C];
    s16 unk9A;
    s16 unk9C;
    s16 unk9E;
    char unkA0[0xE0 - 0xA0];
    u32 unkE0;
} Entity;

extern s32 Player_WithinXZ_80057114(s32 x, s32 z, s32 r);

void func_801402BC(Entity *e) {
    if (Player_WithinXZ_80057114(e->unk9A, e->unk9E, 0xA00) == 0) {
        if ((e->unkE0 >> 2) & 1) {
            u16 tmp;

            e->unk80 = 1;
            e->unk7F = 0;
            tmp = *e->unk88;
            e->unk24 = e->unk9A;
            e->unk28 = e->unk9C + 0x100;
            e->unk2C = e->unk9E;
            e->unk5C = tmp;
        }
    }
}
