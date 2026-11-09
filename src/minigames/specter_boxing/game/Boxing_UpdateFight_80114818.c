// These are declared below as this file's shipped code needs them, not from their headers.
#define DECLARES_D_8016A3A0_padBufs
#include "ctx.h"
#include "pad.h"
#include "boxing.h"

// Declared as `PadRecv D_8016A3A0_padBufs[2]` (boxing.h declares `PadRecv D_8016A3A0_padBufs[]`): the shipped code in
// this file needs it.
extern PadRecv D_8016A3A0_padBufs[2];

// Data only this file uses. A definition here is placed at its original address; what is still extern
// lives in the image's disassembly.
s16 D_80135D6E_leftStickXP2 = 0;
s16 D_80135D72_leftStickYP2 = 0;
s16 D_80135D76_rightStickXP2 = 0;
s16 D_80135D7A_rightStickYP2 = 0;

// Data other files use too (declared in their headers), defined in the file that owns it.
s16 D_80135D6C_leftStickX = 0;
s16 D_80135D70_leftStickY = 0;
s16 D_80135D74_rightStickX = 0;
s16 D_80135D78_rightStickY = 0;

void Boxing_UpdateFight_80114818(void) {
    if (D_80135E4A_notPaused != 0) {
        D_80135D00_frameCount++;
        D_80135D1A_sceneTimer++;
        D_80135D08_gameFlags &= 0xFFDF;
        Boxing_ReadStick_80111120(D_8016A3A0_padBufs[0].lx - 0x80, D_8016A3A0_padBufs[0].ly - 0x80);
        D_80135D6C_leftStickX = D_80135D4C_stickX;
        D_80135D70_leftStickY = D_80135D4E_stickY;
        Boxing_ReadStick_80111120(D_8016A3A0_padBufs[0].rx - 0x80, D_8016A3A0_padBufs[0].ry - 0x80);
        D_80135D74_rightStickX = D_80135D4C_stickX;
        D_80135D78_rightStickY = D_80135D4E_stickY;
        Boxing_ReadStick_80111120(D_8016A3A0_padBufs[1].lx - 0x80, D_8016A3A0_padBufs[1].ly - 0x80);
        D_80135D6E_leftStickXP2 = D_80135D4C_stickX;
        D_80135D72_leftStickYP2 = D_80135D4E_stickY;
        Boxing_ReadStick_80111120(D_8016A3A0_padBufs[1].rx - 0x80, D_8016A3A0_padBufs[1].ry - 0x80);
        D_80135D76_rightStickXP2 = D_80135D4C_stickX;
        D_80135D7A_rightStickYP2 = D_80135D4E_stickY;
        Boxing_UpdateBoxers_80108668();
        Boxing_UpdateParticles_80110394();
        Boxing_UpdateVibration_80113188();

        if (D_80135D08_gameFlags & BOXING_GAME_TRAINING) {
            Boxing_UpdateTrainingMeter_8010E4B4();
        } else {
            Boxing_UpdateCrowdNoise_8010D8FC();
        }
    }
}
