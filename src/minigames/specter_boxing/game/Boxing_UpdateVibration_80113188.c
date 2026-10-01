#include "ctx.h"
#include "boxer.h"

typedef struct Vib {
    u8 pad0[2];
    u8 smallMotor;                      // actuator byte 0 of PadSetAct(port, &unk2, 2) (DualShock; PadSetActAlign table 00 01 FF..): 1 while D_800BCF34_vibSmallTimer runs; for the PadGetState 2 pad (PadSetAct from &unk1, 3 bytes) a D_8012EE20_vibPatterns 0/1 byte
    u8 largeMotor;                      // actuator byte 1 (DualShock; PadSetActAlign table 00 01 FF..): D_800BCF38_vibLevel, which D_800BCF3C_vibLargeTimer raises to timer + 0x80 (max 0xFF)
    u8 pad4[4];
} Vib;

extern Boxer D_80146380_boxers[];
extern Vib D_8016A468_padAct[];
extern u8 D_8012EE20_vibPatterns[];
extern u32 D_800BCE00_options;
extern u32 D_800BCD58_vibrationBits[2];
extern s16 D_800BCE06_playerFlags;
extern u16 D_800BCDFC_frameCount;
extern s16 D_800BCF34_vibSmallTimer[2];
extern s16 D_800BCF38_vibLevel[2];
extern s16 D_800BCF3C_vibLargeTimer[2];

void Boxing_UpdateVibration_80113188(void) {
    s16 i;
    s16 n;
    s16 on;
    s16 t;
    s16 k;

    for (i = 0; i < 2; i++) {
        n = D_80146380_boxers[i].padPort;
        if (D_800BCE00_options & D_800BCD58_vibrationBits[i]) {
            on = (D_800BCE06_playerFlags >> i) & 0x4000;
            switch ((D_800BCE06_playerFlags >> (n * 2)) & 0x300) {
            case 0x100:
                if (D_800BCF34_vibSmallTimer[n] != 0) {
                    if (on) {
                        D_8016A468_padAct[n].smallMotor = 1;
                    }
                    D_800BCF34_vibSmallTimer[n]--;
                }
                t = D_800BCF3C_vibLargeTimer[n];
                if (t != 0) {
                    t = D_800BCF3C_vibLargeTimer[n] + 0x80;
                    if (t > 0xFF) {
                        t = 0xFF;
                    }
                    if (D_800BCF38_vibLevel[n] < t) {
                        D_800BCF38_vibLevel[n] = t;
                    }
                    D_800BCF3C_vibLargeTimer[n]--;
                }
                if (on) {
                    D_8016A468_padAct[n].largeMotor = D_800BCF38_vibLevel[n];
                }
                D_800BCF38_vibLevel[n] = 0;
                break;
            case 0x200:
                k = 0;
                if (D_800BCF34_vibSmallTimer[n] != 0) {
                    k = 0xC0;
                    D_800BCF34_vibSmallTimer[n]--;
                }
                t = D_800BCF3C_vibLargeTimer[n];
                if (t != 0) {
                    t = D_800BCF3C_vibLargeTimer[n] + 0x80;
                    if (t > 0xFF) {
                        t = 0xFF;
                    }
                    if (D_800BCF38_vibLevel[n] < t) {
                        D_800BCF38_vibLevel[n] = t;
                    }
                    D_800BCF3C_vibLargeTimer[n]--;
                }
                if (on) {
                    k += D_800BCF38_vibLevel[n];
                }
                D_800BCF38_vibLevel[n] = 0;
                k >>= 5;
                if (k >= 8) {
                    k = 7;
                }
                if (on && k) {
                    D_8016A468_padAct[n].smallMotor = D_8012EE20_vibPatterns[((D_800BCDFC_frameCount >> 1) & 7) + k * 8];
                }
                break;
            }
        }
    }
}
