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

extern EventCam D_800B8D80_eventCam;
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

    if (D_800B8D80_eventCam.framesLeft != 0) {
        D_800B8D80_eventCam.framesLeft--;
        if (D_800B8D80_eventCam.framesLeft == 0) {
            if (D_800B8D80_eventCam.inSequence == 0) {
                if (D_800B8D80_eventCam.next != 0) {
                    EventCam_Start_8004D3BC(D_800B8D80_eventCam.next - 1);
                    D_800B8D80_eventCam.fade = 0;
                } else {
                    D_800EC410_game.freezeFlags = 0;
                    Camera_PlaceBehindSpike_80048D30(&D_800B4E00_cameras[D_800E69A8_camFollowCam], (u16 *)&pos, 0x333);
                    StageClock_Start_8005DD48();
                    return;
                }
            } else if (D_800B8D80_eventCam.seqLeft == 0) {
                D_800EC410_game.freezeFlags = 0;
                Camera_PlaceBehindSpike_80048D30(&D_800B4E00_cameras[D_800E69A8_camFollowCam], (u16 *)&pos, 0x333);
                return;
            }
        }

        if (D_800B8D80_eventCam.next == 0) {
            if (D_800B8D80_eventCam.framesLeft < 5 || D_800B8D80_eventCam.fade != 0) {
                s32 darkness;
                if (D_800B8D80_eventCam.fade != 0) {
                    darkness = D_800B8D80_eventCam.fade * 31;
                    D_800B8D80_eventCam.fade--;
                } else {
                    darkness = (4 - D_800B8D80_eventCam.framesLeft) * 31;
                }
                Screen_Darken_800469B0(darkness);
            }
        }

        at.x = D_800B8D80_eventCam.eye.vx + D_800B8D80_eventCam.dir.vx;
        at.y = D_800B8D80_eventCam.eye.vy + D_800B8D80_eventCam.dir.vy;
        at.z = D_800B8D80_eventCam.eye.vz + D_800B8D80_eventCam.dir.vz;
        D_800EC410_game.cameraEye = D_800B8D80_eventCam.eye;
        D_800EC410_game.cameraAt = *(SVECTOR *)&at;

        {
            SVECTOR *p0 = &D_800B8D80_eventCam.eye;
            SVECTOR *p1 = &D_800B8D80_eventCam.eyeStep;
            SVECTOR *p2 = &D_800B8D80_eventCam.dir;
            SVECTOR *p3 = &D_800B8D80_eventCam.dirStep;

            p0->vx += p1->vx;
            p0->vy += p1->vy;
            p0->vz += p1->vz;
            p2->vx += p3->vx;
            p2->vy += p3->vy;
            p2->vz += p3->vz;
        }
    }
}
