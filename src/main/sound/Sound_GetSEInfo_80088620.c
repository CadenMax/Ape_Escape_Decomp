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
s32 Sound_GetSEInfo_80088620(s32 id, s32 *bank, s32 *num) {
    *bank = (s32) D_800B2DC8_seTable[id].unk2;
    *num = (s32) D_800B2DC8_seTable[id].unk4;
    return 0;
}
