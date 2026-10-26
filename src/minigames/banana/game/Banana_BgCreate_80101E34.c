#include "ctx.h"
#include "banana.h"

extern u32 D_80100068_bgVtable;

BananaBg *Banana_BgCreate_80101E34(BananaBg *self) {
    self->vtable = &D_80100068_bgVtable;
    return self;
}
