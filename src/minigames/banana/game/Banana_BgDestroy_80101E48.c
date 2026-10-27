// These are declared below as this file's shipped code needs them, not from their headers.
#define DECLARES_D_80100068_bgVtable
#define DECLARES___builtin_delete
#include "ctx.h"
#include "banana.h"

// Declared as `u8 D_80100068_bgVtable[]` (banana.h declares `u32 D_80100068_bgVtable`): the shipped code in this file
// needs it.
extern u8 D_80100068_bgVtable[];

// Declared as taking no arguments (banana.h declares `void __builtin_delete(void *)`): the shipped code in this file
// needs it.
extern void __builtin_delete(void);

void Banana_BgDestroy_80101E48(BananaBg *obj, s32 flags) {
    obj->vtable = D_80100068_bgVtable;

    if (flags & 1) {
        __builtin_delete();
    }
}
