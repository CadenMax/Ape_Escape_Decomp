#include "ctx.h"

typedef struct {
    u8 pad0[0x5044];
    u8 *vtable;                         // C++ vtable pointer (D_801001A8_debugTextVtable)
} Obj;

extern u8 D_801001A8_debugTextVtable[];
extern void __builtin_delete(void);

void Banana_DebugTextDestroy_801070B0(Obj *obj, s32 flags) {
    obj->vtable = D_801001A8_debugTextVtable;

    if (flags & 1) {
        __builtin_delete();
    }
}
