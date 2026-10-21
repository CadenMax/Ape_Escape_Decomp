#include "ctx.h"

// The eight C files in bns.0CF000 are Sony's LIBPRESS (MDEC) functions; the FMV player itself (mode 0x1B, func_801385B0) is outside them.
void DecDCTReset_80136000(s32 mode) {
    if (mode == 0) {
        ResetCallback();
    }

    func_801362B4(mode);
}
