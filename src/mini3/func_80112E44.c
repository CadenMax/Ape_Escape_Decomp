#include "ctx.h"

typedef struct {
    u8 pad0[0x28];
    s32 unk28;
    s32 unk2C;
    u8 pad30[0x4];
    u8 unk34;
    u8 unk35;
    u8 unk36;
} Obj;

// Psy-Q LIBPAD _padSetAct, op-for-op twin of mini1/mini2 (same file: 80112E50 = _padSetCmd).
void func_80112E44(Obj *obj, s32 arg1, u8 arg2) {
    obj->unk28 = arg1;
    obj->unk34 = arg2;
}

void func_80112E50(Obj *obj, u8 arg1, s32 arg2, u8 arg3) {
    obj->unk36 = arg1;
    obj->unk2C = arg2;
    obj->unk35 = arg3;
}
