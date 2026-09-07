#include "ctx.h"

typedef struct Entity {
    char pad0[0x5C];
    s16 unk5C;
    char pad5E[0x7F - 0x5E];
    s8 unk7F;
    s8 unk80;
    char pad81[0x88 - 0x81];
    u16 *unk88;
} Entity;

void func_8014006C(Entity *arg0) {
    arg0->unk80 = 2;
    arg0->unk7F = 0;
    arg0->unk5C = *arg0->unk88;
}
