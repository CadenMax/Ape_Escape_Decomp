#include "ctx.h"
extern char D_800A6420_strSmallocError[];
extern char D_800A6430_strSmallocSize[];
extern s32 D_800BF850_smallocStart;
extern void func_800A3800();
extern void func_800A37E0(s32) __attribute__((noreturn));

// Out-of-memory in Mem_Smalloc: prints "Smalloc Error!" and "Size(%d),Cur(%d)",
// then stops (func_800A37E0(1)).
void Mem_SmallocFail_8008C428(s32 size) {
    func_800A3800(D_800A6420_strSmallocError);
    func_800A3800(D_800A6430_strSmallocSize, size, D_800BF850_smallocStart);
    func_800A37E0(1);
}
