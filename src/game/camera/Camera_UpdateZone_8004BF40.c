#include "ctx.h"
#include "player.h"
#include "game.h"
#include "camera.h"

typedef struct {
    s16 vx;                             // SVECTOR vx (local copy of SVECTOR)
    s16 vy;                             // SVECTOR vy (local copy of SVECTOR)
    s16 vz;                             // SVECTOR vz (local copy of SVECTOR)
    s16 unk6;
} Vec4s;

extern CamZoneBox D_800E6980_camZoneBox;
extern CameraCtl D_800E6990_cameraCtl;
extern u8 D_800E699D_camZone;
extern CameraActor *D_800B4E00_cameras;
extern Player D_800EC2A0_player;
extern Game D_800EC410_game;

extern void memset(void *, s32, s32);
extern s32 Camera_FindZone_8004BDB8(Vec4s *);
extern void Camera_Free_800472B0(s32);
extern void Camera_Select_80046E08(void);
extern s32 Camera_StartScript_8004BB88(s32, s32, s32);

void Camera_UpdateZone_8004BF40(void) {
    Vec4s probe;
    Vec4s pos;
    CameraZone *nodes;
    CameraZone *prev;
    CameraActor *cam;
    s32 next;
    s32 idx;
    s32 camIdx;
    u16 flags;

    memset(&pos, 0, 8);
    pos.vx = D_800EC2A0_player.posX;
    pos.vy = D_800EC2A0_player.posY - 0x80;
    pos.vz = D_800EC2A0_player.posZ;
    probe = pos;
    nodes = D_800E6990_cameraCtl.zones;

    if (D_800E6990_cameraCtl.zoneDelay != 0) {
        D_800E6990_cameraCtl.zoneDelay--;
    }

    next = Camera_FindZone_8004BDB8(&probe);
    if (next == -1) {
        next = 0xFF;
    }

    if (next == D_800E6990_cameraCtl.zone) {
        return;
    }

    if (D_800E6990_cameraCtl.zoneDelay == 0) {
        D_800E6990_cameraCtl.zoneDelay = 1;
    }

    if (D_800E6990_cameraCtl.zoneDelay != 1) {
        return;
    }

    D_800E6990_cameraCtl.zoneDelay = 0;

    if (next == 0xFF) {
        if (D_800E6990_cameraCtl.zone != 0xFF) {
            prev = &nodes[D_800E6990_cameraCtl.zone];
            flags = prev->flags;
            if ((flags & 0xF) != 0) {
                if (((flags & 0x6000) == 0) || ((flags & 0x6000) == 0x6000)) {
                    Camera_Free_800472B0(flags & 0xF);
                }
            }

            D_800E6990_cameraCtl.scriptCam = 0xFF;
            D_800E6990_cameraCtl.useEyeY = 0;
            D_800E6990_cameraCtl.useDist = 0;
            D_800E6990_cameraCtl.forceFollow = 0;
            Camera_Select_80046E08();
        }
    } else {
        if (D_800E6990_cameraCtl.zone != 0xFF) {
            prev = &nodes[D_800E6990_cameraCtl.zone];
            flags = prev->flags;
            if (((flags & 0xF) != 0) && ((flags & 0x6000) == 0)) {
                Camera_Free_800472B0(flags & 0xF);
            }
        }

        D_800E6990_cameraCtl.useEyeY = 0;
        D_800E6990_cameraCtl.useDist = 0;
        D_800E6990_cameraCtl.forceFollow = 0;
        D_800E6990_cameraCtl.scriptCam = 0xFF;

        if (next >= 0) {
            D_800E6980_camZoneBox.centre.vx = nodes[next].x;
            D_800E6980_camZoneBox.centre.vy = nodes[next].y;
            D_800E6980_camZoneBox.centre.vz = nodes[next].z;
            D_800E6980_camZoneBox.half.vx = nodes[next].w / 2;
            D_800E6980_camZoneBox.half.vy = nodes[next].h / 2;
            D_800E6980_camZoneBox.half.vz = nodes[next].d / 2;
        }

        if ((nodes[next].flags & 0x8000) == 0) {
            nodes[next].flags |= 0x8000;
        }

        idx = nodes[next].flags & 0xF;
        if (idx != 0) {
            D_800E6990_cameraCtl.scriptCam = idx;
            cam = &D_800B4E00_cameras[D_800E6990_cameraCtl.scriptCam];
            cam->timer = cam->duration;

            if ((nodes[next].flags & 0x6000) == 0) {
                cam->eye = D_800EC410_game.cameraEye;
                cam->at = D_800EC410_game.cameraAt;
            }
        } else {
            if ((nodes[next].flags & 0x6000) == 0x4000) {
                camIdx = Camera_StartScript_8004BB88(nodes[next].script, 1, 1);
            } else {
                camIdx = Camera_StartScript_8004BB88(nodes[next].script, 0, 1);
            }

            nodes[next].flags = (nodes[next].flags & 0xFFF0) | (camIdx & 0xF);
            D_800B4E00_cameras[camIdx].zoneIdx = next;
        }
    }

    D_800E699D_camZone = next;
}
