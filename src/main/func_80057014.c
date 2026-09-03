#include "ctx.h"

typedef struct Struct80057014 {
    char unk00[0x24];
    s32 unk24;
    s32 unk28;
    s32 unk2C;
    char unk30[0x74];
    s16 unkA4;
} Struct80057014;

extern s32 func_8005656C(Struct80057014 *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4);
extern s32 Spike_IsWithinBoxXYZ_80056ECC(Struct80057014 *arg0, s32 arg1);

s32 func_80057014(Struct80057014 *arg0, s32 arg1) {
    s32 var_v0;

    var_v0 = 0;
    if (func_8005656C(arg0, arg0->unk24, arg0->unk28, arg0->unk2C, arg0->unkA4) == 0) {
        var_v0 = Spike_IsWithinBoxXYZ_80056ECC(arg0, arg1) != 0;
    }
    return var_v0;
}
