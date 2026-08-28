#include "ctx.h"

typedef struct Entity {
    char pad0[0x5C];
    s16 unk5C;
    char pad5E[0x7F - 0x5E];
    u8 unk7F;
    u8 unk80;
    char pad81[0x88 - 0x81];
    u16 *unk88;
    char pad8C[0xB0 - 0x8C];
    s16 unkB0;
} Entity;

void func_8013E7F0(Entity *arg0) {
    arg0->unk80 = 6;
    arg0->unk7F = 0;
    arg0->unk5C = *arg0->unk88;
    arg0->unkB0 = 0x5B;
}
