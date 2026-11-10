// These are declared below as this file's shipped code needs them, not from their headers.
#define DECLARES___builtin_delete
#include "ctx.h"
#include "banana.h"

// Declared as taking no arguments (banana.h declares `void __builtin_delete(void *)`): the shipped code in this file
// needs it.
extern void __builtin_delete(void);

// Data other files use too (declared in their headers), defined in the file that owns it: the class's vtable, beside
// its key function (the destructor, the class's only virtual function).
BananaVtableSlot D_80100068_bgVtable[] = {
    { 0 }, { 0, 0, (void (*)(void *, s32))Banana_BgDestroy_80101E48 },
};

void Banana_BgDestroy_80101E48(BananaBg *obj, s32 flags) {
    obj->vtable = D_80100068_bgVtable;

    if (flags & 1) {
        __builtin_delete();
    }
}
