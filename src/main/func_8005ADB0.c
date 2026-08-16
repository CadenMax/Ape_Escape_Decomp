#include "ctx.h"

typedef struct Struct800B90F0 {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    u8  unk6[0x18];
} Struct800B90F0;

typedef struct Struct800EC410 {
    u8 pad0[0x8134];
    u8 unk8134;
} Struct800EC410;

extern Struct800B90F0 D_800B90F0[0x40];
extern Struct800EC410 D_800EC410;
extern s16 D_800AFB00;
extern s16 D_800AFB02;
extern s16 D_800AFB04;

s32 func_8005ADB0(void) {
    s32 i;

    for (i = 0; i < 0x40; i++) {
        D_800B90F0[i].unk0 = -1;
        D_800B90F0[i].unk2 = -1;
        D_800B90F0[i].unk4 = -1;
    }
    if (D_800EC410.unk8134 != 2) {
        D_800AFB00 = 0;
        D_800AFB02 = 0;
        D_800AFB04 = 0;
    }
    return 0;
}
