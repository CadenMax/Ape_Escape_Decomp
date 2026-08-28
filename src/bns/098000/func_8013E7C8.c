#include "ctx.h"

typedef struct Entity1 {
    u8 pad0[0x10];
    u16 unk10;
} Entity1;

typedef struct Entity {
    u8 pad0[0x5C];
    s16 unk5C;
    u8 pad5E[0x7F - 0x5E];
    s8 unk7F;
    s8 unk80;
    u8 pad81[0x88 - 0x81];
    Entity1 *unk88;
    u8 pad8C[0xB0 - 0x8C];
    s16 unkB0;
} Entity;

void func_8013E7C8(Entity *arg0) {
    arg0->unkB0 = 0x38;
    arg0->unk80 = 2;
    arg0->unk7F = 4;
    arg0->unk5C = arg0->unk88->unk10;
}
