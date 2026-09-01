#include "ctx.h"

typedef struct Actor {
    u8 pad[0x9A];
    s16 unk9A;
    s16 unk9C;
    s16 unk9E;
} Actor;

extern u32 D_800EC410;
extern u8 D_80144418[];

extern void func_800A3820(void *dst, s32 val, s32 len);
extern void func_800702E4(SVECTOR *arg0, void *arg1, s32 arg2, s32 arg3, s32 arg4);

void func_8013FE00(Actor *arg0, s32 arg1) {
    SVECTOR sp18;
    SVECTOR sp20;

    if ((D_800EC410 & 3) == 0) {
        func_800A3820(&sp20, 0, 8);
        sp20.vx = arg0->unk9A;
        sp20.vy = arg0->unk9C;
        sp20.vz = arg0->unk9E;
        sp18 = sp20;
        func_800702E4(&sp18, &D_80144418[arg1 * 0xA8], 1, 0, 0);
        func_800702E4(&sp18, &D_80144418[arg1 * 0xA8 + 0x54], 1, 0, 0);
    }
}
