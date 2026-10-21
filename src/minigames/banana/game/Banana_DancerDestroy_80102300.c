#include "ctx.h"

typedef struct {
    u8 pad0[0x24C];
    u8 *vtable;                         // C++ vtable pointer (D_801000B8_dancerVtable)
} Obj;

extern u8 D_801000B8_dancerVtable[];
extern void __builtin_delete(void);

void Banana_DancerDestroy_80102300(Obj *obj, s32 flags) {
    obj->vtable = D_801000B8_dancerVtable;

    if (flags & 1) {
        __builtin_delete();
    }
}
