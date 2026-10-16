#include "ctx.h"
#include "game.h"
#include "camera.h"

extern CameraCtl D_800E6990_cameraCtl;
extern Game D_800EC410_game;

void Camera_MoveCurrent_800476B0(s32 dx, s32 dy, s32 dz) {
    CameraActor *cam = D_800E6990_cameraCtl.cur;

    if (D_800E6990_cameraCtl.radarView != 1 && !(D_800EC410_game.freezeFlags & 1)) {
        cam->eye.vx += dx;
        cam->eye.vy += dy;
        cam->eye.vz += dz;
        cam->at.vx += dx;
        cam->at.vy += dy;
        cam->at.vz += dz;
    }
}
