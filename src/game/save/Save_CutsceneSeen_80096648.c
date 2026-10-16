#include "ctx.h"

extern u32 D_800DFEBC_seenCutscenes;

// Bit `n` of D_800DFEBC_seenCutscenes (Results_Main_80136208 tests 1 and 4).
s32 Save_CutsceneSeen_80096648(s32 arg0) {
    return (D_800DFEBC_seenCutscenes >> arg0) & 1;
}
