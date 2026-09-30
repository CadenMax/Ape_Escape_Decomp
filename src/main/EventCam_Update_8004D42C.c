#include "ctx.h"
#include "player.h"
#include "game.h"
#include "camera.h"

typedef struct {
    s16 x;
    s16 y;
    s16 z;
    s16 w;
} Vec4h;

typedef struct {
    Vec4h v[4];
    s16 unk20;
    s16 unk22;
    s8 unk24;
    s8 unk25;
    s8 unk26;
    s8 unk27;
    u8 unk28;
    u8 unk29;
    u8 unk2A;
    u8 unk2B;
} StructB8D80;

extern StructB8D80 D_800B8D80_eventCam;
extern Player D_800EC2A0_player;
extern Game D_800EC410_game;
extern CameraActor *D_800B4E00_cameras;
extern u8 D_800E69A8_camFollowCam;

extern void func_800A3820(void *, s32, s32);
extern void EventCam_Start_8004D3BC(s32);
extern void Screen_Darken_800469B0(s32 arg0);
extern void Camera_PlaceBehindSpike_80048D30(CameraActor *, u16 *, s32);
extern void StageClock_Start_8005DD48(void);

void EventCam_Update_8004D42C(void) {
    Vec4h at;
    Vec4h pos;
    Vec4h playerPos;

    func_800A3820(&playerPos, 0, 8);
    playerPos.x = D_800EC2A0_player.posX;
    playerPos.y = D_800EC2A0_player.posY;
    playerPos.z = D_800EC2A0_player.posZ;
    pos = playerPos;

    if (D_800B8D80_eventCam.unk20 != 0) {
        D_800B8D80_eventCam.unk20--;
        if (D_800B8D80_eventCam.unk20 == 0) {
            if (D_800B8D80_eventCam.unk29 == 0) {
                if (D_800B8D80_eventCam.unk28 != 0) {
                    EventCam_Start_8004D3BC(D_800B8D80_eventCam.unk28 - 1);
                    D_800B8D80_eventCam.unk22 = 0;
                } else {
                    D_800EC410_game.freezeFlags = 0;
                    Camera_PlaceBehindSpike_80048D30(&D_800B4E00_cameras[D_800E69A8_camFollowCam], (u16 *)&pos, 0x333);
                    StageClock_Start_8005DD48();
                    return;
                }
            } else if (D_800B8D80_eventCam.unk24 == 0) {
                D_800EC410_game.freezeFlags = 0;
                Camera_PlaceBehindSpike_80048D30(&D_800B4E00_cameras[D_800E69A8_camFollowCam], (u16 *)&pos, 0x333);
                return;
            }
        }

        if (D_800B8D80_eventCam.unk28 == 0) {
            if (D_800B8D80_eventCam.unk20 < 5 || D_800B8D80_eventCam.unk22 != 0) {
                s32 darkness;
                if (D_800B8D80_eventCam.unk22 != 0) {
                    darkness = D_800B8D80_eventCam.unk22 * 31;
                    D_800B8D80_eventCam.unk22--;
                } else {
                    darkness = (4 - D_800B8D80_eventCam.unk20) * 31;
                }
                Screen_Darken_800469B0(darkness);
            }
        }

        at.x = D_800B8D80_eventCam.v[0].x + D_800B8D80_eventCam.v[2].x;
        at.y = D_800B8D80_eventCam.v[0].y + D_800B8D80_eventCam.v[2].y;
        at.z = D_800B8D80_eventCam.v[0].z + D_800B8D80_eventCam.v[2].z;
        D_800EC410_game.cameraEye = *(SVECTOR *)&D_800B8D80_eventCam.v[0];
        D_800EC410_game.cameraAt = *(SVECTOR *)&at;

        {
            Vec4h *p0 = &D_800B8D80_eventCam.v[0];
            Vec4h *p1 = &D_800B8D80_eventCam.v[1];
            Vec4h *p2 = &D_800B8D80_eventCam.v[2];
            Vec4h *p3 = &D_800B8D80_eventCam.v[3];

            p0->x += p1->x;
            p0->y += p1->y;
            p0->z += p1->z;
            p2->x += p3->x;
            p2->y += p3->y;
            p2->z += p3->z;
        }
    }
}
