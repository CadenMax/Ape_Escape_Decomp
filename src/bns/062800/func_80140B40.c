#include "ctx.h"

typedef struct Actor {
    char unk00[0x24];
    u16 unk24;
    u16 unk26;
    u16 unk28;
    u16 unk2A;
    u16 unk2C;
    char unk2E[0xCB - 0x2E];
    s8 unkCB;
} Actor;

extern u16 D_800AE9D0;
extern u32 D_800EC410;
extern u8 D_801449E4;

extern void func_800A3820(void *, s32, s32);
extern void Obj_PlaySE_80055424(Actor *, s32);
extern void func_8013D54C(s32, s32, SVECTOR *, SVECTOR *, s32);
extern void func_8006B5D0(s32, s32, s32);
extern void func_80070310(SVECTOR *, u8 *);

void func_80140B40(Actor *arg0) {
    SVECTOR sp18;
    SVECTOR sp20;
    u16 temp;

    func_800A3820(&sp20, 0, 8);
    sp20.vx = arg0->unk24;
    sp20.vy = arg0->unk28;
    temp = D_800AE9D0 * 5 + 1;
    D_800AE9D0 = temp;
    sp20.vz = arg0->unk2C;
    sp18 = sp20;
    if (((temp >> 8) & 0xF) == 0) {
        Obj_PlaySE_80055424(arg0, 0x5B);
        func_8013D54C(2, arg0->unkCB, &sp18, &sp18, 0);
    }
    if (D_800EC410 % 10 == 0) {
        func_8006B5D0(sp18.vx, sp18.vy, sp18.vz);
        func_80070310(&sp18, &D_801449E4);
    }
}
