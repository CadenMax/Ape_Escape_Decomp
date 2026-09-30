#include "ctx.h"

extern void func_80070190(s32 a0, s32 a1, s32 a2, s32 a3, s32 a4, s32 a5);

// func_80070190 with step 6. 100+ callers in main and the stage modules (the explosion func_8006B450, Effects_Update).
void func_800702E4(s32 a0, s32 a1, s32 a2, s32 a3, s32 a4)
{
    func_80070190(a0, a1, a2, a3, 6, a4);
}
