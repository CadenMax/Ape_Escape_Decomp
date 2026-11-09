#include "ctx.h"
#include "ski.h"

// Split screen: the second view's model packets start this far into the frame's 0x2000-byte buffer.
#define MODEL_PRIM_VIEW_BYTES 0x1000

// Data other files use too (declared in their headers), defined in the file that owns it.
s16 D_80140460_modelPrimWords = 0;
u8 *D_80140464_modelPrimCursor = 0;

void Ski_ResetModelPrims_80117240(s16 view) {
    if (!(D_801403F8_raceFlags & SKI_RACE_MATCH_RACE)) {
        D_80140460_modelPrimWords = 0;
        D_80140464_modelPrimCursor = D_8016F980_modelPrimBufs + (D_801403D0_bufIdx << 13);
    } else {
        D_80140460_modelPrimWords = 0x400;
        D_80140464_modelPrimCursor = D_8016F980_modelPrimBufs + (D_801403D0_bufIdx << 13);

        if (view != 0) {
            D_80140464_modelPrimCursor += MODEL_PRIM_VIEW_BYTES;
        }
    }
}
