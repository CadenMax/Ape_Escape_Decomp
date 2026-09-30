#include "ctx.h"
#include "zako.h"

typedef struct {
    s16 x;
    s16 y;
    s16 z;
} Vec16;

extern void func_8006B42C(Vec16 *arg0, s32 arg1);

void func_800573C0(Zako *arg0, s32 arg1, s32 arg2, s32 arg3) {
    Vec16 local;
    s32 temp_a2;

    local.x = (u16)arg0->posX + arg1;
    temp_a2 = arg2 + 0x80;
    local.y = (u16)arg0->posY - temp_a2;
    local.z = (u16)arg0->posZ + arg3;
    func_8006B42C(&local, arg1);
}
