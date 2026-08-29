#include "ctx.h"

typedef struct Unk88 {
    char pad0[0xC];
    u16 unkC;
} Unk88;

typedef struct Entity {
    char pad0[0x5C];
    s16 unk5C;
    char pad5E[0x7F - 0x5E];
    s8 unk7F;
    s8 unk80;
    char pad81[0x88 - 0x81];
    Unk88 *unk88;
} Entity;

extern void func_80052058(Entity *, int);

void func_8013FE4C(Entity *arg0) {
    func_80052058(arg0, 0x52);
    arg0->unk80 = 6;
    arg0->unk7F = 3;
    arg0->unk5C = arg0->unk88->unkC;
}
