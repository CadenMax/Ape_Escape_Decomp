#include "ctx.h"

typedef struct { u8 unk0; u8 unk1; } StructPair;
typedef struct { StructPair pairs[4]; u8 pad; } StructA;
typedef struct { s16 pad[150]; s16 arr[24]; } StructB;

extern s32 func_80010CC0(s16);
extern s32 func_80096660(s8);
extern StructA D_801398F4[];
extern StructB D_80138A00[];
extern s8 D_80139988[];
extern s8 D_801399B4[];

s32 func_801382B4(s32 arg0, s32 arg1) {
    s32 ret;
    s32 i;

    if (func_80010CC0(D_80138A00[arg0].arr[D_801398F4[arg0].pairs[arg1].unk1]) == 1) {
        return 1;
    }
    if (arg0 < 9) {
        return func_80096660(D_80139988[arg1 + (arg0 * 4)]) > 0;
    }
    ret = 1;
    i = 0;
    while (D_801399B4[i] > 0) {
        if (func_80096660(D_801399B4[i]) < 2) {
            ret = 0;
            break;
        }
        i++;
    }
    return ret;
}
