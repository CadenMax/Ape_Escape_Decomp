#include "ctx.h"

extern u32 D_800DFEBC_seenCutscenes;

s32 func_80096648(s32 arg0) {
    return (D_800DFEBC_seenCutscenes >> arg0) & 1;
}
