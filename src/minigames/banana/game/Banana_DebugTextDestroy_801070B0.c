// These are declared below as this file's shipped code needs them, not from their headers.
#define DECLARES___builtin_delete
#include "ctx.h"
#include "banana.h"

// Declared as taking no arguments (banana.h declares `void __builtin_delete(void *)`): the shipped code in this file
// needs it.
extern void __builtin_delete(void);

void Banana_DebugTextDestroy_801070B0(BananaDebugText *obj, s32 flags) {
    obj->vtable = D_801001A8_debugTextVtable;

    if (flags & 1) {
        __builtin_delete();
    }
}
