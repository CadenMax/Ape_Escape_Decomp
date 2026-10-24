#include "ctx.h"

// Eight C files in bns.0CF000 are Sony's LIBPRESS (MDEC) functions; the FMV player itself (mode 0x1B) is fmv_movie.c.
void DecDCTReset_80136000(s32 mode) {
    if (mode == 0) {
        ResetCallback();
    }

    func_801362B4(mode);
}
