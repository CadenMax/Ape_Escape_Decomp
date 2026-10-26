#include "ctx.h"
#include "banana.h"

extern BananaVtableSlot D_801000B8_dancerVtable[];

BananaDancer *Banana_DancerCreate_801022EC(BananaDancer *self) {
    self->vtable = D_801000B8_dancerVtable;
    return self;
}
