#include "ctx.h"

typedef struct Struct80057084 {
    char unk00[0x24];
    s32 unk24;
    s32 unk28;
    s32 unk2C;
    char unk30[0xA4 - 0x30];
    s16 unkA4;
} Struct80057084;

extern s32 func_8005650C(Struct80057084 *, s32);
extern s32 Player_WithinXZ_80057114(s32, s32, s16);

s32 func_8005656C(Struct80057084 *arg0, s32 arg1, s32 arg2, s32 arg3, s16 arg4) {
    s32 ret;

    ret = 0;
    if (func_8005650C(arg0, arg2) != 0) {
        ret = 1;
    } else if (arg4 != 0) {
        if (Player_WithinXZ_80057114(arg1, arg3, arg4) == 0) {
            ret = 1;
        }
    }
    return ret;
}
