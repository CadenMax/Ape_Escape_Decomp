#include "ctx.h"

typedef struct {
    u8 pad0[0x28];
    s32 actData;                        // PadSetAct data
    s32 cmdData;                        // command data
    u8 pad30[0x4];
    u8 actLen;                          // PadSetAct length
    u8 cmdLen;                          // command data length
    u8 cmd;                             // pending command byte, 0 = plain read
} Obj;

// Psy-Q LIBPAD _padSetAct, op-for-op twin of mini1/mini2 (same file: 80112E50 = _padSetCmd).
void LibPad_padSetAct_80112E44(Obj *obj, s32 data, u8 len) {
    obj->actData = data;
    obj->actLen = len;
}

void func_80112E50(Obj *obj, u8 cmd, s32 data, u8 len) {
    obj->cmd = cmd;
    obj->cmdData = data;
    obj->cmdLen = len;
}
