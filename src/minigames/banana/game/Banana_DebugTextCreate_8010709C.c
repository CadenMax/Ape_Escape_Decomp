#include "ctx.h"

extern u8 D_801001A8_debugTextVtable[];

typedef struct Struct8010709C {
    u8 unk0[0x5044];
    u8 *vtable;                         // C++ vtable pointer (D_801001A8_debugTextVtable)
} Struct8010709C;

Struct8010709C *Banana_DebugTextCreate_8010709C(Struct8010709C *self) {
    self->vtable = D_801001A8_debugTextVtable;
    return self;
}
