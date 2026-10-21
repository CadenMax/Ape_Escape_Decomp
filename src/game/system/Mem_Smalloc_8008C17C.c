#include "ctx.h"

extern u8 *Mem_SmallocFail_8008C428(s32 arg0);
extern s32 D_800BF850_smallocStart;
extern u8 *D_800BF750_smallocOwners[0x40];
extern u8 D_800BF858_smallocPool[];

// The game's allocator; its failure message calls it "Smalloc". Hands out
// runs of 0x800-byte blocks from a 64-block pool (block owners D_800BF750_smallocOwners, search
// start D_800BF850_smallocStart); running out calls Mem_SmallocFail.
u8 *Mem_Smalloc_8008C17C(s32 size) {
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

    if ((0x40 - D_800BF850_smallocStart) < nblocks) {
        Mem_SmallocFail_8008C428(size);
    }

    count = 0;

    for (i = D_800BF850_smallocStart; i < 0x40; i++) {
        if (D_800BF750_smallocOwners[i] == 0) {
            count++;
            if (count == nblocks) {
                j = i;
                start = j - count;
                ptr = &D_800BF858_smallocPool[(start + 1) * 0x800];

                if (start < j) {
                    k = start;
                    do {
                        D_800BF750_smallocOwners[j] = ptr;
                        j--;
                    } while (k < j);
                }

                D_800BF850_smallocStart = 0;
                return ptr;
            }
        } else {
            count = 0;
        }
    }

    return Mem_SmallocFail_8008C428(size);
}
