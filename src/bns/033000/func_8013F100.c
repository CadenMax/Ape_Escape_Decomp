#include "ctx.h"

typedef struct AnimEntry {
    u16 unk0;
    u16 unk2;
} AnimEntry;

typedef struct Actor {
    u8 pad0[0x5C];
    u16 unk5C;
    u8 pad5E[0x7F - 0x5E];
    u8 unk7F;
    u8 pad80[0x88 - 0x80];
    AnimEntry *unk88;
} Actor;

extern void Obj_PlaySE_80055424(Actor *, int);

void func_8013F100(Actor *arg0) {
    if (arg0->unk5C == arg0->unk88[arg0->unk7F].unk0 + 5) {
        Obj_PlaySE_80055424(arg0, 0xB2);
    }
}
