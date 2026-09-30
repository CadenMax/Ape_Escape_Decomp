#include "ctx.h"
#include "player.h"
#include "game.h"
#include "camera.h"

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
} Vec4s;

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    s16 unkA;
    s16 unkC;
    s16 unkE;
} Struct6980;

extern Struct6980 D_800E6980_camZoneBox;
extern CameraCtl D_800E6990_cameraCtl;
extern u8 D_800E699D_camZone;
extern CameraActor *D_800B4E00_cameras;
extern Player D_800EC2A0_player;
extern Game D_800EC410_game;

extern void func_800A3820(void *, s32, s32);
extern s32 Camera_FindZone_8004BDB8(Vec4s *);
extern void Camera_Free_800472B0(s32);
extern void Camera_Select_80046E08(void);
extern s32 Camera_StartScript_8004BB88(s32, s32, s32);

void Camera_UpdateZone_8004BF40(void) {
    Vec4s sp10;
    Vec4s sp18;
    CameraZone *nodes;
    CameraZone *p;
    CameraActor *e;
    s32 var_s1;
    s32 idx;
    s32 ret;
    u16 flags;

    func_800A3820(&sp18, 0, 8);
    sp18.unk0 = D_800EC2A0_player.posX;
    sp18.unk2 = D_800EC2A0_player.posY - 0x80;
    sp18.unk4 = D_800EC2A0_player.posZ;
    sp10 = sp18;
    nodes = D_800E6990_cameraCtl.zones;
    if (D_800E6990_cameraCtl.zoneDelay != 0) {
        D_800E6990_cameraCtl.zoneDelay--;
    }
    var_s1 = Camera_FindZone_8004BDB8(&sp10);
    if (var_s1 == -1) {
        var_s1 = 0xFF;
    }
    if (var_s1 == D_800E6990_cameraCtl.zone) {
        return;
    }
    if (D_800E6990_cameraCtl.zoneDelay == 0) {
        D_800E6990_cameraCtl.zoneDelay = 1;
    }
    if (D_800E6990_cameraCtl.zoneDelay != 1) {
        return;
    }
    D_800E6990_cameraCtl.zoneDelay = 0;
    if (var_s1 == 0xFF) {
        if (D_800E6990_cameraCtl.zone != 0xFF) {
            p = &nodes[D_800E6990_cameraCtl.zone];
            flags = p->flags;
            if ((flags & 0xF) != 0) {
                if (((flags & 0x6000) == 0) || ((flags & 0x6000) == 0x6000)) {
                    Camera_Free_800472B0(flags & 0xF);
                }
            }
            D_800E6990_cameraCtl.zoneCam = 0xFF;
            D_800E6990_cameraCtl.useEyeY = 0;
            D_800E6990_cameraCtl.useDist = 0;
            D_800E6990_cameraCtl.forceFollow = 0;
            Camera_Select_80046E08();
        }
    } else {
        if (D_800E6990_cameraCtl.zone != 0xFF) {
            p = &nodes[D_800E6990_cameraCtl.zone];
            flags = p->flags;
            if (((flags & 0xF) != 0) && ((flags & 0x6000) == 0)) {
                Camera_Free_800472B0(flags & 0xF);
            }
        }
        D_800E6990_cameraCtl.useEyeY = 0;
        D_800E6990_cameraCtl.useDist = 0;
        D_800E6990_cameraCtl.forceFollow = 0;
        D_800E6990_cameraCtl.zoneCam = 0xFF;
        if (var_s1 >= 0) {
            D_800E6980_camZoneBox.unk0 = nodes[var_s1].x;
            D_800E6980_camZoneBox.unk2 = nodes[var_s1].y;
            D_800E6980_camZoneBox.unk4 = nodes[var_s1].z;
            D_800E6980_camZoneBox.unk8 = nodes[var_s1].w / 2;
            D_800E6980_camZoneBox.unkA = nodes[var_s1].h / 2;
            D_800E6980_camZoneBox.unkC = nodes[var_s1].d / 2;
        }
        if ((nodes[var_s1].flags & 0x8000) == 0) {
            nodes[var_s1].flags |= 0x8000;
        }
        idx = nodes[var_s1].flags & 0xF;
        if (idx != 0) {
            D_800E6990_cameraCtl.zoneCam = idx;
            e = &D_800B4E00_cameras[D_800E6990_cameraCtl.zoneCam];
            e->timer = e->duration;
            if ((nodes[var_s1].flags & 0x6000) == 0) {
                e->eye = D_800EC410_game.cameraEye;
                e->at = D_800EC410_game.cameraAt;
            }
        } else {
            if ((nodes[var_s1].flags & 0x6000) == 0x4000) {
                ret = Camera_StartScript_8004BB88(nodes[var_s1].script, 1, 1);
            } else {
                ret = Camera_StartScript_8004BB88(nodes[var_s1].script, 0, 1);
            }
            nodes[var_s1].flags = (nodes[var_s1].flags & 0xFFF0) | (ret & 0xF);
            D_800B4E00_cameras[ret].zoneIdx = var_s1;
        }
    }
    D_800E699D_camZone = var_s1;
}
