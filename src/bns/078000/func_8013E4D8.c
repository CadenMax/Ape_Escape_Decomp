#include "ctx.h"

typedef struct {
    u8 unk0[0x9A];
    u16 unk9A;
    u16 unk9C;
    u16 unk9E;
} Entity;

typedef struct {
    u8 unk0[0x54];
    u8 unk54[0x54];
} Thing;

extern u32 D_800EC410;
extern Thing D_80141444[];

extern void func_800A3820(void *, s32, s32);
extern void func_800702E4(SVECTOR *, void *, s32, s32, s32);

void func_8013E4D8(Entity *arg0, s32 arg1) {
    SVECTOR sp18;
    SVECTOR sp20;

    if ((D_800EC410 & 3) == 0) {
        func_800A3820(&sp20, 0, 8);
        sp20.vx = arg0->unk9A;
        sp20.vy = arg0->unk9C;
        sp20.vz = arg0->unk9E;
        sp18 = sp20;
        func_800702E4(&sp18, D_80141444[arg1].unk0, 1, 0, 0);
        func_800702E4(&sp18, D_80141444[arg1].unk54, 1, 0, 0);
    }
}
