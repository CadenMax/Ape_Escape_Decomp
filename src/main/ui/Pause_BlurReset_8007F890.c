#include "ctx.h"

typedef struct {
    s32 unk0;
    s32 unk4;
} StructBF038;

extern StructBF038 D_800BF038_pauseBlur;

void Pause_BlurReset_8007F890(void) {
    D_800BF038_pauseBlur.unk0 = 0;
    D_800BF038_pauseBlur.unk4 = 0xFF;
}
