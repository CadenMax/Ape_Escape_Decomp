#include "ctx.h"

typedef struct Struct80057084 {
    char unk00[0x24];
    s32 unk24;
    s32 unk28;
    s32 unk2C;
    char unk30[0xA4 - 0x30];
    s16 unkA4;
} Struct80057084;

extern s32 func_8005656C(Struct80057084 *, s32, s32, s32, s32);
extern s32 Spike_IsWithinBoxXZ_80056F8C(Struct80057084 *, void *);

s32 func_80057084(Struct80057084 *arg0, void *arg1) {
    s32 ret;

    ret = 0;
    if (func_8005656C(arg0, arg0->unk24, arg0->unk28, arg0->unk2C, arg0->unkA4) == 0) {
        ret = Spike_IsWithinBoxXZ_80056F8C(arg0, arg1) != 0;
    }
    return ret;
}
