#include "ctx.h"

extern void func_8002F230(void);
extern void func_801453A4(void);
extern void func_8002F280(int, void *);
extern void func_8002F250(void);
extern unsigned char D_80142044_mcxIntrHandler[];

// Psy-Q LIBMCX (MCXINIT) function, already linked from Sony's object per psyq_link.bns.json; this C file duplicates SDK code.
void McxStopCom_80141C30(void) {
    func_8002F230();
    func_801453A4();
    func_8002F280(2, D_80142044_mcxIntrHandler);
    func_8002F250();
}
