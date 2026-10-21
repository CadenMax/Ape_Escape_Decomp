#include "ctx.h"
#include "camera.h"

typedef struct {
    u8 pad0[0x10];
    u16 focusX;                         // scratchpad focus x
    u16 unk12;
    u16 focusZ;                         // scratchpad focus z
    u8 pad16[0x1A - 0x16];
    u16 posY;                           // focus object's position y (s16): Player.posY (Camera_FocusSpike), or the radar target's posY, +0x180 when its height is negative (Camera_FocusRadarTarget)
    u8 pad1C[0x40 - 0x1C];
    u16 focusDirX;                      // scratchpad focusDir x
    u16 unk42;
    u16 focusDirZ;                      // scratchpad focusDir z
} ScratchStruct;

extern s32 Math_AngleXZ_80046360(s32 arg0, s32 arg1);
extern s32 Camera_FocusFacing_80047380(void *arg0);
extern u32 D_800E5560_padLeftMag;

void Camera_TrackFocus_80048DF0(CameraActor *cam) {
    ScratchStruct *sc;

    sc = (ScratchStruct *)0x1F800000;
    cam->behindYaw = Math_AngleXZ_80046360(-(s16)sc->focusDirX, -(s16)sc->focusDirZ);
    cam->yawDiff = (cam->yaw - cam->behindYaw + 0x1000) % 0x1000;
    if (cam->yawDiff > 0x800) {
        cam->yawDiff -= 0x1000;
    }

    Camera_FocusFacing_80047380(cam);

    if ((u16)D_800E5560_padLeftMag >= 0x65) {
        cam->moveFrames += (cam->moveFrames < 0xFF);
    } else {
        cam->moveFrames = 0;
    }

    if (D_800E5560_padLeftMag == 0 && cam->lastFocusX == (s16)sc->focusX &&
        cam->lastPosY == (s16)sc->posY && cam->lastFocusZ == (s16)sc->focusZ) {
        cam->stillFrames += (cam->stillFrames < 0xFF);
    } else {
        cam->stillFrames = 0;
    }

    cam->turnRate = ((s16)sc->focusDirZ * cam->prevFocusDir.vx -
                   (s16)sc->focusDirX * cam->prevFocusDir.vz) >> 12;
    cam->prevFocusDir = *(SVECTOR *)&sc->focusDirX;
}
