#include "ctx.h"

extern u32 D_800B4E04;
extern u8 D_800E69C8;

void Camera_EndRadarView_80048768(void) {
    D_800B4E04 = 0;
    D_800E69C8 = 0;
}
