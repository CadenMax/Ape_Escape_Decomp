#include "ctx.h"

typedef struct UnkBF038 {
    s32 done;                           // 1 once the blur reached row 1; Pause_BlurStep then does nothing
    s32 row;                            // last row reached; the blur counts it down from 0xFF to 1, rows row..row-4 per frame (the end row is blurred again next frame)
} UnkBF038;

extern UnkBF038 D_800BF038_pauseBlur;
extern void Pause_BlurRow_8007F954(s32);

void Pause_BlurStep_8007FA30(void) {
    s32 row;
    s32 last;

    if (D_800BF038_pauseBlur.done == 0) {
        row = D_800BF038_pauseBlur.row;
        last = 1;

        if (row >= 4) {
            last = row - 4;
        }
        while (row >= last) {
            Pause_BlurRow_8007F954(row);
            row -= 1;
        }

        D_800BF038_pauseBlur.row = last;

        if (last == 1) {
            D_800BF038_pauseBlur.done = last;
        }
    }
}
