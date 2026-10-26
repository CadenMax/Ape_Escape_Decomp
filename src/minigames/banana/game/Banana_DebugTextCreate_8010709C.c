#include "ctx.h"
#include "banana.h"

extern u8 D_801001A8_debugTextVtable[];

BananaDebugText *Banana_DebugTextCreate_8010709C(BananaDebugText *self) {
    self->vtable = D_801001A8_debugTextVtable;
    return self;
}
