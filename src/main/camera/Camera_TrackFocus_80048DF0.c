#include "ctx.h"
#include "camera.h"

typedef struct {
    u8 pad0[0x10];
    u16 unk10;
    u16 unk12;
    u16 unk14;
    u8 pad16[0x1A - 0x16];
    u16 unk1A;
    u8 pad1C[0x40 - 0x1C];
    u16 unk40;
    u16 unk42;
    u16 unk44;
} ScratchStruct;

extern s32 Math_AngleXZ_80046360(s32 arg0, s32 arg1);
extern s32 Camera_FocusFacing_80047380(void *arg0);
extern u32 D_800E5560_padLeftMag;

void Camera_TrackFocus_80048DF0(CameraActor *cam) {
    ScratchStruct *sc;

    sc = (ScratchStruct *)0x1F800000;
    cam->facing = Math_AngleXZ_80046360(-(s16)sc->unk40, -(s16)sc->unk44);
    cam->yawDiff = (cam->yaw - cam->facing + 0x1000) % 0x1000;
    if (cam->yawDiff > 0x800) {
        cam->yawDiff -= 0x1000;
    }
    Camera_FocusFacing_80047380(cam);
    if ((u16)D_800E5560_padLeftMag >= 0x65) {
        cam->moveFrames += (cam->moveFrames < 0xFF);
    } else {
        cam->moveFrames = 0;
    }
    if (D_800E5560_padLeftMag == 0 && cam->lastFocusX == (s16)sc->unk10 &&
        cam->lastFocusY == (s16)sc->unk1A && cam->lastFocusZ == (s16)sc->unk14) {
        cam->stillFrames += (cam->stillFrames < 0xFF);
    } else {
        cam->stillFrames = 0;
    }
    cam->turnRate = ((s16)sc->unk44 * cam->prevFocusDir.vx -
                   (s16)sc->unk40 * cam->prevFocusDir.vz) >> 12;
    cam->prevFocusDir = *(SVECTOR *)&sc->unk40;
}
