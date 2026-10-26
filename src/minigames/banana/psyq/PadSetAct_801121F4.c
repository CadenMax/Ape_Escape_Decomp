#include "ctx.h"
#include "mini3_libpad.h"

extern s32 (*D_80118C14_padFuncPort2Info)(s32);
extern void LibPad_padSetAct_80112E44(s32, s32, s32);
extern s32 D_80118C54_padChanStop;
extern s32 D_80118C50_padChanStart;
extern s32 D_80118C38_padIntExec;
extern s32 D_8011CAF0_padRestPeriod[];
extern s32 D_8011CAF4_padRestPeriod1[];
extern PadPort *D_80118C34_padPorts;
extern void (*D_80118C04_padFuncClrInfo)(PadPort *);

void PadSetAct_801121F4(s32 port, s32 data, s32 len) {
    LibPad_padSetAct_80112E44(D_80118C14_padFuncPort2Info(port), data, len);
}
