#include "ctx.h"

typedef struct SubA {
    s16 unk0;
    u16 unk2;
} SubA;

typedef struct EntityA {
    char pad0[0x24];
    u16 unk24;
    char pad26[0x2C - 0x26];
    u16 unk2C;
    char pad2E[0x74 - 0x2E];
    SubA *unk74;
} EntityA;

extern void func_8006AC50(void *, s32, s32);

void func_801404A4(EntityA *arg0, s32 arg1) {
    u16 sp[3];
    SubA *p;

    p = arg0->unk74;
    sp[0] = arg0->unk24;
    sp[1] = p->unk2 + 0xF0;
    sp[2] = arg0->unk2C;
    func_8006AC50(sp, 2, arg1 != 0);
}
