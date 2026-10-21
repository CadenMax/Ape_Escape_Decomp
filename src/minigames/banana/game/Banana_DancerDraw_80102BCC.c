#include "ctx.h"

extern void Banana_DispAddPrim_8010141C(void *, void *, s32);

extern void Banana_DancerUpdatePrims_80102798(void *, u8);

void Banana_DancerDraw_80102BCC(u8 *obj, u8 *context) {
    s32 i = 5;

    Banana_DancerUpdatePrims_80102798(obj, context[0x84]);

    while (1) {
        if (i < 0) {
            break;
        }

        Banana_DispAddPrim_8010141C(context, obj + context[0x84] * 240 + i * 40, 0);
        i--;
    }
}
