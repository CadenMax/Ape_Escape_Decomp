#include "ctx.h"

typedef struct {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    s32 unkC;
} Struct_800DF898;

extern Struct_800DF898 D_800DF898_debugText;

void DebugText_SetPos_8008C4A0(s32 arg0, s32 arg1) {
    D_800DF898_debugText.unk0 = arg0;
    D_800DF898_debugText.unk4 = arg1;
    D_800DF898_debugText.unk8 = 0;
    D_800DF898_debugText.unkC = 0;
}
