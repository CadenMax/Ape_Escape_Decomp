#include "ctx.h"
extern char D_800A6420_strSmallocError[];
extern char D_800A6430_strSmallocSize[];
extern s32 D_800BF850_smallocStart;
extern void printf();
extern void exit(s32) __attribute__((noreturn));

// Out-of-memory in Mem_Smalloc: prints "Smalloc Error!" and "Size(%d),Cur(%d)",
// then stops (exit(1)).
void Mem_SmallocFail_8008C428(s32 size) {
    printf(D_800A6420_strSmallocError);
    printf(D_800A6430_strSmallocSize, size, D_800BF850_smallocStart);
    exit(1);
}
