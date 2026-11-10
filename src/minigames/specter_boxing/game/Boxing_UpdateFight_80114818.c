#include "ctx.h"
#include "pad.h"
#include "boxing.h"

// Player 2's stick values: element [1] of the s16[2] tables Boxing_UpdateBoxers_80108668.c defines (this file writes
// element [0] through the scalar names boxing.h declares).
extern s16 D_80135D6E_leftStickXP2;
extern s16 D_80135D72_leftStickYP2;
extern s16 D_80135D76_rightStickXP2;
extern s16 D_80135D7A_rightStickYP2;

void Boxing_UpdateFight_80114818(void) {
    if (D_80135E4A_notPaused != 0) {
        D_80135D00_frameCount++;
        D_80135D1A_sceneTimer++;
        D_80135D08_gameFlags &= ~BOXING_GAME_DOWN_COUNT;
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
