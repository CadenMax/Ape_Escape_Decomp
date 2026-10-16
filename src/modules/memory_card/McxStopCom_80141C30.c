#include "ctx.h"

extern void EnterCriticalSection(void);
extern void func_801453A4(void);
extern void SysDeqIntRP(int, void *);
extern void ExitCriticalSection(void);
extern unsigned char D_80142044_mcxIntrHandler[];

// Psy-Q LIBMCX (MCXINIT) function, already linked from Sony's object per psyq_link.bns.json; this C file duplicates SDK code.
void McxStopCom_80141C30(void) {
    EnterCriticalSection();
    func_801453A4();
    SysDeqIntRP(2, D_80142044_mcxIntrHandler);
    ExitCriticalSection();
}
