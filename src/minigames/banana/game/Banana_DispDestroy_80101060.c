#include "ctx.h"
#include "banana.h"
#include "mini3_libgpu.h"

// Data other files use too (declared in their headers), defined in the file that owns it: the class's vtable, beside
// its key function (the destructor, the class's only virtual function).
BananaVtableSlot D_80100000_dispVtable[] = {
    { 0 }, { 0, 0, (void (*)(void *, s32))Banana_DispDestroy_80101060 },
};

void Banana_DispDestroy_80101060(BananaDisp *obj, s32 flags) {
    obj->vtable = D_80100000_dispVtable;
    DrawSync_8010886C(0);
    ResetGraph_801084F0(3);

    if (flags & 1) {
        __builtin_delete(obj);
    }
}
