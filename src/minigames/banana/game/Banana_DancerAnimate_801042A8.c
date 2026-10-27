// These are declared below as this file's shipped code needs them, not from their headers.
#define DECLARES_memset
#include "ctx.h"
#include "banana.h"

// Declared as taking 3 arguments (Sony's declaration in libc.h: void *memset()): the shipped code in this file needs
// it.
extern void *memset(void *, s32, s32);

void Banana_DancerAnimate_801042A8(BananaDancer *obj) {
    u8 buf[4];
    s32 i;
    memset(buf, 0, 4);

    for (i = 0; i < 6; i++) {
        obj->off[i].x = 0;
        obj->off[i].y = 0;
    }

    Banana_DancerArmUpdate_801046C4(obj, 0);
    Banana_DancerArmUpdate_801046C4(obj, 1);

    switch (obj->move) {
    case 1:
        Banana_DancerLiftFoot_8010415C(obj, 0, buf);
        Banana_DancerBounce_80103E5C(obj);
        break;
    case 2:
        Banana_DancerLiftFoot_8010415C(obj, 1, buf);
    case 0:
        Banana_DancerBounce_80103E5C(obj);
        break;
    case 3:
        Banana_DancerJump_80103F58(obj, 0, buf);
        break;
    }
}
