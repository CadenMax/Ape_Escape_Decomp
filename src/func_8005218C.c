#include "ctx.h"

typedef struct Vec8 {
    s16 vx, vy, vz, pad;
} Vec8;

typedef struct Struct8005218C {
    char unk00[0x24];
    s16 unk24;
    s16 unk26;
    s16 unk28;
    s16 unk2A;
    s16 unk2C;
    char unk2E[0xDC - 0x2E];
    u8 unkDC;
} Struct8005218C;

extern void func_800A3820(void *, s32, s32);
extern void func_80083B78(s32, void *, s32, s32);
extern s8 D_800AF3E0[][4];

void func_8005218C(Struct8005218C *arg0) {
    Vec8 sp10;
    Vec8 sp18;
    s32 i;
    s32 d;
    s32 end;
    s32 three;

    func_800A3820(&sp18, 0, 8);
    sp18.vx = arg0->unk24;
    sp18.vy = arg0->unk28 - 0x32;
    sp18.vz = arg0->unk2C;
    sp10 = sp18;
    if (arg0->unkDC == 0x63) {
        return;
    }
    for (i = 0; i < 4; i++) {
        d = D_800AF3E0[arg0->unkDC][i];
        end = -1;
        three = 3;
        if (d == end) {
            return;
        }
        if (d != 0) {
            func_80083B78(d, &sp10, 3, 0);
            if (d == three) {
                func_80083B78(3, &sp10, 3, 0);
            }
        } else {
            func_80083B78(3, &sp10, 3, 1);
        }
    }
}
