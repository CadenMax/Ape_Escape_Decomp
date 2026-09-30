#include "ctx.h"

typedef struct {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    s32 unkC;
    s32 unk10;
    s32 unk14;
    s32 unk18;
    s32 unk1C;
} UnkStruct_800DF898;

extern UnkStruct_800DF898 D_800DF898_debugText;

void DebugText_RestorePos_8008C4E8(void) {
    s32 a = D_800DF898_debugText.unk10;
    s32 b = D_800DF898_debugText.unk14;
    s32 c = D_800DF898_debugText.unk18;
    s32 d = D_800DF898_debugText.unk1C;
    D_800DF898_debugText.unk0 = a;
    D_800DF898_debugText.unk4 = b;
    D_800DF898_debugText.unk8 = c;
    D_800DF898_debugText.unkC = d;
}
