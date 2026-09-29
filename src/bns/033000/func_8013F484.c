#include "ctx.h"

typedef struct Ent {
    char pad0[0x28];
    s32 unk28;
    char pad2C[0x80 - 0x2C];
    s8 unk80;
    char pad81[0x94 - 0x81];
    s16 unk94;
    s16 unk96;
    s16 unk98;
    char pad9A[0xAA - 0x9A];
    s16 unkAA;
    char padAC[0xC2 - 0xAC];
    s16 unkC2;
    char padC4[0xC6 - 0xC4];
    s16 unkC6;
    char padC8[0xE0 - 0xC8];
    s32 unkE0;
} Ent;

extern void func_8013F300(Ent *, s16 *);
extern s16 func_80056C78(Ent *, s32, s32, s32);
extern void func_80030200(s16 *, s16 *);
extern void Obj_ApplyVelocity_80055510(Ent *);
extern s32 func_8013F3A4(Ent *);
extern void func_8013F100(Ent *);

void func_8013F484(Ent *arg0, s16 arg1, s16 arg2, s16 arg3) {
    s16 sp10[3];
    s16 sp18[3];
    s32 temp;
    s32 sum;
    s32 dist;

    func_8013F300(arg0, sp18);
    temp = func_80056C78(arg0, 0, 0, 0);
    sum = temp + 0x1F4;
    dist = (sum - arg0->unk28) >> 2;
    if (dist >= 0x33) {
        dist = 0x32;
    }
    arg0->unk96 = dist;
    sp10[0] = arg0->unkC2 - sp18[0];
    sp10[1] = 0;
    sp10[2] = arg0->unkC6 - sp18[2];
    if (sp10[0] * sp10[0] + sp10[2] * sp10[2] >= 0xE11) {
        func_80030200(sp10, sp10);
        arg0->unk94 = (sp10[0] * 15) >> 10;
        arg0->unk98 = (sp10[2] * 15) >> 10;
    } else {
        arg0->unk94 = sp10[0];
        arg0->unk98 = sp10[2];
    }
    Obj_ApplyVelocity_80055510(arg0);
    if (func_8013F3A4(arg0) != 0) {
        arg0->unk80 = 4;
        arg0->unkAA = 0;
        arg0->unkE0 |= 1;
    } else if (temp < arg0->unk28 - 0x1B4) {
        arg0->unk80 = 4;
        arg0->unkE0 &= ~1;
    }
    func_8013F100(arg0);
}
