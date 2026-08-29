#include "ctx.h"

typedef struct Actor8013F010 {
    u8 pad[0x8F];
    u8 unk8F;
} Actor8013F010;

extern void func_80052058(Actor8013F010 *arg0, s32 arg1);

void func_8013F010(Actor8013F010 *arg0) {
    u8 temp;
    s32 var_a1;

    temp = arg0->unk8F;
    if (temp < 0x3D) {
        arg0->unk8F = temp + 1;
        var_a1 = 0x8E;
        if ((arg0->unk8F & 1) != 0) {
            var_a1 = 0x3F;
        }
    } else {
        var_a1 = 0x3F;
    }
    func_80052058(arg0, var_a1);
}
