// These are declared below as this file's shipped code needs them, not from their headers.
#define DECLARES_bzero
#include "ctx.h"
#include "banana.h"

// Declared as returning void and taking argument 1 as void * (Sony's declaration in libc.h: void *bzero(u8 *, int)):
// the shipped code in this file needs it.
extern void bzero(void *, s32);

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
    r->state[0] = 0;

    if (r) {
        r->state[1] = 0;
    } else {
        r->state[1] = 0;
    }

    return r;
}
