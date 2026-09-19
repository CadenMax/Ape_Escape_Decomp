#include "ctx.h"

extern void func_8010141C(void *, void *, s32);

extern void func_80102798(void *, u8);

void func_80102BCC(u8 *obj, u8 *context) {
    s32 i = 5;

    func_80102798(obj, context[0x84]);

    while (1) {
        if (i < 0) {
            break;
        }
        func_8010141C(context, obj + context[0x84] * 240 + i * 40, 0);
        i--;
    }
}
