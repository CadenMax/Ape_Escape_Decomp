#include "ctx.h"

extern s16 D_8013AF7E;

extern void func_8013E458(void);
extern void func_8013E628(void);
extern void func_8013EC08(void);
extern void func_8013FED0(void);
extern void func_80136160(s32, s32, s32, s32);
extern void func_80139A80(void);

s32 func_8013E2B0(void) {
    func_8013E458();
    func_8013E628();
    if (D_8013AF7E == 0x1D) {
        func_8013EC08();
        func_8013FED0();
    }
    func_80136160(0xC, 0x14, 0x160, 0x5E);
    func_80136160(0xC, 0x7E, 0x160, 0x6A);
    func_80139A80();
    return 0;
}
