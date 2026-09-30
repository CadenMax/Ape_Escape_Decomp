#include "ctx.h"

typedef struct {
    u8 pad0[0xC];
    s16 unkC;
    u8 padE[0x6];
} Entry;

extern Entry D_80144640_type42Shots[];

s32 ZakoAI_Type42_FindFreeShot_8013F5F4(void) {
    s32 i;

    for (i = 3; i >= 0; i--) {
        if (D_80144640_type42Shots[i].unkC == 0) {
            return i;
        }
    }
    return -1;
}
