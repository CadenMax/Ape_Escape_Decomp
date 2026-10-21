#include "ctx.h"

typedef struct {
    u8 pad0[0x70];
    u8 *vtable;                         // C++ vtable pointer (D_80100010_padVtable)
} Obj;

extern u8 D_80100010_padVtable[];
extern void PadStopCom_80111DD4(void);
extern void __builtin_delete(Obj *);

void Banana_PadDestroy_801014C0(Obj *obj, s32 flags) {
    obj->vtable = D_80100010_padVtable;
    PadStopCom_80111DD4();

    if (flags & 1) {
        __builtin_delete(obj);
    }
}
