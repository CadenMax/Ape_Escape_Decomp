#include "ctx.h"
#include "banana.h"

extern u8 D_80100010_padVtable[];
extern void PadStopCom_80111DD4(void);
extern void __builtin_delete(BananaPad *);

void Banana_PadDestroy_801014C0(BananaPad *obj, s32 flags) {
    obj->vtable = D_80100010_padVtable;
    PadStopCom_80111DD4();

    if (flags & 1) {
        __builtin_delete(obj);
    }
}
