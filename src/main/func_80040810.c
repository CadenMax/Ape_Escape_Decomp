#include "ctx.h"

typedef struct Entry800B4DC0 {
    u8 pad0[0x14];
    u8 unk14[4];
} Entry800B4DC0;

typedef struct Struct800B4DC8 {
    u8 pad0[0x7B];
    u8 unk7B;
    u8 pad7C[0xE6 - 0x7C];
    s16 unkE6;
    s16 unkE8;
    s16 unkEA;
    u8 padEC[0x248 - 0xEC];
    s32 unk248;
} Struct800B4DC8;

extern s16 D_800B4DD8;
extern Entry800B4DC0 *D_800B4DC0;
extern Struct800B4DC8 *D_800B4DC8_curMonkey;

void func_80040810(void) {
    Struct800B4DC8 *p;
    s32 i;

    for (i = 0; i < D_800B4DD8; i++) {
        D_800B4DC0[i].unk14[D_800B4DC8_curMonkey->unk7B] = 0;
    }
    p = D_800B4DC8_curMonkey;
    p->unkEA = 0;
    p->unkE6 = -1;
    p->unk248 &= 0xF7FFFFFF;
}
