#include "ctx.h"

typedef struct {
    s32 unk0;
    s32 unk4;
} Elem8;

extern Elem8 D_800F5150_slingLockOns[];

void Slingshot_ClearLockOns_8007A364(void) {
    s32 *p;
    s32 i;
    u8 *base;

    i = 2;
    base = (u8 *)D_800F5150_slingLockOns;
    p = (s32 *)(base + 0x10);
    do {
        *p = 0;
        i -= 1;
        p -= 2;
    } while (i >= 0);
}
