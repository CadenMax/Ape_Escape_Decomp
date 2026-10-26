#include "ctx.h"
#include "banana.h"

extern u8 D_80100068_bgVtable[];
extern void __builtin_delete(void);

void Banana_BgDestroy_80101E48(BananaBg *obj, s32 flags) {
    obj->vtable = D_80100068_bgVtable;

    if (flags & 1) {
        __builtin_delete();
    }
}
