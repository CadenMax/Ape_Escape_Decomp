#include "ctx.h"
#include "pad.h"
#include "camera.h"

typedef struct Scratch {
    u8 pad0[0x10];
    u16 focusX;                         // scratchpad focus x
    u16 focusY;                         // scratchpad focus y
    u16 focusZ;                         // scratchpad focus z
    u8 pad16[0x2C - 0x16];
    s32 groundY;                        // ground height under the focus: Player.groundY (Camera_FocusSpike), or Ground_GetHeight at the radar target's focus (Camera_UpdateRadar)
    u8 pad30[0x40 - 0x30];
    u16 focusDirX;                      // scratchpad focusDir x
    u16 unk42;
    u16 focusDirZ;                      // scratchpad focusDir z
} Scratch;

extern u8 D_800E69C8_camRadarView;
extern s32 D_800B4E04_radarTarget;
extern CameraCtl D_800E6990_cameraCtl;
extern Pad D_800E53E0_pad;

extern void Sound_PlaySE_800878D0(s32);
extern s16 Ground_GetHeight_80043420(s32 arg0, s32 arg1, s32 arg2);
extern s32 Math_AngleXZ_80046360(s32 arg0, s32 arg1);
extern void Camera_FollowStep_80049614(CameraActor *, s32);
extern void Camera_EndRadarView_80048768(void);
extern void Camera_ExitLook_80048450(void);
extern s32 Radar_CloseUpAvailable_8004690C(void);
extern s32 Radar_CanTrackMonkey_8009A25C(s32);
extern void Camera_SetRadarTarget_80047EAC(void);
extern void Camera_EndSlingshotAim_8004B530(void);
extern void Camera_StartDarkenFade_80046998(s32, s32, s32);
extern void Camera_FocusRadarTarget_80047F00(void);
extern void Camera_PlaceBehindSpike_80048D30(CameraActor *, u16 *, s32);
extern void Camera_EmptyStub_80046990(void);
extern void Radar_DrawMonkeyInfo_80060468(s32);

void Camera_UpdateRadar_8004877C(CameraActor *cam) {
    Scratch *sp = (Scratch *)0x1F800000;

    if (D_800E69C8_camRadarView == 1) {
        if ((Radar_CloseUpAvailable_8004690C() == 0) || (Radar_CanTrackMonkey_8009A25C(D_800B4E04_radarTarget) == 0)) {
            Camera_EndRadarView_80048768();
            return;
        }
    }

    if (((D_800E53E0_pad.changed & D_800E53E0_pad.held) & 1) && (Radar_CloseUpAvailable_8004690C() != 0)) {
        Camera_ExitLook_80048450();

        switch (D_800E6990_cameraCtl.radarView) {
        case 0:
            Camera_SetRadarTarget_80047EAC();

            if (D_800B4E04_radarTarget != 0) {
                D_800E6990_cameraCtl.radarView = 1;
                Camera_EndSlingshotAim_8004B530();
                D_800E6990_cameraCtl.lookMode = 0;
                Camera_StartDarkenFade_80046998(3, 0xC8, -0x3C);
                Sound_PlaySE_800878D0(4);
                Camera_FocusRadarTarget_80047F00();
                Camera_PlaceBehindSpike_80048D30(cam, &sp->focusX, 0x333);
                cam->yaw = Math_AngleXZ_80046360(-(s16)sp->focusDirX, -(s16)sp->focusDirZ);
                cam->snap = 1;
                cam->dist = 0x460;
                cam->baseDist = 0x460;
                cam->recenterTimer = 0;
            }
            break;
        case 1:
            Camera_EndRadarView_80048768();
            Camera_StartDarkenFade_80046998(3, 0xC8, -0x3C);
            Sound_PlaySE_800878D0(5);
            break;
        case 2:
            Camera_EmptyStub_80046990();
            break;
        }
    }

    if (D_800E69C8_camRadarView == 1) {
        Camera_FocusRadarTarget_80047F00();
        sp->groundY = Ground_GetHeight_80043420((s16)sp->focusX, (s16)sp->focusY, (s16)sp->focusZ);
        Camera_FollowStep_80049614(cam, 1);
        Radar_DrawMonkeyInfo_80060468(D_800B4E04_radarTarget);
    }
}
