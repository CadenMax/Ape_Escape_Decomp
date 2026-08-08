#include "ctx.h"

typedef struct UnkA {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    s16 unkA;
} UnkA;

typedef struct Struct800516F8 {
    s8 pad0[0x10];
    void *unk10;
    s8 pad14[0x60];
    UnkA *unk74[2];
} Struct800516F8;

typedef struct Struct800F47F0 {
    s8 pad0[0x14];
    s16 unk14;
    s16 unk16;
    s16 unk18;
    s16 unk1A;
    s16 unk1C;
    s16 unk1E;
} Struct800F47F0;

extern Struct800F47F0 D_800F47F0[];
extern void func_800300D0(Struct800F47F0 *, void *, UnkA *);

void func_80051640(Struct800516F8 *arg0, s32 arg1, s32 arg2, UnkA *arg3) {
    Struct800F47F0 *p;

    p = &D_800F47F0[arg1];
    if (arg2 == -1) {
        arg3->unk0 = p->unk14;
        arg3->unk2 = p->unk18;
        arg3->unk4 = p->unk1C;
        return;
    }
    func_800300D0(p, (u8 *)arg0->unk10 + arg2 * 8, arg3);
    arg3->unk0 += p->unk14;
    arg3->unk2 += p->unk18;
    arg3->unk4 += p->unk1C;
}
