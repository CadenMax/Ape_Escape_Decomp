#include "ctx.h"

typedef struct Struct80055D48 {
    s8 pad0[0x24];
    u16 unk24;
    s8 pad26[6];
    u16 unk2C;
    s8 pad2E[0x66];
    s16 unk94;
    s16 unk96;
    s16 unk98;
    s16 unk9A;
    s16 unk9C;
    s16 unk9E;
    s8 padA0[6];
    s16 unkA6;
} Struct80055D48;

typedef struct StructCam {
    s8 pad0[0x24];
    u16 unk24;
    s8 pad26[6];
    u16 unk2C;
} StructCam;

extern StructCam D_800EC2A0_player;
extern void func_80055544(Struct80055D48 *, s16 *, s16, s16);

void func_80056148(Struct80055D48 *arg0, s16 arg1) {
    s16 sp10[3];
    s16 dx;
    s16 dz;
    s16 r;

    dx = arg0->unk24 - arg0->unk9A;
    sp10[1] = 0;
    sp10[0] = dx;
    dz = arg0->unk2C - arg0->unk9E;
    sp10[2] = dz;
    r = arg0->unkA6;
    if (((dx * dx) + (dz * dz)) < (r * r)) {
        sp10[0] = arg0->unk24 - D_800EC2A0_player.unk24;
        sp10[1] = 0;
        sp10[2] = arg0->unk2C - D_800EC2A0_player.unk2C;
        func_80055544(arg0, sp10, arg1, 0);
        return;
    }
    arg0->unk94 = 0;
    arg0->unk98 = 0;
}
