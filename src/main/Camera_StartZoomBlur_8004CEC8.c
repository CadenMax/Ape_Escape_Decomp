#include "ctx.h"

extern u8 D_800AF210;

// // Starts the zoom-blur afterimage for arg0 frames (D_800AF210, counted down by func_8004CED4)
void Camera_StartZoomBlur_8004CEC8(u8 arg0) {
    D_800AF210 = arg0;
}
