#include "ctx.h"

typedef struct {
    u8 pad0[0x812C];
    u16 unk812C;
} Struct800EC410;

typedef struct {
    u8 pad0[0xE8];
    s16 unkE8;
    s16 unkEA;
    u8 padEC[0x4];
    u8 unkF0;
} Struct800EC2A0;

typedef struct {
    u8 pad0[0x14];
    s16 unk14;
    s16 unk16;
} Struct800F4E70;

extern Struct800EC410 D_800EC410;
extern Struct800EC2A0 D_800EC2A0;
extern Struct800F4E70 D_800F4E70;

extern void func_8005E45C(s32);

void func_8005E720(s32 arg0) {
    s32 temp;

    if ((arg0 != 0) && (D_800EC410.unk812C != 0x20) && (D_800EC410.unk812C != 0x1F)) {
        temp = D_800EC2A0.unkE8 - arg0;
        if (temp >= 0) {
            D_800EC2A0.unkE8 = temp;
        } else {
            D_800EC2A0.unkE8 = 0;
        }
        func_8005E45C(1);
        D_800F4E70.unk14 = arg0;
        D_800F4E70.unk16 = 0xC;
        D_800EC2A0.unkEA = 0x3C;
        D_800EC2A0.unkF0 = 1;
    }
}
