#include "ctx.h"

typedef struct {
    s32 done;                           // 1 once the blur reached row 1; Pause_BlurStep then does nothing
    s32 row;                            // last row reached; the blur counts it down from 0xFF to 1, rows row..row-4 per frame (the end row is blurred again next frame)
} StructBF038;

extern StructBF038 D_800BF038_pauseBlur;

void Pause_BlurReset_8007F890(void) {
    D_800BF038_pauseBlur.done = 0;
    D_800BF038_pauseBlur.row = 0xFF;
}
