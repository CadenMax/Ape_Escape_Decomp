#include "ctx.h"

typedef struct {
    u8 pad[0x28];
    s16 threshold;
    s16 accumulated;
    s16 adjustment;
} State;

extern State D_800F51E0_gadgets;
extern s32 func_80065138(void);

void func_80066088(void) {
    if (func_80065138() && D_800F51E0_gadgets.threshold < 8192) {
        s16 value = *(s16 *)0x1F800078;

        D_800F51E0_gadgets.adjustment = -64;
        D_800F51E0_gadgets.accumulated += __builtin_abs(value);
    }
}
