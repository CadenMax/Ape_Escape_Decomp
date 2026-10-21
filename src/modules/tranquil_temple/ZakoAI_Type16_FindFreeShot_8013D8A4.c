#include "ctx.h"

typedef struct Entry {
    u8 unk00[0x10];
    s8 timer;                           // frames left; 0 = free slot
    u8 unk11[3];
} Entry;

extern s32 D_8013F8B0_type16ShotCount;
extern Entry *D_8013F8B4_type16Shots;

s32 ZakoAI_Type16_FindFreeShot_8013D8A4(void) {
    s32 i;

    for (i = 0; i < D_8013F8B0_type16ShotCount; i++) {
        if (D_8013F8B4_type16Shots[i].timer == 0) {
            return i;
        }
    }

    return -1;
}
