// These are declared below as this file's shipped code needs them, not from their headers.
#define DECLARES___builtin_delete
#include "ctx.h"
#include "banana.h"

// Declared as taking no arguments (banana.h declares `void __builtin_delete(void *)`): the shipped code in this file
// needs it.
extern void __builtin_delete(void);

// Data other files use too (declared in their headers), defined in the file that owns it: the class's vtable, beside
// its key function (the destructor, the class's only virtual function).
BananaVtableSlot D_801001A8_debugTextVtable[] = {
    { 0 }, { 0, 0, (void (*)(void *, s32))Banana_DebugTextDestroy_801070B0 },
};

void Banana_DebugTextDestroy_801070B0(BananaDebugText *obj, s32 flags) {
    obj->vtable = D_801001A8_debugTextVtable;

    if (flags & 1) {
        __builtin_delete();
    }
}
