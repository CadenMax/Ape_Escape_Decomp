#include "ctx.h"

extern s32 D_800BF750_smallocOwners[64];

// Frees an allocation from Mem_Smalloc by clearing every pool block it owns.
void Mem_Sfree_8008C144(s32 arg0) {
    s32 *p;
    s32 i;

    i = 0;
    p = D_800BF750_smallocOwners;
    do {
        if (*p == arg0) {
            *p = 0;
        }
        i++;
        p++;
    } while (i < 0x40);
}
