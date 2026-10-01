#include "ctx.h"
#include "monkey.h"

extern MonkeyNode *D_800B4DC0_monkeyNodes;

s32 Monkey_NodeLink_8003388C(s16 node, s16 nth) {
    u16 *p;
    s32 i;
    s32 n;
    s32 cnt;
    s32 found;

    if (nth < 0) {
        return -1;
    }
    found = -1;
    i = 0;
    n = D_800B4DC0_monkeyNodes[node].linkCount;
    if (n != 0) {
        cnt = n;
        p = D_800B4DC0_monkeyNodes[node].links;
        do {
            if (*p & 0x4000) {
                found++;
            }
            if (found == nth) {
                goto hit;
            }
            i++;
            p++;
        } while (i < cnt);
    }
    if (found != nth) {
        return -1;
    }
hit:
    return D_800B4DC0_monkeyNodes[node].links[i] & 0x3FFF;
}
