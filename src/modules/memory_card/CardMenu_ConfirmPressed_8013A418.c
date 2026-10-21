#include "ctx.h"
#include "pad.h"

extern s16 D_8013AF8E_fadeState;
extern Pad D_800E53E0_pad;

s32 CardMenu_ConfirmPressed_8013A418(void) {
    if (D_8013AF8E_fadeState != 1) {
        return 0;
    }

    return (D_800E53E0_pad.changed & D_800E53E0_pad.held & 0x60) != 0;
}
