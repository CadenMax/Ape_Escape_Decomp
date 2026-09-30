#include "ctx.h"

extern u16 D_800BCEC0_raceFlags;
extern s16 D_800BCF28;
extern u8 *D_800BCF2C_modelPrimCursor;
extern s16 D_800BCE98_bufIdx;
extern u8 D_8016F980[];

void Ski_ResetModelPrims_80117240(s16 arg0) {
    if (!(D_800BCEC0_raceFlags & 0x400)) {
        D_800BCF28 = 0;
        D_800BCF2C_modelPrimCursor = D_8016F980 + (D_800BCE98_bufIdx << 13);
    } else {
        D_800BCF28 = 0x400;
        D_800BCF2C_modelPrimCursor = D_8016F980 + (D_800BCE98_bufIdx << 13);
        if (arg0 != 0) {
            D_800BCF2C_modelPrimCursor += 0x1000;
        }
    }
}
