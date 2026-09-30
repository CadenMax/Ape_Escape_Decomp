#include "ctx.h"

typedef struct {
    u8 pad0[4];
    u8 unk4;
    u8 unk5;
    u8 unk6;
    u8 unk7;
    u8 pad8[0x1E];
    u8 unk26;
    u8 unk27;
    u8 unk28;
    u8 unk29;
} S;

extern S D_8016A3A0;
extern s16 D_800BCF46;
extern s16 D_800BCDFC;
extern u16 D_800BCE04;
extern s16 D_800BCE16;
extern s16 D_800BCE48;
extern s16 D_800BCE4A;
extern s16 D_800BCE68;
extern s16 D_800BCE6A;
extern s16 D_800BCE6C;
extern s16 D_800BCE6E;
extern s16 D_800BCE70;
extern s16 D_800BCE72;
extern s16 D_800BCE74;
extern s16 D_800BCE76;
extern void Boxing_ReadStick_80111120(s32, s32);
extern void Boxing_UpdateBoxers_80108668(void);
extern void Boxing_UpdateParticles_80110394(void);
extern void Boxing_UpdateVibration_80113188(void);
extern void Boxing_UpdateTrainingMeter_8010E4B4(void);
extern void Boxing_UpdateCrowdNoise_8010D8FC(void);

void Boxing_UpdateFight_80114818(void) {
    if (D_800BCF46 != 0) {
        D_800BCDFC++;
        D_800BCE16++;
        D_800BCE04 &= 0xFFDF;
        Boxing_ReadStick_80111120(D_8016A3A0.unk6 - 0x80, D_8016A3A0.unk7 - 0x80);
        D_800BCE68 = D_800BCE48;
        D_800BCE6C = D_800BCE4A;
        Boxing_ReadStick_80111120(D_8016A3A0.unk4 - 0x80, D_8016A3A0.unk5 - 0x80);
        D_800BCE70 = D_800BCE48;
        D_800BCE74 = D_800BCE4A;
        Boxing_ReadStick_80111120(D_8016A3A0.unk28 - 0x80, D_8016A3A0.unk29 - 0x80);
        D_800BCE6A = D_800BCE48;
        D_800BCE6E = D_800BCE4A;
        Boxing_ReadStick_80111120(D_8016A3A0.unk26 - 0x80, D_8016A3A0.unk27 - 0x80);
        D_800BCE72 = D_800BCE48;
        D_800BCE76 = D_800BCE4A;
        Boxing_UpdateBoxers_80108668();
        Boxing_UpdateParticles_80110394();
        Boxing_UpdateVibration_80113188();
        if (D_800BCE04 & 0x10) {
            Boxing_UpdateTrainingMeter_8010E4B4();
        } else {
            Boxing_UpdateCrowdNoise_8010D8FC();
        }
    }
}
