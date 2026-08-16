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
extern s32 func_8005815C(Struct80057084 *arg0, s16 arg1, s16 arg2, s16 arg3, s16 arg4, s16 arg5, s16 arg6);

s32 func_80058240(Struct80057084 *arg0, s16 arg1, s16 arg2, s16 arg3, s16 arg4, s16 arg5, s16 arg6) {
    if (func_8005656C(arg0, arg2, arg3, arg4, (s16)(arg1 + 0x200)) != 0) {
        return 0;
    }
    return func_8005815C(arg0, arg1, arg2, arg3, arg4, arg5, arg6);
}
