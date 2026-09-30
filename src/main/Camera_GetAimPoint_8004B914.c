#include "ctx.h"
#include "player.h"
#include "camera.h"

typedef struct {
    s16 x;
    s16 y;
    s16 z;
    s16 w;
} Vec4s;

extern Player D_800EC2A0_player;
extern Vec4s D_800E6980_camZoneBox;
extern void Camera_GetAimDir_8004B8A0(CameraActor *, s32, SVECTOR *);

void Camera_GetAimPoint_8004B914(CameraActor *cam, s32 mode, Vec4s *out) {
    SVECTOR dir;

    switch (mode) {
    case 0:
        out->x = D_800EC2A0_player.posX;
        out->y = D_800EC2A0_player.posY - 0x80;
        out->z = D_800EC2A0_player.posZ;
        Camera_GetAimDir_8004B8A0(cam, 0, &dir);
        out->x += (dir.vx * cam->aimFwd) >> 12;
        out->z += (dir.vz * cam->aimFwd) >> 12;
        out->y += cam->aimUp;
        break;
    case 1:
        break;
    case 2:
        *out = D_800E6980_camZoneBox;
        break;
    }
}
