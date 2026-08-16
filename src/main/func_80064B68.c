#include "ctx.h"

s32 func_80064B68(void) {
    vu32 *p = (vu32 *)0x1F800000;
    return (p[0x16] & p[0x15]) & 0xA;
}
