#include "ctx.h"
#include "pad.h"
#include "camera.h"

typedef struct StructE5538 {
    u32 unk0;
} StructE5538;

extern s32 Game_PlayerInControl_8005DCA8(void);
extern u8 D_800E69C8_camRadarView;
extern Pad D_800E53E0_pad;
extern StructE5538 D_800E5538_padHeld;

void Camera_ReadDpad_8004925C(CameraActor *arg0) {
    s32 var_s1;
    s32 var_s2;
    s16 temp;
    u16 *scratch;

    scratch = (u16 *)0x1F800000;
    var_s1 = 0;
    var_s2 = 0;
    if (Game_PlayerInControl_8005DCA8() != 0) {
        if ((D_800E69C8_camRadarView == 1) && (D_800E53E0_pad.leftMag >= 0x65)) {
            var_s1 = D_800E53E0_pad.stick.b[2];
            var_s2 = D_800E53E0_pad.stick.b[3];
        }
        arg0->padYaw = 0;
        if ((var_s1 != 0) || ((arg0->swingTimer == 0) && (arg0->recenterTimer == 0))) {
            if ((D_800E5538_padHeld.unk0 & 0x2000) || (var_s1 > 0)) {
                arg0->padYaw = 0x22;
                arg0->stillFrames = 0;
                arg0->clearFrames = 0;
            } else if ((D_800E5538_padHeld.unk0 & 0x8000) || (var_s1 < 0)) {
                arg0->padYaw = -0x22;
                arg0->stillFrames = 0;
                arg0->clearFrames = 0;
            }
        }
        arg0->padEyeY = 0;
        if ((D_800E5538_padHeld.unk0 & 0x1000) || (var_s2 > 0)) {
            temp = scratch[0xD] - 0x404;
            arg0->padEyeY = -0x30;
            if ((arg0->eye.vy - 0x30) < temp) {
                arg0->padEyeY = temp - (u16)arg0->eye.vy;
            }
        }
        if ((D_800E5538_padHeld.unk0 & 0x4000) || (var_s2 < 0)) {
            temp = scratch[0xD] + 0x100;
            arg0->padEyeY = 0x30;
            if ((arg0->eye.vy + 0x30) > temp) {
                arg0->padEyeY = temp - (u16)arg0->eye.vy;
            }
        }
    }
}
