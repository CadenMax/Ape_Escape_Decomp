#include "ctx.h"

typedef struct Sub {
    char pad0[8];
    u16 unk8;
} Sub;

typedef struct Obj {
    char pad0[0x5C];
    s16 unk5C;
    char pad5E[0x7F - 0x5E];
    s8 unk7F;
    s8 unk80;
    char pad81[0x88 - 0x81];
    Sub *unk88;
} Obj;

extern void Obj_PlaySE_80055424(Obj *, int);

void func_80140060(Obj *arg0) {
    arg0->unk80 = 2;
    arg0->unk7F = 2;
    arg0->unk5C = arg0->unk88->unk8;
    Obj_PlaySE_80055424(arg0, 0x62);
}
