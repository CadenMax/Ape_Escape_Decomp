#include "ctx.h"

typedef struct SubStruct {
    u8 unk00[0x24];
    u16 unk24;
} SubStruct;

typedef struct Entity {
    u8 unk00[0x5C];
    s16 unk5C;
    u8 unk5E[0x7F - 0x5E];
    s8 unk7F;
    s8 unk80;
    u8 unk81[0x88 - 0x81];
    SubStruct *unk88;
} Entity;

void func_8013E804(Entity *arg0) {
    arg0->unk80 = 4;
    arg0->unk7F = 9;
    arg0->unk5C = arg0->unk88->unk24;
}
