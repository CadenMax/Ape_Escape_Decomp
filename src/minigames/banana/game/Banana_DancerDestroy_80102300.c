// These are declared below as this file's shipped code needs them, not from their headers.
#define DECLARES___builtin_delete
#include "ctx.h"
#include "banana.h"

// Declared as taking no arguments (banana.h declares `void __builtin_delete(void *)`): the shipped code in this file
// needs it.
extern void __builtin_delete(void);

void Banana_DancerDestroy_80102300(BananaDancer *obj, s32 flags) {
    obj->vtable = D_801000B8_dancerVtable;

    if (flags & 1) {
        __builtin_delete();
    }
}
