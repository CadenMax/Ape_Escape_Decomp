#include "ctx.h"

typedef struct Unk8013F3A4 {
    char pad0[0x28];
    s32 unk28;
} Unk8013F3A4;

extern s32 D_800EC2C4;
extern s32 D_800EC2C8;
extern s32 D_800EC2CC;

extern void func_8013F300(Unk8013F3A4 *, s16 *);

s32 func_8013F3A4(Unk8013F3A4 *arg0) {
    s16 sp[4];
    s32 a, b, c;
    s32 t;
    s32 ret;

    func_8013F300(arg0, sp);
    ret = 0;
    a = D_800EC2C4 - sp[0];
    if (a >= 0 ? (a < 0x80) : ((sp[0] - D_800EC2C4) < 0x80)) {
        t = D_800EC2C8 + 0x1F4;
        b = t - arg0->unk28;
        if (b >= 0 ? (b < 0x80) : ((arg0->unk28 - t) < 0x80)) {
            c = D_800EC2CC - sp[2];
            if (c >= 0 ? (c < 0x80) : ((sp[2] - D_800EC2CC) < 0x80)) {
                ret = 1;
            }
        }
    }
    return ret;
}
