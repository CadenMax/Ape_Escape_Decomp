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

s32 Camera_Create_80047204(s32 kind, Vec4s *pos) {
    CameraActor *cams;
    s32 i;

    cams = D_800B4E00_cameras;

    for (i = 0; i < 12; i++) {
        if (cams[i].type == 0) {
            cams[i].type = kind;
            *(Vec4s *)&cams[i].eye = *pos;
            cams[i].slot = i;
            cams[i].zoneIdx = 0xFF;
            Camera_InitActor_80047124(&cams[i], kind);
            D_800E6990_cameraCtl.camCount++;
            return i;
        }
    }

    return 0;
}
