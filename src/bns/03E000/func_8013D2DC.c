#include "ctx.h"

typedef struct Actor8013D2DC {
    u8 unk00[0x7E];
    u8 unk7E;
    u8 unk7F;
} Actor8013D2DC;

extern void func_8013D228(Actor8013D2DC *, s32);
extern void func_800573C0(Actor8013D2DC *, s32, s32, s32);

void func_8013D2DC(Actor8013D2DC *arg0) {
    s32 var_a1;
    u8 temp_v1;

    temp_v1 = arg0->unk7E;
    if (temp_v1 == 0x67) {
        var_a1 = 0x68;
        func_8013D228(arg0, var_a1);
    } else if (temp_v1 == 0x68) {
        var_a1 = 0x69;
        func_8013D228(arg0, var_a1);
    }
    func_800573C0(arg0, 0, 0, 0);
}
