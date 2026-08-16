#include "ctx.h"

typedef struct UnkA {
    s8 pad0[8];
    s16 unk8;
    s16 unkA;
} UnkA;

typedef struct Struct800516F8 {
    s8 pad0[0x74];
    UnkA *unk74[2];
} Struct800516F8;

extern void func_80051640(Struct800516F8 *, s32, s32, UnkA *);

void func_800516F8(Struct800516F8 *arg0) {
    s32 i;
    UnkA *p;

    for (i = 0; i < 2; i++) {
        p = arg0->unk74[i];
        if (p == 0) {
            break;
        }
        func_80051640(arg0, p->unk8, p->unkA, p);
    }
}
