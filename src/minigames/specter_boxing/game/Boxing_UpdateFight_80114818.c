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
extern s16 D_800BCF46_notPaused;
extern s16 D_800BCDFC_frameCount;
extern u16 D_800BCE04_gameFlags;
extern s16 D_800BCE16_sceneTimer;
extern s16 D_800BCE48_stickX;
extern s16 D_800BCE4A_stickY;
extern s16 D_800BCE68_leftStickX;
extern s16 D_800BCE6A_leftStickXP2;
extern s16 D_800BCE6C_leftStickY;
extern s16 D_800BCE6E_leftStickYP2;
extern s16 D_800BCE70_rightStickX;
extern s16 D_800BCE72_rightStickXP2;
extern s16 D_800BCE74_rightStickY;
extern s16 D_800BCE76_rightStickYP2;
extern void Boxing_ReadStick_80111120(s32, s32);
extern void Boxing_UpdateBoxers_80108668(void);
extern void Boxing_UpdateParticles_80110394(void);
extern void Boxing_UpdateVibration_80113188(void);
extern void Boxing_UpdateTrainingMeter_8010E4B4(void);
extern void Boxing_UpdateCrowdNoise_8010D8FC(void);

void Boxing_UpdateFight_80114818(void) {
    if (D_800BCF46_notPaused != 0) {
        D_800BCDFC_frameCount++;
        D_800BCE16_sceneTimer++;
        D_800BCE04_gameFlags &= 0xFFDF;
        Boxing_ReadStick_80111120(D_8016A3A0_padBufs.leftStickX - 0x80, D_8016A3A0_padBufs.leftStickY - 0x80);
        D_800BCE68_leftStickX = D_800BCE48_stickX;
        D_800BCE6C_leftStickY = D_800BCE4A_stickY;
        Boxing_ReadStick_80111120(D_8016A3A0_padBufs.rightStickX - 0x80, D_8016A3A0_padBufs.rightStickY - 0x80);
        D_800BCE70_rightStickX = D_800BCE48_stickX;
        D_800BCE74_rightStickY = D_800BCE4A_stickY;
        Boxing_ReadStick_80111120(D_8016A3A0_padBufs.leftStickXP2 - 0x80, D_8016A3A0_padBufs.leftStickYP2 - 0x80);
        D_800BCE6A_leftStickXP2 = D_800BCE48_stickX;
        D_800BCE6E_leftStickYP2 = D_800BCE4A_stickY;
        Boxing_ReadStick_80111120(D_8016A3A0_padBufs.rightStickXP2 - 0x80, D_8016A3A0_padBufs.rightStickYP2 - 0x80);
        D_800BCE72_rightStickXP2 = D_800BCE48_stickX;
        D_800BCE76_rightStickYP2 = D_800BCE4A_stickY;
        Boxing_UpdateBoxers_80108668();
        Boxing_UpdateParticles_80110394();
        Boxing_UpdateVibration_80113188();
        if (D_800BCE04_gameFlags & 0x10) {
            Boxing_UpdateTrainingMeter_8010E4B4();
        } else {
            Boxing_UpdateCrowdNoise_8010D8FC();
        }
    }
}
