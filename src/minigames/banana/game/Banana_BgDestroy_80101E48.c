#include "ctx.h"

typedef struct {
    u8 pad0[0x230];
    u8 *vtable;                         // C++ vtable pointer (D_80100068_bgVtable)
} Obj;

extern u8 D_80100068_bgVtable[];
extern void func_80111D40(void);

void Banana_BgDestroy_80101E48(Obj *obj, s32 flags) {
    obj->vtable = D_80100068_bgVtable;
    if (flags & 1) {
        func_80111D40();
    }
}
