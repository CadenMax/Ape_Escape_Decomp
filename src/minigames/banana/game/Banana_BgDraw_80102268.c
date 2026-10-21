#include "ctx.h"

extern void Banana_DispAddPrim_8010141C(void *, void *, s32);

void Banana_BgDraw_80102268(u8 *obj, u8 *context) {
    s32 i = 6;

    while (1) {
        if (i < 0) {
            break;
        }

        Banana_DispAddPrim_8010141C(context, obj + context[0x84] * 280 + i * 40, 0);
        i--;
    }
}
