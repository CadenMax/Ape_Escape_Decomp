#include "ctx.h"
#include "banana.h"

extern void D_80100000_dispVtable();
extern void DrawSync_8010886C(s32);
extern s32 ResetGraph_801084F0(s32 mode);
extern void __builtin_delete(BananaDisp *);

void Banana_DispDestroy_80101060(BananaDisp *obj, s32 flags) {
    obj->vtable = D_80100000_dispVtable;
    DrawSync_8010886C(0);
    ResetGraph_801084F0(3);

    if (flags & 1) {
        __builtin_delete(obj);
    }
}
