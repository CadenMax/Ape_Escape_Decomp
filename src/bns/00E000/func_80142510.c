#include "ctx.h"

extern s32 D_801450F8;
extern s32 D_801450FC;
extern s32 D_80145100;
extern s32 D_8014510C;
extern s32 D_80145110;
extern s32 D_8014514C;

s32 func_80142510(s32 arg0) {
    if ((D_801450F8 & 1) == 0) {
        return 0;
    }
    D_8014510C = 0;
    D_80145110 = 0;
    D_8014514C = 0;
    D_801450FC = 0;
    D_80145100 = arg0;
    return 1;
}
