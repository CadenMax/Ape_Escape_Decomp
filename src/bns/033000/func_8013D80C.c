#include "ctx.h"

typedef struct Sub {
    char pad0[0x20];
    u16 unk20;
} Sub;

typedef struct Obj {
    char pad0[0x5C];
    s16 unk5C;
    char pad5E[0x7F - 0x5E];
    s8 unk7F;
    s8 unk80;
    char pad81[0x88 - 0x81];
    Sub *unk88;
    char pad8C[0x94 - 0x8C];
    s16 unk94;
    char pad96[2];
    s16 unk98;
} Obj;

extern void func_800553EC(Obj *, s32, s32, s32);
extern void Obj_PlaySE_80055424(Obj *, s32);
extern void Obj_Countdown_800558AC(Obj *, s32);

void func_8013D80C(Obj *p) {
    s32 n;
    s32 temp;
    s32 v94;

    n = 1;
    p->unk80 = 4;
    p->unk7F = 8;
    temp = p->unk88->unk20;
    v94 = p->unk94 / 2;
    p->unk94 = v94;
    p->unk98 = p->unk98 / 2;
    p->unk5C = temp;
    func_800553EC(p, n, v94, temp);
    Obj_PlaySE_80055424(p, 0x98);
    Obj_PlaySE_80055424(p, 0xB4);
    Obj_Countdown_800558AC(p, 0x1F);
}
