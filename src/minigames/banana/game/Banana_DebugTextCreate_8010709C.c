#include "ctx.h"
#include "banana.h"

BananaDebugText *Banana_DebugTextCreate_8010709C(BananaDebugText *self) {
    self->vtable = D_801001A8_debugTextVtable;
    return self;
}
