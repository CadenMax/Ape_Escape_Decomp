#include "ctx.h"
#include "banana.h"
#include "mini3_libpad.h"

// Data other files use too (declared in their headers), defined in the file that owns it: the class's vtable, beside
// its key function (the destructor, the class's only virtual function).
BananaVtableSlot D_80100010_padVtable[] = {
    { 0 }, { 0, 0, (void (*)(void *, s32))Banana_PadDestroy_801014C0 },
};

void Banana_PadDestroy_801014C0(BananaPad *obj, s32 flags) {
    obj->vtable = D_80100010_padVtable;
    PadStopCom_80111DD4();

    if (flags & 1) {
        __builtin_delete(obj);
    }
}
