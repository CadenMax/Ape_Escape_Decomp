#include "ctx.h"

typedef struct {
    u32 unk0;
    u32 unk4;
} Unk8013C820;

extern Unk8013C820 D_8013C820_savedVramRects[];

Unk8013C820 *Cutscene_GetVramRect_8013BC04(s32 idx) {
    return &D_8013C820_savedVramRects[idx];
}
