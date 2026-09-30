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

void Camera_TrackFocus_80048DF0(CameraActor *arg0) {
    ScratchStruct *sc;

    sc = (ScratchStruct *)0x1F800000;
    arg0->facing = Math_AngleXZ_80046360(-(s16)sc->unk40, -(s16)sc->unk44);
    arg0->yawDiff = (arg0->yaw - arg0->facing + 0x1000) % 0x1000;
    if (arg0->yawDiff > 0x800) {
        arg0->yawDiff -= 0x1000;
    }
    Camera_FocusFacing_80047380(arg0);
    if ((u16)D_800E5560_padLeftMag >= 0x65) {
        arg0->moveFrames += (arg0->moveFrames < 0xFF);
    } else {
        arg0->moveFrames = 0;
    }
    if (D_800E5560_padLeftMag == 0 && arg0->lastFocusX == (s16)sc->unk10 &&
        arg0->lastFocusY == (s16)sc->unk1A && arg0->lastFocusZ == (s16)sc->unk14) {
        arg0->stillFrames += (arg0->stillFrames < 0xFF);
    } else {
        arg0->stillFrames = 0;
    }
    arg0->turnRate = ((s16)sc->unk44 * arg0->prevFocusDir.vx -
                   (s16)sc->unk40 * arg0->prevFocusDir.vz) >> 12;
    arg0->prevFocusDir = *(SVECTOR *)&sc->unk40;
}
