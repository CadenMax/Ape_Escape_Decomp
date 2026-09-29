#include "ctx.h"

extern void func_8013D180(s32, s32, s32, s32);
extern void func_80055424(s32, s32);
extern void Sound_PlaySE_800878D0(s32);
extern void func_80051EB8(s32, s32);
extern void func_8013D3B4(s32);

void func_8013D3E4(s32 arg0) {
    func_8013D180(arg0, 0, 0, 0);
    func_80055424(arg0, 0x5F);
    Sound_PlaySE_800878D0(0x15);
    func_80051EB8(arg0, 1);
    func_8013D3B4(arg0);
}
