// These are declared below as this file's shipped code needs them, not from their headers.
#define DECLARES_D_80118C14_padFuncPort2Info
#include "ctx.h"
#include "mini3_libpad.h"

// Declared as `s32 (*D_80118C14_padFuncPort2Info)(void)` (mini3_libpad.h declares `PadPort
// *(*D_80118C14_padFuncPort2Info)()`): the shipped code in this file needs it.
extern s32 (*D_80118C14_padFuncPort2Info)(void);

extern void _padSetMainMode(s32, u8, u8);

// libpad returns int; the callee's v0 passes through (Banana_PadSetMainModeWait tests it)
void PadSetMainMode_801121AC(s32 socket, s32 offs, s32 lock) {
    _padSetMainMode(D_80118C14_padFuncPort2Info(), offs & 0xFF, lock & 0xFF);
}
