#include "ctx.h"

extern s32 D_80142798;
extern void Sound_StopSE_80088144();

void func_8013D9E0(void) {
    s32 unused;
    if (D_80142798 != -1) {
        Sound_StopSE_80088144(unused, D_80142798);
    }
}
