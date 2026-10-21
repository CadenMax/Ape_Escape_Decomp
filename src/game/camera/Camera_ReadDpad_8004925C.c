#include "ctx.h"
#include "pad.h"
#include "camera.h"

typedef struct StructE5538 {
    u32 held;                           // Pad.held (D_800E5538_padHeld alias)
} StructE5538;

extern s32 Game_PlayerInControl_8005DCA8(void);
extern u8 D_800E69C8_camRadarView;
extern Pad D_800E53E0_pad;
extern StructE5538 D_800E5538_padHeld;

void Camera_ReadDpad_8004925C(CameraActor *cam) {
    s32 stickX;
    s32 stickY;
    s16 limit;
    u16 *scratch;

    scratch = (u16 *)0x1F800000;
    stickX = 0;
    stickY = 0;

    if (Game_PlayerInControl_8005DCA8() != 0) {
        if ((D_800E69C8_camRadarView == 1) && (D_800E53E0_pad.leftMag >= 0x65)) {
            stickX = D_800E53E0_pad.stick.b[2];
            stickY = D_800E53E0_pad.stick.b[3];
        }

        cam->inputYaw = 0;

        if ((stickX != 0) || ((cam->swingTimer == 0) && (cam->recenterTimer == 0))) {
            if ((D_800E5538_padHeld.held & 0x2000) || (stickX > 0)) {
                cam->inputYaw = 0x22;
                cam->stillFrames = 0;
                cam->clearFrames = 0;
            } else if ((D_800E5538_padHeld.held & 0x8000) || (stickX < 0)) {
                cam->inputYaw = -0x22;
                cam->stillFrames = 0;
                cam->clearFrames = 0;
            }
        }

        cam->inputEyeY = 0;

        if ((D_800E5538_padHeld.held & 0x1000) || (stickY > 0)) {
            limit = scratch[0xD] - 0x404;
            cam->inputEyeY = -0x30;

            if ((cam->eye.vy - 0x30) < limit) {
                cam->inputEyeY = limit - (u16)cam->eye.vy;
            }
        }

        if ((D_800E5538_padHeld.held & 0x4000) || (stickY < 0)) {
            limit = scratch[0xD] + 0x100;
            cam->inputEyeY = 0x30;

            if ((cam->eye.vy + 0x30) > limit) {
                cam->inputEyeY = limit - (u16)cam->eye.vy;
            }
        }
    }
}
