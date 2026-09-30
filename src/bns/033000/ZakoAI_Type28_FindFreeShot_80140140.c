#include "ctx.h"

typedef struct {
    u8 pad0[0xC];
    s16 unkC;
    u8 padE[0x6];
} Entry;

extern Entry D_801411A0_type28Shots[];

s32 ZakoAI_Type28_FindFreeShot_80140140(void) {
    s32 i;

    for (i = 7; i >= 0; i--) {
        if (D_801411A0_type28Shots[i].unkC == 0) {
            return i;
        }
    }
    return -1;
}
