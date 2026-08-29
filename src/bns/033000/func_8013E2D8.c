#include "ctx.h"

typedef struct Unk88 {
    char pad[0x14];
    u16 unk14;
} Unk88;

typedef struct Entity {
    char pad0[0x5C];
    s16 unk5C;
    char pad5E[0x7F - 0x5E];
    u8 unk7F;
    u8 unk80;
    u8 unk81;
    char pad82[0x88 - 0x82];
    Unk88 *unk88;
    char pad8C[0xCF - 0x8C];
    u8 unkCF;
} Entity;

extern void func_8013E284(Entity *);

void func_8013E2D8(Entity *arg0) {
    if (arg0->unkCF == 4) {
        arg0->unk80 = 5;
        arg0->unk7F = 5;
        arg0->unk5C = arg0->unk88->unk14;
        arg0->unk81 = 0;
        arg0->unkCF = 0;
        func_8013E284(arg0);
    }
}
