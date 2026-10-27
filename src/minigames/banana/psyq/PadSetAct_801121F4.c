// These functions are declared below with the call types this file's shipped code needs, not from their headers.
#define DECLARES_LibPad_padSetAct_80112E44
#include "ctx.h"
#include "mini3_libpad.h"

// Declared as taking len as s32 (the definition takes u8): the shipped code in this file needs it.
void LibPad_padSetAct_80112E44(PadPort *obj, u8 *data, s32 len);

void PadSetAct_801121F4(s32 port, s32 data, s32 len) {
    LibPad_padSetAct_80112E44((PadPort *)D_80118C14_padFuncPort2Info(port), (u8 *)data, len);
}
