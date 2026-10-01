#include "ctx.h"

typedef struct {
    u8 pad0[0xC];
    s16 unkC;
    u8 padE[0x6];
} Entry;

extern Entry D_80141DF0_type3FShots[];

s32 ZakoAI_Type3F_FindFreeShot_8013D2AC(void) {
    s32 i;

    for (i = 3; i >= 0; i--) {
        if (D_80141DF0_type3FShots[i].unkC == 0) {
            return i;
        }
    }
    return -1;
}
