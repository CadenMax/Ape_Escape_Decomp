#include "ctx.h"

extern s32 (*D_80118C14_padFuncPort2Info)(void);
extern void func_801135A4(s32, u8, u8);

void PadSetMainMode_801121AC(s32 socket, s32 offs, s32 lock) {
    func_801135A4(D_80118C14_padFuncPort2Info(), offs & 0xFF, lock & 0xFF);
}
