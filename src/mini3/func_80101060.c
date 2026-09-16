#include "ctx.h"

typedef struct {
    u8 pad0[0x16C];
    u8 *unk16C;
} Obj;

extern u8 func_80100000[];
extern void func_8010886C(s32);
extern void func_801084F0(s32);
extern void func_80111D40(Obj *);

void func_80101060(Obj *obj, s32 arg1) {
    obj->unk16C = func_80100000;
    func_8010886C(0);
    func_801084F0(3);
    if (arg1 & 1) {
        func_80111D40(obj);
    }
}
