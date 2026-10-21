#include "ctx.h"

typedef struct {
    u8 pad0[0x10];
    s32 timer;                          // frames left to draw, 0 = free slot
    u8 pad14[0x0];
} Entry;

extern Entry D_80144AD0_type08Bolts[];

s32 ZakoAI_Type08_FindFreeBolt_80140238(void) {
    s32 i;

    for (i = 5; i >= 0; i--) {
        if (D_80144AD0_type08Bolts[i].timer == 0) {
            return i;
        }
    }

    return -1;
}
