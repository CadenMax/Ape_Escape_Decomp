#include "ctx.h"

extern s32 (*D_80118C14)(void);
extern void func_801135A4(s32, u8, u8);

void PadSetMainMode_801121AC(s32 arg0, s32 arg1, s32 arg2) {
    func_801135A4(D_80118C14(), arg1 & 0xFF, arg2 & 0xFF);
}
