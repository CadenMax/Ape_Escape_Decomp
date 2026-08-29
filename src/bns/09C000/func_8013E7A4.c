#include "ctx.h"

extern unsigned short D_800EC410[];
extern void func_8013E52C(void);
extern void func_8013E214(void);

void func_8013E7A4(void) {
    if (D_800EC410[0x4097] == 0x4C) {
        func_8013E52C();
    } else {
        func_8013E214();
    }
}
