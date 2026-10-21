#include "ctx.h"
#include "player.h"
#include "game.h"
#include "camera.h"

typedef struct {
    s16 x;
    s16 y;
    s16 z;
} Vec3s;

extern CameraCtl D_800E6990_cameraCtl;
extern CameraActor *D_800B4E00_cameras;
extern Player D_800EC2A0_player;
extern Game D_800EC410_game;
extern void Camera_SetCurrent_80046DCC(s32);
extern s32 Camera_IsSpecterLandRide_8004A960(void);
extern s32 Camera_ResetFollowToEye_80049534(void);
extern void VectorNormalSS(Vec3s *, Vec3s *);

void Camera_Select_80046E08(void) {
    Vec3s dir;
    CameraActor *to;
    CameraActor *from;
    s32 idx;
    s32 kind;
    s32 mode;
    u8 cur;

    idx = D_800E6990_cameraCtl.followCam;
    kind = 1;

    if (D_800E6990_cameraCtl.scriptCam != 0xFF) {
        idx = D_800E6990_cameraCtl.scriptCam;
        kind = 4;

        if (D_800B4E00_cameras[idx].zoneMode == 1) {
            kind = 5;
        }
    }

    if (D_800E6990_cameraCtl.forceFollow != 0) {
        idx = D_800E6990_cameraCtl.followCam;
        kind = 1;
    }

    if (D_800E6990_cameraCtl.radarView == 1) {
        idx = D_800E6990_cameraCtl.radarCam;
        kind = 3;
    }

    if ((D_800E6990_cameraCtl.lookMode == 1 || D_800E6990_cameraCtl.slingshotAim == 1) && Camera_IsSpecterLandRide_8004A960() == 0) {
        idx = D_800E6990_cameraCtl.lookCam;
        kind = 2;
    }

    if (D_800E6990_cameraCtl.forced != 0) {
        idx = D_800E6990_cameraCtl.scriptCam;
        kind = 4;
    }

    cur = D_800E6990_cameraCtl.selIdx;
    if (cur == idx) {
        return;
    }

    mode = 0;

    if (cur == D_800E6990_cameraCtl.lookCam || idx == D_800E6990_cameraCtl.lookCam) {
        mode = 2;
    } else if (kind == 3 || D_800E6990_cameraCtl.selKind == 3) {
        mode = 3;
    } else if (kind == 5) {
        from = &D_800B4E00_cameras[cur];
        to = &D_800B4E00_cameras[idx];
        if (to->snap != 0) {
            mode = 3;
        } else {
            dir.x = D_800EC2A0_player.posX - from->eye.vx;
            dir.y = 0;
            dir.z = D_800EC2A0_player.posZ - from->eye.vz;
            VectorNormalSS(&dir, &dir);

            if (to->lookDir.vx * dir.x + to->lookDir.vz * dir.z < 0) {
                return;
            }
        }
    } else if (kind == 1 && (u8)(D_800E6990_cameraCtl.selKind - 4) < 2) {
        mode = 1;
        Camera_ResetFollowToEye_80049534();
    }

    D_800E6990_cameraCtl.blend = 0x80;
    D_800E6990_cameraCtl.blendMode = mode;

    if (kind == 4 && D_800E6990_cameraCtl.forced != 0) {
        D_800E6990_cameraCtl.blend = 0;
    }

    D_800E6990_cameraCtl.fromEye = D_800EC410_game.cameraEye;
    D_800E6990_cameraCtl.fromAt = D_800EC410_game.cameraAt;
    D_800E6990_cameraCtl.selIdx = idx;
    D_800E6990_cameraCtl.selKind = kind;
    Camera_SetCurrent_80046DCC(idx);
}
