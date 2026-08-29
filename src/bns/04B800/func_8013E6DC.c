#include "ctx.h"

typedef struct Unk88 {
    u16 unk0;
    u16 unk2;
} Unk88;

typedef struct Entity {
    u8 unk00[0x5C];
    u16 unk5C;
    u8 unk5E[0x7F - 0x5E];
    u8 unk7F;
    u8 unk80[0x88 - 0x80];
    Unk88 *unk88;
} Entity;

s32 func_8013E6DC(Entity *arg0) {
    return ((u32) ((arg0->unk5C - arg0->unk88[arg0->unk7F].unk0) - 9) < 0x17U) ^ 1;
}
