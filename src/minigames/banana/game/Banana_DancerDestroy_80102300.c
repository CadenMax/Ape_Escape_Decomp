#include "ctx.h"
#include "banana.h"

extern BananaVtableSlot D_801000B8_dancerVtable[];
extern void __builtin_delete(void);

void Banana_DancerDestroy_80102300(BananaDancer *obj, s32 flags) {
    obj->vtable = D_801000B8_dancerVtable;

    if (flags & 1) {
        __builtin_delete();
    }
}
