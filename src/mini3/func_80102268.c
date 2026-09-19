#include "ctx.h"

extern void func_8010141C(void *, void *, s32);

void func_80102268(u8 *obj, u8 *context) {
    s32 i = 6;

    while (1) {
        if (i < 0) {
            break;
        }
        func_8010141C(context, obj + context[0x84] * 280 + i * 40, 0);
        i--;
    }
}
