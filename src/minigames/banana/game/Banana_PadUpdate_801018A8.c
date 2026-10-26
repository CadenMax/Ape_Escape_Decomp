#include "ctx.h"
#include "banana.h"

extern void Banana_PadCheckPort_801015A4(BananaPad *, s32);

void Banana_PadUpdate_801018A8(BananaPad *ps) {
    s32 i, j;
    s32 *t;
    u8 *f;

    for (i = 0; ; i++) {
        if (i >= 2) {
            return;
        }

        Banana_PadCheckPort_801015A4(ps, i);

        if (ps->connected[i] != 0 && ps->rx[i].status == 0) {
            j = 0;
            // ps->motor[i] and ps->motorTimer[i] as byte offsets: the bytes add the offset after the index, which
            // the array forms do not compile to
            f = (u8 *)ps + i * 2 + offsetof(BananaPad, motor);
            t = (s32 *)((u8 *)ps + i * 8 + offsetof(BananaPad, motorTimer));

            for (; j < 2; j++) {
                if (--*t < 0) {
                    *t = 0;
                    f[j] = 0;
                }

                t++;
            }

            ps->held[i] = ~((ps->rx[i].btn[0] << 8) | ps->rx[i].btn[1]);
            ps->rightStick[i].x = ps->rx[i].rx;
            ps->rightStick[i].y = ps->rx[i].ry;
            ps->leftStick[i].x = ps->rx[i].lx;
            ps->leftStick[i].y = ps->rx[i].ly;
        }
    }
}

// returns port i's right stick bytes (rx, ry)
u8 *Banana_PadGetRightStick_801019C4(BananaPad *ps, s32 i) {
    return &ps->rightStick[i].x;
}

// returns port i's left stick bytes (lx, ly)
u8 *Banana_PadGetLeftStick_801019D4(BananaPad *ps, s32 i) {
    return &ps->leftStick[i].x;
}

// returns port i's held buttons
u16 Banana_PadGetHeld_801019E4(BananaPad *ps, s32 i) {
    // index first: ps->held[i] adds the base the other way round
    return *(i + ps->held);
}
