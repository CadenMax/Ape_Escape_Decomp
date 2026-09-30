#include "ctx.h"
#include "pad.h"

extern Pad D_800E53E0;

s32 PlayerCond_FlickForward_80064B84(void) {
    s32 i;
    s32 t;
    s32 index;

    if (*(s32 *)0x1F800080 != 0) {
        return 0;
    }
    index = D_800E53E0.head;
    for (i = 0; i < 10; i++) {
        t = i - 40;
        if (D_800E53E0.rightGesture[(index - t) % 40] == 2) {
            return 1;
        }
    }
    return 0;
}
