#include "ctx.h"
#include "banana.h"

//  C++ constructor: vtable, three bzero'd members, zeroed fields; returns this.
//    The identical if/else arms (merged by cross-jumping) split the cse block so the
//    stores go through the returned copy in v0, as in the original.
BananaPad *Banana_PadCreate_80101450(BananaPad *obj) {
    BananaPad *r;

    obj->vtable = D_80100010_padVtable;
    bzero(obj->held, 4);
    bzero(obj->rx, 0x44);
    bzero(obj->motor, 4);
    r = obj;
    r->motorTimer[1][1] = 0;
    r->motorTimer[1][0] = 0;
    r->motorTimer[0][1] = 0;
    r->motorTimer[0][0] = 0;
    r->state[0] = BANANA_PAD_NONE;

    if (r) {
        r->state[1] = BANANA_PAD_NONE;
    } else {
        r->state[1] = BANANA_PAD_NONE;
    }

    return r;
}
