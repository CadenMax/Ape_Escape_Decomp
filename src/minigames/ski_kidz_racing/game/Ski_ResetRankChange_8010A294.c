#include "ctx.h"
#include "ski.h"

// Data other files use too (declared in their headers), defined in the file that owns it.
s16 D_801403B4_rankChangeTimer = 0;

void Ski_ResetRankChange_8010A294(void) {
    D_801403B4_rankChangeTimer = 0;
}
