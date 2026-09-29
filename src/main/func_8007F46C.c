#include "ctx.h"

typedef struct Pad {
    u8 pad0[0x158];
    u32 unk158;
    u8 pad15C[0x4];
    u32 unk160;
} Pad;

typedef struct Unk800F4410 {
    u8 pad0[0x15C];
    s16 unk15C;
    s16 unk15E;
} Unk800F4410;

typedef struct Unk800EC2A0 {
    u8 pad0[0x148];
    s16 unk148;
} Unk800EC2A0;

extern Pad D_800E53E0;
extern Unk800F4410 D_800F4410;
extern Unk800EC2A0 D_800EC2A0_player;
extern s32 D_800BF030;
extern s32 D_800B2300[];

extern void Sound_PlaySE_800878D0(s32);

void func_8007F46C(void) {
    u32 pressed;
    s32 code;
    s32 i;

    pressed = D_800E53E0.unk158 & D_800E53E0.unk160;
    code = 0;
    if (pressed & 0x1000) {
        code = 1;
    }
    if (pressed & 0x4000) {
        code = 2;
    }
    if (pressed & 0x8000) {
        code = 3;
    }
    if (pressed & 0x2000) {
        code = 4;
    }
    if (pressed & 0x4) {
        code = 5;
    }
    if (pressed & 0x1) {
        code = 6;
    }
    if (pressed & 0x8) {
        code = 7;
    }
    if (pressed & 0x2) {
        code = 8;
    }
    if (code == 0) {
        return;
    }

    D_800BF030 = (D_800BF030 << 4) | code;
    for (i = 0; i < 5; i++) {
        if (D_800BF030 == D_800B2300[i]) {
            switch (i) {
            case 0:
                D_800F4410.unk15C = 0x31;
                break;
            case 1:
                D_800F4410.unk15E = 0x31;
                break;
            case 2:
                D_800F4410.unk15C = 0x63;
                break;
            case 3:
                D_800F4410.unk15E = 0x63;
                break;
            case 4:
                D_800EC2A0_player.unk148 = 0x37A;
                break;
            }
            Sound_PlaySE_800878D0(0xD);
            D_800BF030 = 0;
            return;
        }
    }
}
