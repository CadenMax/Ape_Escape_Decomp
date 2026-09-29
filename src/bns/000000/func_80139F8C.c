#include "ctx.h"

extern u8 *Mem_Smalloc_8008C17C();
extern void func_80139E80(void);
extern u8 *D_8013C5E4;

void func_80139F8C(void) {
    u8 **p = &D_8013C5E4;
    *p = Mem_Smalloc_8008C17C();
    func_80139E80();
}
