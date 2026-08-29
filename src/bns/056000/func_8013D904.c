#include "ctx.h"

typedef struct Entity {
    u8 pad00[0x5C];
    u16 unk5C;
    u8 pad5E[0x7F - 0x5E];
    u8 unk7F;
    u8 pad80[0x88 - 0x80];
    u16 *unk88;
    u8 pad8C[0xDD - 0x8C];
    u8 unkDD;
} Entity;

extern u32 D_800EC410;
extern void func_80052058(Entity *, s32);

void func_8013D904(Entity *e) {
    s32 anim;

    if (e->unk7F == 4) {
        anim = 0x9D;
    } else if ((e->unk7F == 0xA) && ((D_800EC410 % 6) < 3) &&
               ((*(u16 *)((u8 *)e->unk88 + e->unk7F * 4) + 0x14) < e->unk5C)) {
        anim = 0x9D;
    } else if ((e->unk7F == 6) || (e->unk7F == 0xC) || (e->unk7F == 8)) {
        anim = 0x9E;
    } else {
        anim = 9;
    }

    if (anim != e->unkDD) {
        func_80052058(e, anim);
        e->unkDD = anim;
    }
}
