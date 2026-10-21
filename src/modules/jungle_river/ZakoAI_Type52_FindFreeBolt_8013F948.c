#include "ctx.h"

typedef struct {
    u8 pad0[0x10];
    s32 life;                           // frames left to draw, 0 = free
    u8 pad14[0x0];
} Entry;

extern Entry D_801431B0_type52Bolts[];

s32 ZakoAI_Type52_FindFreeBolt_8013F948(void) {
    s32 i;

    for (i = 11; i >= 0; i--) {
        if (D_801431B0_type52Bolts[i].life == 0) {
            return i;
        }
    }

    return -1;
}
