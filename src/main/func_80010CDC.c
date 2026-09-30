#include "ctx.h"

extern u8 D_800A7CD8[];
extern u8 D_800A7D00[];
extern void *D_800A84C0;

// // Points D_800A84C0 at table D_800A7CD8 (arg0 == 0) or D_800A7D00. No callers found.
s32 func_80010CDC(s32 arg0) {
    if (arg0 == 0) {
        D_800A84C0 = D_800A7CD8;
    } else {
        D_800A84C0 = D_800A7D00;
    }
    return 0;
}
