#include "ctx.h"

typedef struct Unk8013EBBC {
    u8 unk00[0x44];
    u16 unk44;
    u16 unk46;
    s16 unk48;
    s16 unk4A;
} Unk8013EBBC;

extern void func_8006D5A8(s16 *);
extern void func_80058240(Unk8013EBBC *, s16, s16, s16, s32, s32, s32);

void func_8013EBBC(Unk8013EBBC *arg0, s16 arg1, s16 arg2, s16 arg3) {
    s16 sp[3];

    sp[0] = arg1;
    sp[1] = arg2;
    sp[2] = arg3;
    func_8006D5A8(sp);
    func_80058240(arg0, (s16)(arg0->unk44 + 0x32), sp[0], sp[1], (s32)sp[2], (s32)arg0->unk48, (s32)arg0->unk4A);
}
