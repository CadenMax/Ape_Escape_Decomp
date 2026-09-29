#include "ctx.h"

typedef struct Anim {
    u16 unk0;
    u16 unk2;
} Anim;

typedef struct Actor {
    char unk00[0x5C];
    u16 unk5C;
    char unk5E[0x7F - 0x5E];
    u8 unk7F;
    char unk80[0x88 - 0x80];
    Anim *unk88;
} Actor;

extern void Obj_PlaySE_80055424(Actor *, s32);

void func_8013E004(Actor *arg0) {
    s32 temp;

    temp = arg0->unk5C - arg0->unk88[arg0->unk7F].unk0;
    if ((temp == 2) || (temp == 8)) {
        Obj_PlaySE_80055424(arg0, 0xB4);
    }
}
