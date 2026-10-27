#include "ctx.h"
#include "banana.h"
#include "mini3_libgpu.h"

extern void D_80100000_dispVtable();

void Banana_DispDestroy_80101060(BananaDisp *obj, s32 flags) {
    obj->vtable = D_80100000_dispVtable;
    DrawSync_8010886C(0);
    ResetGraph_801084F0(3);

    if (flags & 1) {
        __builtin_delete(obj);
    }
}
