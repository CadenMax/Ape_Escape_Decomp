#include "ctx.h"

typedef struct UnkBF038 {
    s32 unk0;
    s32 unk4;
} UnkBF038;

extern UnkBF038 D_800BF038_pauseBlur;
extern void Pause_BlurRow_8007F954(s32);

void Pause_BlurStep_8007FA30(void) {
    s32 row;
    s32 last;

    if (D_800BF038_pauseBlur.unk0 == 0) {
        row = D_800BF038_pauseBlur.unk4;
        last = 1;
        if (row >= 4) {
            last = row - 4;
        }
        while (row >= last) {
            Pause_BlurRow_8007F954(row);
            row -= 1;
        }
        D_800BF038_pauseBlur.unk4 = last;
        if (last == 1) {
            D_800BF038_pauseBlur.unk0 = last;
        }
    }
}
