#include "ctx.h"

s32 func_800465A4(s32 arg0);

s32 func_80046638(s32 x, s32 y, s32 z) {
    // register bindings: the mfc2 results land straight in a0-a2; needed for the byte match
    register s32 mac1 asm("$4");
    register s32 mac2 asm("$5");
    register s32 mac3 asm("$6");

    gte_ldirv(x, y, z);
    gte_sqr0();
    gte_stmacv(mac1, mac2, mac3);

    return func_800465A4(mac1 + mac2 + mac3);
}
