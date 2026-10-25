#include "ctx.h"

typedef struct {
    u8 pad0[0x16C];
    u8 *vtable;                         // C++ vtable pointer (D_80100000_dispVtable)
} Obj;

extern u8 D_80100000_dispVtable[];
extern void DrawSync_8010886C(s32);
extern s32 ResetGraph_801084F0(s32 mode);
extern void __builtin_delete(Obj *);

void Banana_DispDestroy_80101060(Obj *obj, s32 flags) {
    obj->vtable = D_80100000_dispVtable;
    DrawSync_8010886C(0);
    ResetGraph_801084F0(3);

    if (flags & 1) {
        __builtin_delete(obj);
    }
}
