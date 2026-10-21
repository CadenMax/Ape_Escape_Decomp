#include "ctx.h"

typedef struct {
    u8 pad0[0x2C54];
    s32 data;                           // caption data: count list, text at +9 (0 = none)
    u8 pad2C58[0xC];
    u8 *vtable;                         // C++ vtable pointer (D_80100198_captionVtable)
} Obj;

extern u8 D_80100198_captionVtable[];
extern void __builtin_delete(void);

void Banana_CaptionDestroy_80106610(Obj *obj, s32 flags) {
    obj->vtable = D_80100198_captionVtable;
    obj->data = 0;

    if (flags & 1) {
        __builtin_delete();
    }
}
