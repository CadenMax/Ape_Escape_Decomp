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
void LibPad_padSetAct_80112E44(Obj *obj, s32 data, u8 len) {
    obj->unk28 = data;
    obj->unk34 = len;
}

void func_80112E50(Obj *obj, u8 cmd, s32 data, u8 len) {
    obj->unk36 = cmd;
    obj->unk2C = data;
    obj->unk35 = len;
}
