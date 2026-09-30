#include "ctx.h"
#include "game.h"
#include "camera.h"

extern CameraCtl D_800E6990_cameraCtl;
extern Game D_800EC410_game;

void Camera_MoveCurrent_800476B0(s32 arg0, s32 arg1, s32 arg2) {
    CameraActor *p = D_800E6990_cameraCtl.cur;

    if (D_800E6990_cameraCtl.radarView != 1 && !(D_800EC410_game.freezeFlags & 1)) {
        p->eye.vx += arg0;
        p->eye.vy += arg1;
        p->eye.vz += arg2;
        p->at.vx += arg0;
        p->at.vy += arg1;
        p->at.vz += arg2;
    }
}
