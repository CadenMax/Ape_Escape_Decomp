#include "ctx.h"

extern u8 D_800AF210_zoomBlurTimer;

// Starts the zoom-blur afterimage for count frames (D_800AF210_zoomBlurTimer, counted down by Camera_DrawZoomBlur_8004CED4)
void Camera_StartZoomBlur_8004CEC8(u8 count) {
    D_800AF210_zoomBlurTimer = count;
}
