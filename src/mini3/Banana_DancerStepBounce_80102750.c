#include "ctx.h"

extern u8 D_80118CC8;
extern s8 D_80115E0C[];

void Banana_DancerStepBounce_80102750(void) {
    D_80118CC8++;
    if (D_80115E0C[D_80118CC8] == 0x63) {
        D_80118CC8 = 0;
    }
}
