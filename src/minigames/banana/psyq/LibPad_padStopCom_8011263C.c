#include "ctx.h"
#include "libapi.h"
#include "mini3_libpad.h"

// Psy-Q LIBPAD _padStopCom, op-for-op twin of main/mini1/mini2.
void LibPad_padStopCom_8011263C(void) {
    EnterCriticalSection();
    ChangeClearRCnt(3, 1);
    SysDeqIntRP(2, D_8011CAE0_vsyncParam);
    ExitCriticalSection();
}
