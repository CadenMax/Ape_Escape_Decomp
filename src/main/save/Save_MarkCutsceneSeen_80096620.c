#include "ctx.h"

extern u32 D_800DFEBC_seenCutscenes;
extern u32 D_800E07F0_saveSeenCutscenes;

// Sets bit `n` of D_800DFEBC_seenCutscenes and copies the word to the save record (CardSlot.seenCutscenes,
// D_800E00D8_save + 0x718). Cutscene_Main_80137B40 calls it with 1, 4 and 5.
s32 Save_MarkCutsceneSeen_80096620(s32 arg0) {
    D_800DFEBC_seenCutscenes |= 1 << arg0;
    D_800E07F0_saveSeenCutscenes = D_800DFEBC_seenCutscenes;
    return 0;
}
