#include "ctx.h"
#include "player.h"
#include "game.h"
#include "pad.h"
#include "camera.h"

typedef struct Scratch {
    u16 eyeTargetX;                     // eye x target
    u16 eyeTargetY;                     // eye y target
    u16 eyeTargetZ;                     // eye z target
    u8 pad6[2];
    u16 atTargetX;                      // look-at x target
    u16 atTargetY;                      // look-at y target
    u16 atTargetZ;                      // look-at z target
    u8 padE[2];
    u16 focusX;                         // scratchpad focus x
    u16 unk12;
    u16 focusZ;                         // scratchpad focus z
    u8 pad16[0x1A - 0x16];
    u16 posY;                           // focus object's position y (s16): Player.posY (Camera_FocusSpike), or the radar target's posY, +0x180 when its height is negative (Camera_FocusRadarTarget)
    u8 pad1C[0x2C - 0x1C];
    s32 groundY;                        // ground height under the focus: Player.groundY (Camera_FocusSpike), or Ground_GetHeight at the radar target's focus (Camera_UpdateRadar)
    u8 pad30[0x40 - 0x30];
    u16 focusDirX;                      // scratchpad focusDir x
    u16 unk42;
    u16 focusDirZ;                      // scratchpad focusDir z
    u8 pad46[0x60 - 0x46];
    s32 screenX;                        // screen x of (focusX, posY - 0x80, focusZ): RotTransPers sxy & 0xFFFF
    s32 screenY;                        // screen y of (focusX, posY - 0x80, focusZ): RotTransPers sxy >> 16; compared with 0x20/0x30 (top) and 0xE0 (bottom)
    s32 moveX;                          // focus displacement this frame X
    s32 moveY;                          // focus displacement this frame Y
    s32 moveZ;                          // focus displacement this frame Z
    u8 pad74[4];
    s32 focusDirDot;                    // -(focusDir . n) / 4096, n = unit XZ vector from the eye to the focus (Camera_FocusFacing); > 0 when focusDir points back toward the eye
} Scratch;

extern CameraCtl D_800E6990_cameraCtl;
extern s32 D_800E7980_viewMatrix[];
extern Game D_800EC410_game;
extern Pad D_800E53E0_pad;
extern Player D_800EC2A0_player;
extern s8 D_800EC392_heldGadget;
extern u8 D_800E69D6_camSlingshotAim;
extern u16 D_800EC2FE_playerState;

extern void SetRotMatrix(s32 *);
extern void SetTransMatrix(s32 *);
extern void RotTransPers(SVECTOR *, s32 *, s32 *, s32 *);
extern s32 Player_IsUnderwater_8006BA58(void);
extern void Camera_TrackFocus_80048DF0(CameraActor *);
extern void Camera_ReadDpad_8004925C(CameraActor *);
extern s32 RCCar_UseAimCamera_8004A998(void);
extern void VectorNormalSS(SVECTOR *, SVECTOR *);
extern s16 Ground_GetHeight_80043420(s32, s32, s32);
extern void memset(void *, s32, s32);
extern s32 SquareRoot0(s32);
extern s32 rcos(s32);
extern s32 rsin(s32);
extern void Slingshot_AimMarker_8004AF98(CameraActor *);
extern void Camera_ProbeGroundBlock_8004908C(CameraActor *, s32);
extern s32 Math_AngleXZ_80046360(s32, s32);
extern void Camera_KeepEyeAboveGround_80048F8C(CameraActor *);
extern int abs(int);

#define ABS(x) ((x) < 0 ? -(x) : (x))

