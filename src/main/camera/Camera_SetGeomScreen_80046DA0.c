#include "ctx.h"
#include "camera.h"

// volatile: keeps the store from folding %lo into the sh (target builds the full address first); needed for the byte match
extern volatile CameraCtl D_800E6990_cameraCtl;
extern s32 func_8002FB10(u16 arg0);

void Camera_SetGeomScreen_80046DA0(s16 dist) {
    D_800E6990_cameraCtl.geomScreen = dist;
    func_8002FB10(dist & 0xFFFF);
}
