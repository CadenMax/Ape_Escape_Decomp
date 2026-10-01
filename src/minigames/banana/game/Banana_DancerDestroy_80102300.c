#include "ctx.h"

typedef struct {
    u8 pad0[0x24C];
    u8 *unk24C;
} Obj;

extern u8 D_801000B8_dancerVtable[];
extern void func_80111D40(void);

void Banana_DancerDestroy_80102300(Obj *obj, s32 arg1) {
    obj->unk24C = D_801000B8_dancerVtable;
    if (arg1 & 1) {
        func_80111D40();
    }
}
