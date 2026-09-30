#include "ctx.h"

typedef struct Entry {
    u8 pad0[0xA];
    u8 count;
    u8 padB;
    u16 *list;
    u8 pad10[8];
} Entry;

extern Entry *D_800B4DC0_monkeyNodes;

s16 Monkey_HasLink_80038628(s16 id, s32 target) {
    u16 *p;
    u16 c;
    s32 i;
    s32 v;
    s32 n;
    s32 key;

    n = D_800B4DC0_monkeyNodes[id].count;

    i = 0;
    if (n != 0) {
        key = (s16)target;
        p = D_800B4DC0_monkeyNodes[id].list;
        do {
            c = *p;
            v = c & 0x3FFF;
            if (key < v) {
                return 0;
            }
            i++;
            if (v == key) {
                return c & 0x4000;
            }
            p++;
        } while (i < n);
    }
    return 0;
}
