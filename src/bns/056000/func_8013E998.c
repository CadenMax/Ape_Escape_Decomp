#include "ctx.h"

typedef struct AnimEntry {
    u16 unk0;
    u16 unk2;
} AnimEntry;

typedef struct Entity {
    char pad0[0x5C];
    u16 unk5C;
    char pad5E[0x7F - 0x5E];
    u8 unk7F;
    char pad80[0x88 - 0x80];
    AnimEntry *unk88;
} Entity;

s32 func_8013E998(Entity *arg0) {
    return ((u32)((u32)arg0->unk5C - arg0->unk88[arg0->unk7F].unk0 - 9) < 0x17U) ^ 1;
}
