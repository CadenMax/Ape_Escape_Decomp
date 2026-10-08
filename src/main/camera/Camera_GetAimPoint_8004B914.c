#include "ctx.h"
#include "player.h"
#include "camera.h"

extern Player D_800EC2A0_player;
extern CamZoneBox D_800E6980_camZoneBox;
extern void Camera_GetAimDir_8004B8A0(CameraActor *, s32, SVECTOR *);

void Camera_GetAimPoint_8004B914(CameraActor *cam, s32 mode, SVECTOR *out) {
    SVECTOR dir;

    switch (mode) {
    case 0:
        out->vx = D_800EC2A0_player.posX;
        out->vy = D_800EC2A0_player.posY - 0x80;
        out->vz = D_800EC2A0_player.posZ;
        Camera_GetAimDir_8004B8A0(cam, 0, &dir);
        out->vx += (dir.vx * cam->aimFwd) >> 12;
        out->vz += (dir.vz * cam->aimFwd) >> 12;
        out->vy += cam->aimOfsY;
        break;
    case 1:
        break;
    case 2:
        *out = D_800E6980_camZoneBox.centre;
        break;
    }
}
