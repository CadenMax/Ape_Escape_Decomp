#include "ctx.h"

void func_8002FB10(int a0) {
    asm volatile("ctc2 %0,$26" : : "r"(a0));
}
