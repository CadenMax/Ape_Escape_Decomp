#include "ctx.h"
#include "mini3_libpad.h"

extern volatile s32 D_80118C38_padIntExec;
extern u8 D_8011CAE0_vsyncParam[];
extern s32 D_8011CAF0_padRestPeriod[];
extern volatile s32 *D_80118C60_intrStat;
extern s32 D_80118C34_padPorts;
extern void (*D_80118C04_padFuncClrInfo)(s32);
extern void EnterCriticalSection(void);
extern void ExitCriticalSection(void);
extern void SysDeqIntRP(s32, void *);
extern void SysEnqIntRP(s32, void *);
extern void ChangeClearRCnt(s32, s32);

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
