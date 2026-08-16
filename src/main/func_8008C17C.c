#include "ctx.h"

extern u8 *func_8008C428(s32 arg0);
extern s32 D_800BF850;
extern u8 *D_800BF750[0x40];
extern u8 D_800BF858[];

u8 *func_8008C17C(s32 size) {
    s32 nblocks;
    s32 i;
    s32 count;
    s32 start;
    s32 k;
    s32 j;
    u8 *ptr;

    nblocks = (size + 0x7FF) / 0x800;
    if (nblocks == 0) {
        return 0;
    }
    if ((0x40 - D_800BF850) < nblocks) {
        func_8008C428(size);
    }
    count = 0;
    for (i = D_800BF850; i < 0x40; i++) {
        if (D_800BF750[i] == 0) {
            count++;
            if (count == nblocks) {
                j = i;
                start = j - count;
                ptr = &D_800BF858[(start + 1) * 0x800];
                if (start < j) {
                    k = start;
                    do {
                        D_800BF750[j] = ptr;
                        j--;
                    } while (k < j);
                }
                D_800BF850 = 0;
                return ptr;
            }
        } else {
            count = 0;
        }
    }
    return func_8008C428(size);
}
