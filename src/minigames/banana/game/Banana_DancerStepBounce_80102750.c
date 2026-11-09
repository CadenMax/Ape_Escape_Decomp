#include "ctx.h"
#include "banana.h"

// Data other files use too (declared in their headers), defined in the file that owns it.
s8 D_80115E0C_bobTable[] = {
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 2, 2, 4, 4, 5, 5, 6, 6, 6,
    6, 5, 5, 4, 4, 2, 2, 0, 0, 0, 0, 99, 0, 0, 0,
};

void Banana_DancerStepBounce_80102750(void) {
    D_80118CC8_bobFrame++;
    if (D_80115E0C_bobTable[D_80118CC8_bobFrame] == 0x63) {
        D_80118CC8_bobFrame = 0;
    }
}
