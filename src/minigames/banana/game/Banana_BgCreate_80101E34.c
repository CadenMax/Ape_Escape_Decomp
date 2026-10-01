#include "ctx.h"

typedef struct Struct80101E34 {
    u8 unk0[0x230];
    void *vtable;                       // C++ vtable pointer (D_80100068_bgVtable)
} Struct80101E34;

extern u32 D_80100068_bgVtable;

Struct80101E34 *Banana_BgCreate_80101E34(Struct80101E34 *self) {
    self->vtable = &D_80100068_bgVtable;
    return self;
}
