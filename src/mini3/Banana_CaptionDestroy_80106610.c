#include "ctx.h"

typedef struct {
    u8 pad0[0x2C54];
    s32 unk2C54;
    u8 pad2C58[0xC];
    u8 *unk2C64;
} Obj;

extern u8 D_80100198_captionVtable[];
extern void func_80111D40(void);

void Banana_CaptionDestroy_80106610(Obj *obj, s32 flags) {
    obj->unk2C64 = D_80100198_captionVtable;
    obj->unk2C54 = 0;
    if (flags & 1) {
        func_80111D40();
    }
}
