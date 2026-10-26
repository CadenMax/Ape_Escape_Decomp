#include "ctx.h"
#include "banana.h"

extern u8 D_80118CC8_bobFrame;

void Banana_DancerSetBounce_8010278C(s32 obj, u8 frame) {
    D_80118CC8_bobFrame = frame;
}
