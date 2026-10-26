#include "ctx.h"
#include "mini3_libpad.h"

extern void *(*D_80118C14_padFuncPort2Info)(int);

// libpad returns int; the callee's v0 passes through (Banana_PadCheckPort tests it)
void PadSetActAlign_80112174(int port, int data) {
    LibPad_padSetActAlign_80113458(D_80118C14_padFuncPort2Info(port), (u8 *)data);
}
