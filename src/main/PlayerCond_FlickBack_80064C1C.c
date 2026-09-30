#include "ctx.h"
#include "pad.h"

extern Pad D_800E53E0;

s32 PlayerCond_FlickBack_80064C1C(void) {
    s32 i;
    s32 t;
    s32 index;

    index = D_800E53E0.head;
    for (i = 0; i < 10; i++) {
        t = i - 40;
        if (D_800E53E0.rightGesture[(index - t) % 40] == 0x40) {
            return 1;
        }
    }
}
