#include "ctx.h"

extern void EnterCriticalSection(void);
extern void ChangeClearRCnt(int, int);
extern void SysDeqIntRP(int, void *);
extern void ExitCriticalSection(void);
extern u8 D_8011CAE0_vsyncParam[];

// Psy-Q LIBPAD _padStopCom, op-for-op twin of main/mini1/mini2.
void LibPad_padStopCom_8011263C(void) {
    EnterCriticalSection();
    ChangeClearRCnt(3, 1);
    SysDeqIntRP(2, D_8011CAE0_vsyncParam);
    ExitCriticalSection();
}
