#include "ctx.h"
#include "banana.h"

BananaBg *Banana_BgCreate_80101E34(BananaBg *self) {
    self->vtable = &D_80100068_bgVtable;
    return self;
}
