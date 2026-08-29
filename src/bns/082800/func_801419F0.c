#include "ctx.h"

typedef struct Entity {
    char pad0[0x5C];
    /* 0x5C */ u16 unk5C;
    char pad5E[0x7F - 0x5E];
    /* 0x7F */ u8 unk7F;
    /* 0x80 */ u8 unk80;
    char pad81[0x88 - 0x81];
    /* 0x88 */ u16 *unk88;
    char pad8C[0xA8 - 0x8C];
    /* 0xA8 */ s16 unkA8;
    char padAA[0xE0 - 0xAA];
    /* 0xE0 */ s32 unkE0;
} Entity;

void func_801419F0(Entity *arg0) {
    arg0->unk80 = 3;
    arg0->unk7F = 0;
    arg0->unk5C = *arg0->unk88;
    arg0->unkA8 = 0;
    arg0->unkE0 |= 0x10000;
}
