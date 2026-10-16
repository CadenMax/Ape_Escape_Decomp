#include "ctx.h"
#include "camera.h"
#include "player.h"

typedef struct Actor {
    s8 pad0[0xA];
    s16 eyeX;                           // 0x0A CameraActor.eye.vx
    s16 unkC;
    s16 eyeZ;                           // 0x0E CameraActor.eye.vz
} Actor;

typedef struct Scratch {
    s16 eyeTargetX;                     // eye target x (Camera_EaseEye_80047484)
    s16 eyeTargetY;                     // eye target y
    s16 eyeTargetZ;                     // eye target z
    s16 unk6;
    s16 atTargetX;                      // look-at target x (Camera_EaseAt_80047578)
    s16 atTargetY;                      // look-at target y
    s16 atTargetZ;                      // look-at target z
    s16 unkE;
    u16 focusX;                         // focus x
    u16 focusY;                         // focus y
    u16 focusZ;                         // focus z
    s8 pad16[0x48 - 0x16];
    s16 eyeToFocusX;                    // eye-to-focus vector x (focus - eye, y 0), normalized in place by VectorNormalSS
    s16 eyeToFocusY;                    // see eyeToFocusX (set 0)
    u16 eyeToFocusZ;                    // see eyeToFocusX; eyeTargetZ = focusZ - eyeToFocusZ / 3
} Scratch;

extern Player D_800EC2A0_player;
extern CamZoneBox D_800E6980_camZoneBox;

extern void Camera_GetAimPoint_8004B914(Actor *, s32, DVECTOR *);
extern void Camera_EaseAt_80047578(Actor *, s32, s32, s32);
extern void VectorNormalSS(void *, void *);
extern void Camera_EaseEye_80047484(Actor *, s32, s32, s32);

void PrimitiveBeach_CameraHook_8013D000(Actor *actor) {
    Scratch *sc = (Scratch *) 0x1F800000;
    DVECTOR aim;
    u16 px;

    sc->focusX = D_800EC2A0_player.posX;
    sc->focusY = D_800EC2A0_player.posY;
    sc->focusZ = D_800EC2A0_player.posZ;
    Camera_GetAimPoint_8004B914(actor, 2, &aim);
    aim.vy += D_800E6980_camZoneBox.half.vy;
    sc->atTargetX = sc->focusX;
    sc->atTargetY = D_800EC2A0_player.posY - 0x100;
    sc->atTargetZ = sc->focusZ;
    Camera_EaseAt_80047578(actor, 6, 6, 6);
    px = sc->focusX;
    sc->eyeTargetX = (aim.vx * 7 + (s16) px) / 8;
    sc->eyeTargetY = aim.vy - D_800E6980_camZoneBox.half.vy * 2;
    sc->eyeToFocusX = px - actor->eyeX;
    sc->eyeToFocusY = 0;
    sc->eyeToFocusZ = sc->focusZ - actor->eyeZ;
    VectorNormalSS((void *) 0x1F800048, (void *) 0x1F800048);
    sc->eyeTargetZ = sc->focusZ - (s16) sc->eyeToFocusZ / 3;
    Camera_EaseEye_80047484(actor, 6, 6, 6);
}
