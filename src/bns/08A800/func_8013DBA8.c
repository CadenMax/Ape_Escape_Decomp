#include "ctx.h"

extern s32 Sound_PlayLooped_800879B8(s32, s32);
extern s32 D_801442C8;

void func_8013DBA8(s32 arg0) {
    D_801442C8 = Sound_PlayLooped_800879B8(0, arg0);
}
