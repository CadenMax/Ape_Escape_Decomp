#include "ctx.h"

typedef struct UnkB4DC0 {
    u8 pad0[0xB];
    u8 unkB;
    u8 padC[0xC];
} UnkB4DC0;

extern UnkB4DC0 *D_800B4DC0;
extern u8 *D_800B4DC8_curMonkey;

extern s32 func_8003388C(s16, s16);
extern s32 func_80037EAC(s16, s32);

void func_80038074(s16 arg0) {
    u8 *p;
    u8 *q;
    s32 i;
    s32 count;

    p = D_800B4DC8_curMonkey;
    i = 0x31;
    q = p + i;
    do {
        q[0x1DA] = 0;
        q--;
    } while (--i >= 0);
    count = D_800B4DC0[arg0].unkB;
    for (i = 0; i < count; i++) {
        if (func_80037EAC(arg0, func_8003388C(arg0, i)) == 0) {
            q = p + i;
            q[0x1DA] = 1;
        }
    }
}
