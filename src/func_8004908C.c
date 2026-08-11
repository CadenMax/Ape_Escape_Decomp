#include "ctx.h"

typedef struct Struct8004908C {
    u8 pad0[0xA];
    s16 unkA;
    s16 unkC;
    s16 unkE;
    u8 pad10[0x20];
    u8 unk30;
    u8 pad31[3];
    u8 unk34;
    u8 unk35;
    u8 unk36;
    u8 unk37;
    u8 pad38[8];
    s32 unk40;
    s32 unk44;
} Struct8004908C;

typedef struct Scratch8004908C {
    s16 unk0;
    s16 unk2;
    s16 unk4;
} Scratch8004908C;

extern s32 func_80030200(SVECTOR *arg0, SVECTOR *arg1);
extern s32 func_800303E0(s32 arg0);
extern s16 func_80043420(s32 arg0, s32 arg1, s32 arg2);

void func_8004908C(Struct8004908C *arg0, s32 arg1) {
    SVECTOR sp10;
    Scratch8004908C *sc;
    s32 var_s0;
    s16 temp_s0;
    s16 temp_v0;

    sc = (Scratch8004908C *)0x1F800000;
    sp10.vx = sc->unk0 - arg0->unkA;
    sp10.vy = 0;
    sp10.vz = sc->unk4 - arg0->unkE;
    var_s0 = func_800303E0(func_80030200(&sp10, &sp10));
    if (var_s0 >= 0x41) {
        var_s0 = 0x40;
    }
    temp_s0 = func_80043420(arg0->unkA + ((sp10.vx * var_s0) >> 10), arg0->unkC,
                            arg0->unkE + ((sp10.vz * var_s0) >> 10));
    temp_v0 = func_80043420(arg0->unkA + ((sp10.vx * var_s0) >> 11), arg0->unkC,
                            arg0->unkE + ((sp10.vz * var_s0) >> 11));
    if (temp_s0 < sc->unk2 - 0x100 || temp_v0 < sc->unk2 - 0x100) {
        if (arg1 != 0 && arg0->unk34 == 0) {
            arg0->unk40 = arg0->unk44;
        }
        arg0->unk37 = 0;
        if (arg0->unk36 < 0xFF) {
            arg0->unk36++;
        }
        arg0->unk35 = 6;
    } else {
        if (arg0->unk35 == 0) {
            arg0->unk36 = 0;
        }
        if (arg0->unk30 == 0) {
            if (arg0->unk37 < 0xFF) {
                arg0->unk37++;
            }
        }
    }
}
