#include "ctx.h"

typedef struct Actor {
    char unk00[0x28];
    s32 unk28;
    char unk2C[0x96 - 0x2C];
    s16 unk96;
    s16 unk98;
    s16 unk9A;
    s16 unk9C;
    char unk9E[0xAA - 0x9E];
    s16 unkAA;
} Actor;

extern s32 D_800EC2C8;
extern void func_80055A08(Actor *, s32);
extern s32 func_8002FB70(s32);
extern void func_8013D968(s32 *, s32, s32);
extern void func_8013D9A4(Actor *, s32, s32);

void func_8013DAD8(Actor *arg0) {
    s32 sp10;
    s32 temp_s0;

    sp10 = D_800EC2C8 - arg0->unk28;
    func_80055A08(arg0, 8);
    temp_s0 = (func_8002FB70(arg0->unkAA) * 200) >> 12;
    func_8013D968(&sp10, 5, -5);
    func_8013D9A4(arg0, sp10, arg0->unk9C + arg0->unk96 + temp_s0);
}
