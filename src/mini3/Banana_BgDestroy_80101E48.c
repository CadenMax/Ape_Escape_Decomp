#include "ctx.h"

typedef struct {
    u8 pad0[0x230];
    u8 *unk230;
} Obj;

extern u8 D_80100068_bgVtable[];
extern void func_80111D40(void);

void Banana_BgDestroy_80101E48(Obj *obj, s32 arg1) {
    obj->unk230 = D_80100068_bgVtable;
    if (arg1 & 1) {
        func_80111D40();
    }
}
