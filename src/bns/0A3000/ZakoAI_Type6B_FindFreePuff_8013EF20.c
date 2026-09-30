#include "ctx.h"

typedef struct {
    u8 pad0[0x10];
    s8 unk10;
    u8 pad11[0x3];
} Entry;

extern Entry D_80144A28[];

s32 ZakoAI_Type6B_FindFreePuff_8013EF20(void) {
    s32 i;

    for (i = 7; i >= 0; i--) {
        if (D_80144A28[i].unk10 == 0) {
            return i;
        }
    }
    return -1;
}
