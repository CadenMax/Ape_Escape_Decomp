#include "ctx.h"

typedef struct {
    s32 unk0; s32 unk4; s32 unk8; s32 unkC;
    s32 unk10; s32 unk14; s32 unk18; s32 unk1C;
} UnkStruct_800DF898;

extern UnkStruct_800DF898 D_800DF898_debugText;

void DebugText_SavePos_8008C4BC(void) {
    UnkStruct_800DF898 *p;
    s32 a, b, c, d;

    p = &D_800DF898_debugText;
    a = p->unk0;
    b = p->unk4;
    c = p->unk8;
    d = p->unkC;
    p->unk10 = a;
    p->unk14 = b;
    p->unk18 = c;
    p->unk1C = d;
}
