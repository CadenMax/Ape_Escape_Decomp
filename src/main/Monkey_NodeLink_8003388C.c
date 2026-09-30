#include "ctx.h"

typedef struct Unk800B4DC0 {
    u8 unk0[0xA];
    u8 unkA;
    u8 unkB;
    u16 *unkC;
    u8 unk10[8];
} Unk800B4DC0;

extern Unk800B4DC0 *D_800B4DC0_monkeyNodes;

s32 Monkey_NodeLink_8003388C(s16 arg0, s16 arg1) {
    u16 *p;
    s32 i;
    s32 n;
    s32 cnt;
    s32 found;

    if (arg1 < 0) {
        return -1;
    }
    found = -1;
    i = 0;
    n = D_800B4DC0_monkeyNodes[arg0].unkA;
    if (n != 0) {
        cnt = n;
        p = D_800B4DC0_monkeyNodes[arg0].unkC;
        do {
            if (*p & 0x4000) {
                found++;
            }
            if (found == arg1) {
                goto hit;
            }
            i++;
            p++;
        } while (i < cnt);
    }
    if (found != arg1) {
        return -1;
    }
hit:
    return D_800B4DC0_monkeyNodes[arg0].unkC[i] & 0x3FFF;
}
