#include "ctx.h"
#include "banana.h"

extern u8 D_80118CC8_bobFrame;
extern s8 D_80115E0C_bobTable[];

void Banana_DancerStepBounce_80102750(void) {
    D_80118CC8_bobFrame++;
    if (D_80115E0C_bobTable[D_80118CC8_bobFrame] == 0x63) {
        D_80118CC8_bobFrame = 0;
    }
}
