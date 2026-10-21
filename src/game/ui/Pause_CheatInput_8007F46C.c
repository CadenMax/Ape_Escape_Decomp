#include "ctx.h"
#include "pad.h"
#include "player.h"

typedef struct Unk800F4410 {
    u8 pad0[0x15C];
    s16 slingFlashMax;                  // Game.slingFlashMax (gameHi +0x15C = Game +0x815C)
    s16 slingGuidedMax;                 // Game.slingGuidedMax (gameHi +0x15E = Game +0x815E)
} Unk800F4410;

extern Pad D_800E53E0_pad;
extern Unk800F4410 D_800F4410_gameHi;
extern Player D_800EC2A0_player;
extern s32 D_800BF030_cheatHistory;
extern s32 D_800B2300_cheatCodes[];

extern void Sound_PlaySE_800878D0(s32);

void Pause_CheatInput_8007F46C(void) {
    u32 pressed;
    s32 code;
    s32 i;

    pressed = D_800E53E0_pad.held & D_800E53E0_pad.changed;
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

    D_800BF030_cheatHistory = (D_800BF030_cheatHistory << 4) | code;

    for (i = 0; i < 5; i++) {
        if (D_800BF030_cheatHistory == D_800B2300_cheatCodes[i]) {
            switch (i) {
            case 0:
                D_800F4410_gameHi.slingFlashMax = 0x31;
                break;
            case 1:
                D_800F4410_gameHi.slingGuidedMax = 0x31;
                break;
            case 2:
                D_800F4410_gameHi.slingFlashMax = 0x63;
                break;
            case 3:
                D_800F4410_gameHi.slingGuidedMax = 0x63;
                break;
            case 4:
                D_800EC2A0_player.idleTimer = 0x37A;
                break;
            }

            Sound_PlaySE_800878D0(0xD);
            D_800BF030_cheatHistory = 0;
            return;
        }
    }
}
