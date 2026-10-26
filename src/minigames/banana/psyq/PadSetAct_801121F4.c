#include "ctx.h"
#include "mini3_libpad.h"

extern s32 (*D_80118C14_padFuncPort2Info)(s32);
extern s32 D_80118C54_padChanStop;
extern s32 D_80118C50_padChanStart;
extern s32 D_80118C38_padIntExec;
extern s32 D_8011CAF0_padRestPeriod[];
extern s32 D_8011CAF4_padRestPeriod1[];
extern PadPort *D_80118C34_padPorts;
extern void (*D_80118C04_padFuncClrInfo)(PadPort *);

void PadSetAct_801121F4(s32 port, s32 data, s32 len) {
    // Called through a cast where the bytes need it: it passes s32 where the function takes u8.
    ((void (*)(PadPort *, u8 *, s32))LibPad_padSetAct_80112E44)((PadPort *)D_80118C14_padFuncPort2Info(port), (u8 *)data, len);
}
