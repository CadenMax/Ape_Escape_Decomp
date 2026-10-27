// These are declared below as this file's shipped code needs them, not from their headers.
#define DECLARES_D_80118C38_padIntExec
#define DECLARES_D_80118C34_padPorts
#define DECLARES_D_80118C04_padFuncClrInfo
#include "ctx.h"
#include "mini3_libpad.h"
#include "libapi.h"

// Declared as `volatile s32 D_80118C38_padIntExec` (mini3_libpad.h declares `s32 D_80118C38_padIntExec`): the shipped
// code in this file needs it.
extern volatile s32 D_80118C38_padIntExec;

// Declared as `s32 D_80118C34_padPorts` (mini3_libpad.h declares `PadPort *D_80118C34_padPorts`): the shipped code in
// this file needs it.
extern s32 D_80118C34_padPorts;

// Declared as `void (*D_80118C04_padFuncClrInfo)(s32)` (mini3_libpad.h declares `void
// (*D_80118C04_padFuncClrInfo)(PadPort *)`): the shipped code in this file needs it.
extern void (*D_80118C04_padFuncClrInfo)(s32);

extern void SysEnqIntRP(s32, void *);

// Psy-Q LIBPAD _padStartCom, op-for-op twin of main/mini1/mini2.
void LibPad_padStartCom_80112570(void) {
    volatile s32 *p;
    s32 *q;
    D_80118C38_padIntExec = 0;
    EnterCriticalSection();
    SysDeqIntRP(2, D_8011CAE0_vsyncParam);
    SysEnqIntRP(2, D_8011CAE0_vsyncParam);
    p = D_80118C60_intrStat;
    p[0] = -2;
    p[1] |= 1;
    ChangeClearRCnt(3, 0);
    ExitCriticalSection();
    D_80118C04_padFuncClrInfo(D_80118C34_padPorts);
    D_80118C04_padFuncClrInfo(D_80118C34_padPorts + 0xF0);
    q = D_8011CAF0_padRestPeriod;
    q[1] = 0;
    q[0] = 0;
    D_80118C38_padIntExec = 1;
}
