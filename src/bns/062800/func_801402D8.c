#include "ctx.h"

typedef struct Sub {
    char pad0[4];
    s16 unk4;
    char pad6[0x10 - 6];
    s16 unk10;
} Sub;

typedef struct Entity {
    char pad0[0x5C];
    s16 unk5C;
    char pad5E[0x7F - 0x5E];
    s8 unk7F;
    s8 unk80;
    u8 unk81;
    char pad82[0x88 - 0x82];
    Sub *unk88;
    char pad8C[0xE0 - 0x8C];
    u32 unkE0;
} Entity;

extern s32 D_80145D28;

void func_801402D8(Entity *e, s32 idx) {
    u32 temp;
    s32 flag;

    temp = e->unkE0;
    if ((temp >> 0x14) & 1) {
        e->unkE0 = temp & 0xFFEFFFFF;
        if (e->unk81 != 0) {
            e->unk80 = 9;
            e->unk7F = 1;
            flag = 1;
            e->unk5C = e->unk88->unk4;
            D_80145D28 = flag;
            return;
        }
        e->unk80 = 4;
        e->unk7F = 4;
        e->unk5C = e->unk88->unk10;
    }
}
