#include "ctx.h"
#include "banana.h"

void Banana_DancerSetMove_80104234(BananaDancer *d, u8 move) {
    s32 one;

    one = 1;
    // volatile: makes the switch reload move from d instead of using the u8 argument; needed for the byte match
    *(volatile u8 *)&d->move = move;
    switch (d->move) {
    case 0:
        d->lift[0].mode = BANANA_LIFT_IDLE;
        d->lift[1].mode = BANANA_LIFT_IDLE;
        d->jumpMode = BANANA_JUMP_IDLE;
        return;
    case BANANA_MOVE_LIFT_FOOT0:
        d->lift[0].mode = one;
        return;
    case BANANA_MOVE_LIFT_FOOT1:
        d->lift[1].mode = one;
        return;
    case BANANA_MOVE_JUMP:
        d->jumpMode = one;
        return;
    }
}
