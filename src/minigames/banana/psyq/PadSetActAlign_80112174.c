#include "ctx.h"

extern void *(*D_80118C14_padFuncPort2Info)(int);
extern void LibPad_padSetActAlign_80113458(void *, int);

void PadSetActAlign_80112174(int port, int data) {
    LibPad_padSetActAlign_80113458(D_80118C14_padFuncPort2Info(port), data);
}
