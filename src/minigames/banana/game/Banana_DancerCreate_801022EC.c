#include "ctx.h"
#include "banana.h"

// Data other files use too (declared in their headers), defined in the file that owns it.
BananaVtableSlot D_801000B8_dancerVtable[] = {
    { 0 }, { 0, 0, (void (*)(void *, s32))Banana_DancerDestroy_80102300 },
};

BananaDancer *Banana_DancerCreate_801022EC(BananaDancer *self) {
    self->vtable = D_801000B8_dancerVtable;
    return self;
}
