#include "ctx.h"

extern s32 D_800DF860_debugLog[8];
extern s16 D_800DF880_debugLogValues[8];
extern u8 D_800DF890_debugLogAge[8];
extern u8 D_800B3684_debugLogCount;

extern void DebugText_Printf_8008C7D0(s32, s16);

void DebugText_Log_8008D144(s32 text, s32 value) {
    s32 i;

    if (value == -1) {
        for (i = 7; i >= 0; i--) {
            D_800DF860_debugLog[i] = 0;
        }

        D_800B3684_debugLogCount = 0;
        return;
    }

    if (text == 0) {
        for (i = 0; i < D_800B3684_debugLogCount; i++) {
            if (D_800DF860_debugLog[i] != 0) {
                D_800DF890_debugLogAge[i] += (D_800DF890_debugLogAge[i] != 0) ? (D_800DF890_debugLogAge[i] < 0xFF) : 0;
                if (D_800DF890_debugLogAge[i] < 0x50) {
                    DebugText_Printf_8008C7D0(D_800DF860_debugLog[i], D_800DF880_debugLogValues[i]);
                }
            }
        }
    } else {
        D_800DF860_debugLog[D_800B3684_debugLogCount] = text;
        D_800DF880_debugLogValues[D_800B3684_debugLogCount] = value;
        D_800DF890_debugLogAge[D_800B3684_debugLogCount] = 1;
        D_800B3684_debugLogCount = (D_800B3684_debugLogCount + 1) % 8;
    }
}
