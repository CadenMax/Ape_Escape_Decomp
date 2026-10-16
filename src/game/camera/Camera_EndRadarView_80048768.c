#include "ctx.h"

extern u32 D_800B4E04_radarTarget;
extern u8 D_800E69C8_camRadarView;

void Camera_EndRadarView_80048768(void) {
    D_800B4E04_radarTarget = 0;
    D_800E69C8_camRadarView = 0;
}
