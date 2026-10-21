#include "ctx.h"
#include "camera.h"

typedef struct {
    u8 pad0[0x2C];
    s16 roll;                           // CameraActor.roll, read as s16
} Thing;

extern CameraCtl D_800E6990_cameraCtl;
extern SVECTOR D_800E69A0_camShift;
extern CameraActor *D_800B4E00_cameras;
extern SVECTOR D_800F4670_cameraEye[2];
extern u8 D_800E7980_viewMatrix[];
extern u8 D_800EC3F0_cameraRot[];

extern void Camera_FocusSpike_80047DC4(void);
extern void Camera_UpdateZone_8004BF40(void);
extern void Camera_Select_80046E08(void);
extern void CameraScript_Run_8004C338(CameraActor *);
extern void Camera_MoveScripted_8004CA90(CameraActor *);
extern void Camera_UpdateFollow_800482E0(CameraActor *);
extern void Camera_UpdateLook_80048474(CameraActor *);
extern void Camera_UpdateRadar_8004877C(CameraActor *);
extern void Camera_Blend_80048010(void);
extern void Camera_UpdateShake_80048BDC(void);
extern void EventCam_UpdateSequence_8004D7C0(void);
extern void EventCam_Update_8004D42C(void);
extern void Camera_DrawZoomBlur_8004CED4(void);
extern void Camera_LookAt_80046690(SVECTOR *, SVECTOR *, void *, void *, s32);
extern void Camera_UpdateDarkenFade_80046A98(void);

// Camera update, called by Game_InGame on every non-exit frame (transitionReq != 6). D_800B4E00_cameras holds 12 camera
// actors: types 4 and 5 run camera scripts (CameraScript_Run, event cameras),
// type 1 goes to Camera_UpdateFollow_800482E0, type 2 to Camera_UpdateLook_80048474 (handles the shoulder
// buttons; Slingshot / radar aware), type 3 to Camera_UpdateRadar_8004877C. It then produces the
// final D_800F4670_cameraEye / D_800F4678_cameraAt.
void Camera_Update_80047BF0(void) {
    CameraActor *p;
    s32 i;
    s16 dx, dy, dz;
    SVECTOR *p0;
    s16 t;
    SVECTOR *p1;

    Camera_FocusSpike_80047DC4();

    if (D_800E6990_cameraCtl.locked == 0) {
        Camera_UpdateZone_8004BF40();
    }

    Camera_Select_80046E08();
    i = 11;
    p = D_800B4E00_cameras;
    D_800E6990_cameraCtl.followDone = 0;

    for (; i >= 0; i--, p++) {
        if ((u32)(p->type - 4) < 2) {
            CameraScript_Run_8004C338(p);
            Camera_MoveScripted_8004CA90(p);
        }
    }

    i = 11;
    p = D_800B4E00_cameras;
    for (; i >= 0; i--, p++) {
        if (p->type != 0) {
            switch (p->type) {
            default:
            case 1:
                Camera_UpdateFollow_800482E0(p);
                break;
            case 2:
                Camera_UpdateLook_80048474(p);
                break;
            case 3:
                Camera_UpdateRadar_8004877C(p);
                break;
            case 4:
            case 5:
                break;
            }
        }
    }

    Camera_Blend_80048010();
    Camera_UpdateShake_80048BDC();
    EventCam_UpdateSequence_8004D7C0();
    EventCam_Update_8004D42C();
    Camera_DrawZoomBlur_8004CED4();
    p0 = &D_800F4670_cameraEye[0];
    p1 = &D_800F4670_cameraEye[1];
    t = p0->vx;
    dx = D_800E69A0_camShift.vx;
    dy = D_800E69A0_camShift.vy;
    dz = D_800E69A0_camShift.vz;
    D_800E69A0_camShift.vx = 0;
    D_800E69A0_camShift.vy = 0;
    D_800E69A0_camShift.vz = 0;
    p0->vx = t + dx;
    p0->vy += dy;
    p0->vz += dz;
    p1->vx += dx;
    p1->vy += dy;
    p1->vz += dz;
    Camera_LookAt_80046690(p0, p1, D_800E7980_viewMatrix, D_800EC3F0_cameraRot, (*(Thing **)((u8 *)&D_800E69A0_camShift - 8))->roll);
    Camera_UpdateDarkenFade_80046A98();
}
