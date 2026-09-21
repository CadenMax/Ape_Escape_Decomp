#include "ctx.h"

typedef struct SubStruct {
    u16 unk0;
    u16 unk2;
} SubStruct;

typedef struct Entity {
    char unk0[0x5C];
    s16 unk5C;
    char unk5E[0x7F - 0x5E];
    u8 unk7F;
    s8 unk80;
    char unk81[0x88 - 0x81];
    SubStruct *unk88;
    char unk8C[0x8F - 0x8C];
    s8 unk8F;
    char unk90[0xE0 - 0x90];
    u32 unkE0;
} Entity;

void func_8013E4C4(Entity *arg0, u8 arg1) {
    arg0->unk7F = arg1;
    arg0->unk80 = 4;
    arg0->unk5C = arg0->unk88[arg0->unk7F].unk0;
    arg0->unkE0 = arg0->unkE0 & ~1;
    arg0->unk8F = 0;
}
