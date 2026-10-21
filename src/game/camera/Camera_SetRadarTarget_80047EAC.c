#include "ctx.h"
#include "gadget.h"

extern Gadgets D_800F51E0_gadgets;
extern s32 D_800B4E04_radarTarget;
extern s32 Radar_CloseUpAvailable_8004690C(void);

void Camera_SetRadarTarget_80047EAC(void) {
    if ((Radar_CloseUpAvailable_8004690C() == 0) || (D_800F51E0_gadgets.u.radar.hasTarget == 0)) {
        D_800B4E04_radarTarget = 0;
        return;
    }

    D_800B4E04_radarTarget = (s32)D_800F51E0_gadgets.u.radar.target;
}
