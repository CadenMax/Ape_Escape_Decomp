#include "ctx.h"

typedef struct Struct80101E34 {
    u8 unk0[0x230];
    void *unk230;
} Struct80101E34;

extern u32 D_80100068_bgVtable;

Struct80101E34 *Banana_BgCreate_80101E34(Struct80101E34 *arg0) {
    arg0->unk230 = &D_80100068_bgVtable;
    return arg0;
}
