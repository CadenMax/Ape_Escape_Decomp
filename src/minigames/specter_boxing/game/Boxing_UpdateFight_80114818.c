#include "ctx.h"

typedef struct {
    u8 pad0[4];
    u8 rightStickX;                     // port 1 right stick X (0x80 = centre)
    u8 rightStickY;                     // port 1 right stick Y (0x80 = centre)
    u8 leftStickX;                      // port 1 left stick X (0x80 = centre)
    u8 leftStickY;                      // port 1 left stick Y (0x80 = centre)
    u8 pad8[0x1E];
    u8 rightStickXP2;                   // port 2 right stick X (0x80 = centre)
    u8 rightStickYP2;                   // port 2 right stick Y (0x80 = centre)
    u8 leftStickXP2;                    // port 2 left stick X (0x80 = centre)
    u8 leftStickYP2;                    // port 2 left stick Y (0x80 = centre)
} S;

extern S D_8016A3A0_padBufs;
extern s16 D_80135E4A_notPaused;
extern s16 D_80135D00_frameCount;
extern u16 D_80135D08_gameFlags;
extern s16 D_80135D1A_sceneTimer;
extern s16 D_80135D4C_stickX;
extern s16 D_80135D4E_stickY;
extern s16 D_80135D6C_leftStickX;
extern s16 D_80135D6E_leftStickXP2;
extern s16 D_80135D70_leftStickY;
extern s16 D_80135D72_leftStickYP2;
extern s16 D_80135D74_rightStickX;
extern s16 D_80135D76_rightStickXP2;
extern s16 D_80135D78_rightStickY;
extern s16 D_80135D7A_rightStickYP2;
extern void Boxing_ReadStick_80111120(s16 x, s16 y);
extern void Boxing_UpdateBoxers_80108668(void);
extern void Boxing_UpdateParticles_80110394(void);
extern void Boxing_UpdateVibration_80113188(void);
extern void Boxing_UpdateTrainingMeter_8010E4B4(void);
extern void Boxing_UpdateCrowdNoise_8010D8FC(void);

void Boxing_UpdateFight_80114818(void) {
    if (D_80135E4A_notPaused != 0) {
        D_80135D00_frameCount++;
        D_80135D1A_sceneTimer++;
        D_80135D08_gameFlags &= 0xFFDF;
        Boxing_ReadStick_80111120(D_8016A3A0_padBufs.leftStickX - 0x80, D_8016A3A0_padBufs.leftStickY - 0x80);
        D_80135D6C_leftStickX = D_80135D4C_stickX;
        D_80135D70_leftStickY = D_80135D4E_stickY;
        Boxing_ReadStick_80111120(D_8016A3A0_padBufs.rightStickX - 0x80, D_8016A3A0_padBufs.rightStickY - 0x80);
        D_80135D74_rightStickX = D_80135D4C_stickX;
        D_80135D78_rightStickY = D_80135D4E_stickY;
        Boxing_ReadStick_80111120(D_8016A3A0_padBufs.leftStickXP2 - 0x80, D_8016A3A0_padBufs.leftStickYP2 - 0x80);
        D_80135D6E_leftStickXP2 = D_80135D4C_stickX;
        D_80135D72_leftStickYP2 = D_80135D4E_stickY;
        Boxing_ReadStick_80111120(D_8016A3A0_padBufs.rightStickXP2 - 0x80, D_8016A3A0_padBufs.rightStickYP2 - 0x80);
        D_80135D76_rightStickXP2 = D_80135D4C_stickX;
        D_80135D7A_rightStickYP2 = D_80135D4E_stickY;
        Boxing_UpdateBoxers_80108668();
        Boxing_UpdateParticles_80110394();
        Boxing_UpdateVibration_80113188();

        if (D_80135D08_gameFlags & 0x10) {
            Boxing_UpdateTrainingMeter_8010E4B4();
        } else {
            Boxing_UpdateCrowdNoise_8010D8FC();
        }
    }
}
