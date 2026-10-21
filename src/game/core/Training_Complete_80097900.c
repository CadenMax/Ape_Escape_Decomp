#include "ctx.h"
#include "game.h"

extern Game D_800EC410_game;
extern u8 D_800B3980_trainingBits[];
extern s32 D_800DFE8C_trainingDone;

extern void Gadget_Give_8007B3B8(s32);

s32 Training_Complete_80097900(void) {
    D_800DFE8C_trainingDone |= 1 << D_800B3980_trainingBits[D_800EC410_game.room - 0x5C];

    switch (D_800EC410_game.room) {
    case 92:
        Gadget_Give_8007B3B8(4);
        break;
    case 93:
        Gadget_Give_8007B3B8(8);
        break;
    case 94:
        Gadget_Give_8007B3B8(0x10);
        break;
    case 95:
        Gadget_Give_8007B3B8(0x20);
        break;
    case 96:
        Gadget_Give_8007B3B8(0x40);
        break;
    case 97:
        Gadget_Give_8007B3B8(0x80);
        break;
    case 98:
        Gadget_Give_8007B3B8(1);
        break;
    }

    return 0;
}
