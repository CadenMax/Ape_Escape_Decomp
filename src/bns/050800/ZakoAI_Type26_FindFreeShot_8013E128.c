#include "ctx.h"

typedef struct {
    u8 pad0[0xC];
    s16 unkC;
    u8 padE[0x6];
} Entry;

extern Entry D_801421D0_type26Shots[];

s32 ZakoAI_Type26_FindFreeShot_8013E128(void) {
    s32 i;

    for (i = 7; i >= 0; i--) {
        if (D_801421D0_type26Shots[i].unkC == 0) {
            return i;
        }
    }
    return -1;
}
