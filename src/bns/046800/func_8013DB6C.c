#include "ctx.h"

typedef struct SubStruct {
    char unk0[0xC];
    u16 unkC;
} SubStruct;

typedef struct Entity {
    char unk0[0x5C];
    s16 unk5C;
    char unk5E[0x7F - 0x5E];
    s8 unk7F;
    s8 unk80;
    char unk81[0x88 - 0x81];
    SubStruct *unk88;
    char unk8C[0xA8 - 0x8C];
    s16 unkA8;
    char unkAA[0xAE - 0xAA];
    s16 unkAE;
    char unkB0[0xE0 - 0xB0];
    u32 unkE0;
} Entity;

void func_8013DB6C(Entity *arg0) {
    arg0->unk80 = 2;
    arg0->unk7F = 3;
    arg0->unk5C = arg0->unk88->unkC;
    arg0->unkAE = 0;
    arg0->unkA8 = 0x108;
    arg0->unkE0 = arg0->unkE0 & 0xFFFEFFFF;
}
