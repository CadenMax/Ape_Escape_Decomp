#include "ctx.h"

typedef struct {
    u8 pad0[0xC];
    s16 timer;                          // 0x0C ZakoType28Shot.timer; 0 = free
    u8 padE[0x6];
} Entry;

extern Entry D_8013F2A0_type28Shots[];

s32 ZakoAI_Type28_FindFreeShot_8013D81C(void) {
    s32 i;

    for (i = 7; i >= 0; i--) {
        if (D_8013F2A0_type28Shots[i].timer == 0) {
            return i;
        }
    }

    return -1;
}