void Camera_FollowStep_80049614(CameraActor *cam, s32 mode) {
    Scratch *sc = (Scratch *)0x1F800000;
    SVECTOR v;
    SVECTOR n;
    SVECTOR s;
    SVECTOR t;
    s32 sxy;
    s32 flag;
    s16 dist;
    s16 ofsB;
    s16 ofsA;
    s32 flg;
    s32 k;
    s32 m;
    s32 d;
    s32 r;
    s32 dx;
    s32 dz;
    s16 px;
    s16 py;
    s16 pz;
    s16 sx;
    s16 sy;
    s16 sz;
    s32 i;
    Pad *pd;

    if (D_800E6990_cameraCtl.followDone != 0) {
        return;
    }

    D_800E6990_cameraCtl.followDone = 1;
    v.vx = sc->focusX;
    v.vy = sc->posY - 0x80;
    v.vz = sc->focusZ;
    SetRotMatrix(D_800E7980_viewMatrix);
    SetTransMatrix(D_800E7980_viewMatrix);
    RotTransPers(&v, &sxy, &flag, &flag);
    sc->screenX = sxy & 0xFFFF;
    sc->screenY = sxy >> 16;
    ofsA = cam->atOfsY;
    ofsB = cam->eyeOfsY;
    dist = cam->baseDist;

    if (mode == 0) {
        if (D_800E6990_cameraCtl.useEyeY != 0) {
            ofsB = D_800E6990_cameraCtl.eyeYOverride;
        }

        if (D_800E6990_cameraCtl.useDist != 0) {
            dist = D_800E6990_cameraCtl.distOverride;
        }

        if ((D_800EC2A0_player.stateFlags & 0xF0) == 0x80) {
            ofsB = -0xDC;
            dist = 0x26C;
        }

        if (D_800EC410_game.playerMode == 10) {
            dist = 0x2F8;
            ofsA = -0x32;
            ofsB = -0x64;
        } else if (Player_IsUnderwater_8006BA58() != 0) {
            dist = 0x294;
            {
                s32 q = sc->moveY;
                ofsA = q << 5;
                ofsB = -(q << 3);
            }
        }
    } else if (D_800E6990_cameraCtl.radarHeightNeg == 1) {
        ofsB = 0;
        ofsA = -0x8C;
    }

    Camera_TrackFocus_80048DF0(cam);

    if (mode == 1) {
        if (sc->moveX | sc->moveY | sc->moveZ) {
            cam->stillFrames = 0;
            cam->moveFrames += (cam->moveFrames < 0xFF);
        } else {
            cam->moveFrames = 0;
            cam->stillFrames += (cam->stillFrames < 0xFF);
        }
    }

    Camera_ReadDpad_8004925C(cam);

    if (sc->focusDirDot >= -0xF9F && sc->focusDirDot < 0xF3C && ABS(cam->turnRate) < 0x640 && cam->moveFrames != 0 &&
        cam->recenterTimer == 0) {
        cam->yawDiff = cam->yawDiff * 63 / 64;
    }

    if (cam->rcSwing != 0 && RCCar_UseAimCamera_8004A998() != 0) {
        k = cam->rcSwing;
        if (k > 0) {
            if (k < 0x31) {
                m = k;
            } else {
                m = 0x30;
            }
        } else {
            m = 1;
        }

        k = 0x40 - m;
        cam->yawDiff = cam->yawDiff * k / (k + 1);
    } else if (cam->stillFrames >= 0x12 && sc->focusDirDot < 0xF3C && D_800EC410_game.playerMode != 10) {
        k = cam->stillFrames - 0x12;
        if (k > 0) {
            if (k < 0x31) {
                m = k;
            } else {
                m = 0x30;
            }
        } else {
            m = 1;
        }

        k = 0x40 - m;
        cam->yawDiff = cam->yawDiff * k / (k + 1);
    }

    if (cam->swingTimer != 0) {
        cam->swingTimer--;
        cam->yawDiff = cam->yawDiff * 15 / 16;
        if (ABS(cam->yawDiff) < 0xB) {
            cam->swingTimer = 0;
        }
    }

    if (cam->recenterTimer != 0 && (D_800EC2A0_player.stateFlags & 0xF0) != 0x80) {
        cam->dist += dist - 0x80;
        cam->dist /= 2;
    } else if (D_800EC410_game.playerMode == 10) {
        cam->dist = (cam->dist * 7 + dist) / 8;
    } else {
        if (cam->dist > dist + 0x100) {
            s32 t = cam->dist * 3 + 0x100;
            cam->dist = (t + dist) / 4;
        }

        if (cam->dist < dist - 0x100) {
            s32 t = cam->dist * 3 - 0x100;
            cam->dist = (t + dist) / 4;
        }
    }

    {
        s32 t = cam->yawDiff + 0x1000;
        cam->yaw = (cam->behindYaw + t + cam->inputYaw) % 0x1000;
    }

    if (cam->recenterTimer != 0) {
        cam->recenterTimer--;
        d = (cam->recenterYaw - cam->recenterTo + 0x1000) % 0x1000;
        if (d > 0x800) {
            d -= 0x1000;
        }

        d = d * 7 / 8;
        if (ABS(d) < 0xB) {
            cam->recenterTimer = 0;
        }

        {
            s32 t = d + 0x1000;
            cam->yaw = cam->recenterYaw = (cam->recenterTo + t) % 0x1000;
        }
    }

    flg = 0;

    if (sc->focusDirDot < 0x3E8 && ABS(sc->groundY - cam->eye.vy) < 0x800) {
        pd = &D_800E53E0_pad;
        if (abs(pd->stick.b[2]) >= 0x33) {
        n.vx = cam->eye.vx - sc->focusX;
        n.vy = 0;
        n.vz = cam->eye.vz - sc->focusZ;
        VectorNormalSS(&n, &n);

        if (pd->stick.b[2] > 0) {
            s.vx = -n.vz;
            s.vz = n.vx;
        } else {
            s.vx = n.vz;
            s.vz = -n.vx;
        }

        px = sc->focusX + s.vx / 12;
        pz = sc->focusZ + s.vz / 12;
        py = sc->posY - 0x80;
        sx = (cam->eye.vx - (s16)sc->focusX) / 4;
        sy = (cam->eye.vy - py) / 4;
        sz = (cam->eye.vz - (s16)sc->focusZ) / 4;

        for (i = 0; i < 3; i++) {
            if (Ground_GetHeight_80043420(px, py, pz) < py - 0xC0) {
                flg = 1;
                break;
            }

            px += sx;
            py += sy;
            pz += sz;
        }
        }
    }

    if (sc->focusDirDot > 0x7D0 && cam->moveFrames != 0) {
        memset(&t, 0, 8);
        t.vx = sc->focusX - cam->eye.vx;
        t.vz = sc->focusZ - cam->eye.vz;
        s = t;
        VectorNormalSS(&s, &s);

        if (Ground_GetHeight_80043420(cam->eye.vx - s.vx / 32, cam->eye.vy, cam->eye.vz - s.vz / 32) < cam->eye.vy) {
            cam->swingTimer = 5;
            cam->blockFrames = 0;
            cam->blockHold = 0;
            cam->clearFrames = 0xFF;
        }
    }

    if (flg != 0 && sc->focusDirDot < 0xDAC) {
        cam->swingTimer = 8;
        cam->blockFrames = 0;
        cam->blockHold = 0;
        cam->dist -= 0x258;
        if (cam->dist < 0) {
            cam->dist = 0;
        }

        cam->dist = cam->dist * 7 / 8 + 0x258;
    }

    if (flg == 0) {
        s16 e = sc->posY - cam->lastPosY;
        if (e != 0 && abs(e) < 0x60 &&
            ((D_800EC2A0_player.stateFlags & 0xF0) == 0x20 || (D_800EC2A0_player.stateFlags & 0xF0) == 0x30 ||
             (D_800EC2A0_player.stateFlags & 0xF0) == 0xA0 || D_800EC2A0_player.state == 6)) {
            if (sc->focusDirDot > 0 && e < 0) {
                e = -e * 4;
            }

            cam->eyeNudgeY = -e / 2;
            cam->atNudgeY = e / 3;
        }
    }

    sc->atTargetY = sc->posY + (ofsA - 0x80);
    d = SquareRoot0(sc->moveX * sc->moveX + sc->moveZ * sc->moveZ);
    if (d > 0x20) {
        d = 0x20;
    }

    {
        s32 bx, bz;
        dx = (s16)sc->focusDirX / 16 * d / 32;
        bx = dx;
        dz = (s16)sc->focusDirZ / 16 * d / 32;
        bz = dz;

        if (mode == 1) {
            bx = -dx;
            bz = -dz;
        }

        sc->atTargetX = sc->focusX + bx + sc->moveX * d;
        sc->atTargetZ = sc->focusZ + bz + sc->moveZ * d;
        // dead copies: keep dx/dz live so bx/bz get their own registers; needed for the byte match
        k = dx;
        m = dz;
    }

    if ((D_800EC2A0_player.stateFlags & 0xF0) == 0x50 && (r = sc->moveY) > 0) {
        sc->atTargetY += r << 6;
    }

    if (sc->screenY > 0xE0 && sc->moveY > 0x20 && (D_800EC2A0_player.stateFlags & 0xF0) != 0x40 && sc->focusDirDot < 0) {
        cam->dist = cam->dist * 7 / 8;
        if (cam->dist < 0x200) {
            cam->dist = 0x200;
        }
    }

    if ((s16)sc->atTargetY > 0 && D_800EC410_game.room != 7) {
        sc->atTargetY = 0;
    }

    sc->eyeTargetX = cam->at.vx + (rcos(cam->yaw) * cam->dist >> 12);
    sc->eyeTargetZ = cam->at.vz + (rsin(cam->yaw) * cam->dist >> 12);
    sc->eyeTargetY = sc->posY + (ofsB - 0x80);

    if (D_800EC392_heldGadget == 3 && D_800E69D6_camSlingshotAim != 1) {
        Slingshot_AimMarker_8004AF98(cam);
    }

    if (cam->blockHold != 0) {
        cam->blockHold--;
    }

    Camera_ProbeGroundBlock_8004908C(cam, 0);

    if (cam->blockHold != 0) {
        if (cam->blockFrames >= 5) {
            cam->dist -= 0x30;
            if (cam->dist < 0x180) {
                cam->dist = 0x180;

                if (cam->eye.vy < (s16)sc->posY - 0x60) {
                    cam->eyeNudgeY = 8;
                }
            }

            cam->baseDist = cam->dist;
        }

        sc->eyeTargetX = cam->at.vx + (rcos(cam->yaw) * cam->dist >> 12);
        sc->eyeTargetZ = cam->at.vz + (rsin(cam->yaw) * cam->dist >> 12);
        Camera_ProbeGroundBlock_8004908C(cam, 1);
    }

    if (cam->swingTimer == 0 && cam->baseDist < 0x460 && cam->clearFrames >= 0xD) {
        cam->baseDist = (cam->baseDist * 3 + 0x460) / 4;
    }

    if (!(D_800EC410_game.freezeFlags & 1) && cam->swingTimer == 0) {
        sc->eyeTargetX += sc->moveX * 3 / 2;
        sc->eyeTargetZ += sc->moveZ * 3 / 2;
    }

    if ((D_800EC2A0_player.stateFlags & 0xF0) == 0x50 && (r = sc->moveY) > 0) {
        sc->eyeTargetY -= r << 6;
    }

    if ((s16)sc->eyeTargetY > 0) {
        sc->eyeTargetY = 0;
    }

    if (D_800EC2FE_playerState == 0x2D) {
        sc->eyeTargetX = sc->focusX - (s16)sc->focusDirX / 64;
        sc->eyeTargetZ = sc->focusZ - (s16)sc->focusDirZ / 64;
    }

    if (cam->snap != 0) {
        cam->at.vx = sc->focusX + (s16)sc->focusDirX / 16;
        cam->at.vy = (u16)(sc->posY + (ofsA - 0x80));
        cam->at.vz = sc->focusZ + (s16)sc->focusDirZ / 16;
    }

    cam->at.vx = ((s16)sc->atTargetX + cam->at.vx * 31) / 32;
    cam->at.vz = ((s16)sc->atTargetZ + cam->at.vz * 31) / 32;

    if ((D_800EC2A0_player.stateFlags & 0xF0) == 0x40) {
        cam->at.vy = ((s16)sc->atTargetY + cam->at.vy * 31) / 32;
    } else {
        cam->at.vy = ((s16)sc->atTargetY + cam->at.vy * 15) / 16;
    }

    if (sc->screenY < ((D_800EC2A0_player.stateFlags & 0xF0) == 0x50 ? 0x30 : 0x20)) {
        if (sc->moveY < 0) {
            cam->atNudgeY = sc->moveY - 8;
        }
    }

    if (sc->screenY > 0xE0 && sc->moveY > 0) {
        cam->atNudgeY += sc->moveY / 2;
        if (cam->atNudgeY > 0x60) {
            cam->atNudgeY = 0x60;
        }
    }

    cam->at.vy += cam->atNudgeY;
    cam->atNudgeY = cam->atNudgeY * 7 / 8;

    if (cam->snap != 0) {
        *(SVECTOR *)&cam->eye.vx = *(SVECTOR *)sc;
        n.vx = cam->at.vx - cam->eye.vx;
        n.vy = 0;
        n.vz = cam->at.vz - cam->eye.vz;
        VectorNormalSS(&n, &n);
        cam->yaw = Math_AngleXZ_80046360(-n.vx, -n.vz);
    } else {
        cam->eye.vx = ((s16)sc->eyeTargetX + cam->eye.vx) / 2;
        cam->eye.vz = ((s16)sc->eyeTargetZ + cam->eye.vz) / 2;

        if ((D_800EC2A0_player.stateFlags & 0xF0) == 0x40) {
            cam->eye.vy = ((s16)sc->eyeTargetY + cam->eye.vy * 63) / 64;
        } else {
            cam->eye.vy = ((s16)sc->eyeTargetY + cam->eye.vy * 31) / 32;
        }

        cam->eye.vy += cam->inputEyeY;
        cam->eye.vy += cam->eyeNudgeY;
        cam->eyeNudgeY = cam->eyeNudgeY * 7 / 8;
    }

    if (D_800EC2FE_playerState != 0x2D) {
        Camera_KeepEyeAboveGround_80048F8C(cam);
    }

    {
        s32 x = cam->at.vx - cam->eye.vx;
        s32 z = cam->at.vz - cam->eye.vz;
        cam->lastFocusX = sc->focusX;
        cam->lastPosY = sc->posY;
        cam->lastFocusZ = sc->focusZ;
        cam->dist = SquareRoot0(x * x + z * z);
    }

    cam->snap = 0;
    cam->prevYaw = cam->yaw;
}
