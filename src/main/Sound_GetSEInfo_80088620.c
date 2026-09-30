#include "ctx.h"

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
} Struct800B2DC8;

extern Struct800B2DC8 D_800B2DC8_seTable[];

// Reads fields +2 and +4 of SE table entry `id`; the Sound Test prints them
// as "B[n] No[n]" (probably bank and number within it).
s32 Sound_GetSEInfo_80088620(s32 arg0, s32 *arg1, s32 *arg2) {
    *arg1 = (s32) D_800B2DC8_seTable[arg0].unk2;
    *arg2 = (s32) D_800B2DC8_seTable[arg0].unk4;
    return 0;
}
