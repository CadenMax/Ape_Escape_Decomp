#include "ctx.h"

extern s32 D_800DF860[8];
extern s16 D_800DF880[8];
extern u8 D_800DF890[8];
extern u8 D_800B3684;

extern void DebugText_Printf_8008C7D0(s32, s16);

void DebugText_Log_8008D144(s32 arg0, s32 arg1) {
    s32 i;

    if (arg1 == -1) {
        for (i = 7; i >= 0; i--) {
            D_800DF860[i] = 0;
        }
        D_800B3684 = 0;
        return;
    }
    if (arg0 == 0) {
        for (i = 0; i < D_800B3684; i++) {
            if (D_800DF860[i] != 0) {
                D_800DF890[i] += (D_800DF890[i] != 0) ? (D_800DF890[i] < 0xFF) : 0;
                if (D_800DF890[i] < 0x50) {
                    DebugText_Printf_8008C7D0(D_800DF860[i], D_800DF880[i]);
                }
            }
        }
    } else {
        D_800DF860[D_800B3684] = arg0;
        D_800DF880[D_800B3684] = arg1;
        D_800DF890[D_800B3684] = 1;
        D_800B3684 = (D_800B3684 + 1) % 8;
    }
}
