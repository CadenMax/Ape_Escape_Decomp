#include "ctx.h"

typedef struct {
    s32 unk0;
    s32 unk4;
} Elem8;

extern Elem8 D_800F5150_slingLockOns[];

void Slingshot_ClearLockOns_8007A364(void) {
    s32 *var_v0;
    s32 var_v1;
    u8 *base;

    var_v1 = 2;
    base = (u8 *)D_800F5150_slingLockOns;
    var_v0 = (s32 *)(base + 0x10);
    do {
        *var_v0 = 0;
        var_v1 -= 1;
        var_v0 -= 2;
    } while (var_v1 >= 0);
}
