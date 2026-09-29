#include "ctx.h"
extern char D_800A6420[];
extern char D_800A6430[];
extern s32 D_800BF850;
extern void func_800A3800();
extern void func_800A37E0(s32) __attribute__((noreturn));

/* Out-of-memory in Mem_Smalloc: prints "Smalloc Error!" and "Size(%d),Cur(%d)",
 * then stops (func_800A37E0(1)). */
void Mem_SmallocFail_8008C428(s32 arg0) {
    func_800A3800(D_800A6420);
    func_800A3800(D_800A6430, arg0, D_800BF850);
    func_800A37E0(1);
}
