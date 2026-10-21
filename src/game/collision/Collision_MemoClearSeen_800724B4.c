#include "ctx.h"

extern char D_800BEF60_collisionMemo[];

s32 Collision_MemoClearSeen_800724B4(void) {
    s32 i;
    char *entry;
    char *base;

    i = 0xF;
    base = D_800BEF60_collisionMemo;
    entry = base + 0xB4;
    do {
        *(s16 *)(entry + 8) = 0;
        i -= 1;
        entry -= 0xC;
    } while (i >= 0);

    return -1;
}
