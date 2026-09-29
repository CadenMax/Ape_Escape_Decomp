#include "ctx.h"

typedef struct UnkSub8013F12C {
    char unk0[0x8];
    u16 unk8;
} UnkSub8013F12C;

typedef struct Unk8013F12C {
    char unk0[0x5C];
    s16 unk5C;
    char unk5E[0x21];
    s8 unk7F;
    s8 unk80;
    char unk81[0x7];
    UnkSub8013F12C *unk88;
    char unk8C[0x54];
    s32 unkE0;
} Unk8013F12C;

extern void Obj_PlaySE_80055424(Unk8013F12C *, s32);

void func_8013F12C(Unk8013F12C *arg0) {
    arg0->unk80 = 2;
    arg0->unk7F = 2;
    arg0->unk5C = arg0->unk88->unk8;
    Obj_PlaySE_80055424(arg0, 0x62);
    arg0->unkE0 &= ~1;
}
