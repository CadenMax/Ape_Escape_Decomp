#include "ctx.h"
#include "camera.h"

typedef struct Vec4s {
    s16 x;
    s16 y;
    s16 z;
    s16 pad;
} Vec4s;

extern CameraActor *D_800B4E00_cameras;
extern CameraCtl D_800E6990_cameraCtl;

extern void Camera_InitActor_80047124(CameraActor *, s32);

s32 Camera_Create_80047204(s32 arg0, Vec4s *arg1) {
    CameraActor *base;
    s32 i;

    base = D_800B4E00_cameras;
    for (i = 0; i < 12; i++) {
        if (base[i].type == 0) {
            base[i].type = arg0;
            *(Vec4s *)&base[i].eye = *arg1;
            base[i].slot = i;
            base[i].zoneIdx = 0xFF;
            Camera_InitActor_80047124(&base[i], arg0);
            D_800E6990_cameraCtl.camCount++;
            return i;
        }
    }
    return 0;
}
