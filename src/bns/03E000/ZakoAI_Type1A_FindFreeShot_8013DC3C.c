#include "ctx.h"

typedef struct {
    u8 pad0[0x10];
    s8 unk10;
    u8 pad11[0x3];
} Entry;

extern Entry D_80141418_type1AShots[];

s32 ZakoAI_Type1A_FindFreeShot_8013DC3C(void) {
    s32 i;

    for (i = 31; i >= 0; i--) {
        if (D_80141418_type1AShots[i].unk10 == 0) {
            return i;
        }
    }
    return -1;
}
