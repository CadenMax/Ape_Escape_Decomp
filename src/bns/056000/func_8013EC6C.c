#include "ctx.h"

typedef struct SubStruct {
    u8 pad0[0x14];
    u16 unk14;
} SubStruct;

typedef struct Entity {
    u8 pad0[0x50];
    u32 unk50;
    u8 pad54[0x5C - 0x54];
    s16 unk5C;
    u8 pad5E[0x7F - 0x5E];
    s8 unk7F;
    u8 unk80;
    u8 pad81[0x88 - 0x81];
    SubStruct *unk88;
    u8 pad8C[0xCE - 0x8C];
    s8 unkCE;
} Entity;

extern void func_80052600(Entity *);
extern void func_80052884(Entity *);

void func_8013EC6C(Entity *arg0) {
    if ((arg0->unk80 != 1) && ((arg0->unk50 >> 0x1C) == 0xB)) {
        arg0->unkCE = 3;
        arg0->unk7F = 5;
        arg0->unk5C = arg0->unk88->unk14;
        func_80052600(arg0);
        func_80052884(arg0);
    }
}
