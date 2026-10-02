#include "ctx.h"

typedef struct {
    s16 bank;                           // SoundState.bank index (0 common, 1 stage BGM bank, 2 stage SEs)
    s16 prog;                           // SE program in the bank (Snd_PlaySE prog); the Sound Test prints it as "B"
    s16 key;                            // SE key within the program (Snd_PlaySE key); the Sound Test prints it as "No"
    s16 handle;                         // result of the last play (SndSeq slot, -1 = failed)
} Struct800B2DC8;

extern Struct800B2DC8 D_800B2DC8_seTable[];

// Reads fields +2 and +4 of SE table entry `id`; the Sound Test prints them
// as "B[n] No[n]" (probably bank and number within it).
s32 Sound_GetSEInfo_80088620(s32 id, s32 *bank, s32 *num) {
    *bank = (s32) D_800B2DC8_seTable[id].prog;
    *num = (s32) D_800B2DC8_seTable[id].key;
    return 0;
}
