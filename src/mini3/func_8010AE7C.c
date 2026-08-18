#include "ctx.h"

extern void *func_80110F90(int);
extern void *D_80116584;
extern void *D_80116588;

void func_8010AE7C(void) {
    D_80116584 = (void *)((char *)func_80110F90(-1) + 0xF0);
    D_80116588 = 0;
}
