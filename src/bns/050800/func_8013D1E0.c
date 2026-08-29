#include "ctx.h"

typedef struct EntityEntry {
    u16 unk0;
    u16 unk2;
} EntityEntry;

typedef struct Entity {
    u8 pad0[0x5C];
    u16 unk5C;
    u8 pad5E[0x21];
    u8 unk7F;
    u8 pad80[8];
    EntityEntry *unk88;
} Entity;

s32 func_8013D1E0(Entity *arg0) {
    return (u32)(arg0->unk5C - arg0->unk88[arg0->unk7F].unk0 - 9) >= 0x17;
}
