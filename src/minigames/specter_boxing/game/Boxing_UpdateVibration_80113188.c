#include "ctx.h"
#include "boxer.h"

typedef struct Vib {
    u8 pad0[2];
    u8 smallMotor;                      // actuator byte 0 of PadSetAct(port, &smallMotor, 2) (DualShock; PadSetActAlign table 00 01 FF..): 1 while D_80135E38_vibSmallTimer runs; for the PadGetState 2 pad (PadSetAct from &unk1, 3 bytes) a D_8012EE20_vibPatterns 0/1 byte
    u8 largeMotor;                      // actuator byte 1 (DualShock; PadSetActAlign table 00 01 FF..): D_80135E3C_vibLevel, which D_80135E40_vibLargeTimer raises to timer + 0x80 (max 0xFF)
    u8 pad4[4];
} Vib;

extern Boxer D_80146380_boxers[];
extern Vib D_8016A468_padAct[];
extern u8 D_8012EE20_vibPatterns[];
extern u32 D_80135D04_options;
extern u32 D_80135C5C_vibrationBits[2];
extern s16 D_80135D0A_playerFlags;
extern u16 D_80135D00_frameCount;
extern s16 D_80135E38_vibSmallTimer[2];
extern s16 D_80135E3C_vibLevel[2];
extern s16 D_80135E40_vibLargeTimer[2];

void Boxing_UpdateVibration_80113188(void) {
    s16 i;
    s16 n;
    s16 on;
    s16 t;
    s16 k;

    for (i = 0; i < 2; i++) {
        n = D_80146380_boxers[i].padPort;

        if (D_80135D04_options & D_80135C5C_vibrationBits[i]) {
            on = (D_80135D0A_playerFlags >> i) & 0x4000;

            switch ((D_80135D0A_playerFlags >> (n * 2)) & 0x300) {
            case 0x100:
                if (D_80135E38_vibSmallTimer[n] != 0) {
                    if (on) {
                        D_8016A468_padAct[n].smallMotor = 1;
                    }

                    D_80135E38_vibSmallTimer[n]--;
                }

                t = D_80135E40_vibLargeTimer[n];
                if (t != 0) {
                    t = D_80135E40_vibLargeTimer[n] + 0x80;
                    if (t > 0xFF) {
                        t = 0xFF;
                    }

                    if (D_80135E3C_vibLevel[n] < t) {
                        D_80135E3C_vibLevel[n] = t;
                    }

                    D_80135E40_vibLargeTimer[n]--;
                }

                if (on) {
                    D_8016A468_padAct[n].largeMotor = D_80135E3C_vibLevel[n];
                }

                D_80135E3C_vibLevel[n] = 0;
                break;
            case 0x200:
                k = 0;

                if (D_80135E38_vibSmallTimer[n] != 0) {
                    k = 0xC0;
                    D_80135E38_vibSmallTimer[n]--;
                }

                t = D_80135E40_vibLargeTimer[n];
                if (t != 0) {
                    t = D_80135E40_vibLargeTimer[n] + 0x80;
                    if (t > 0xFF) {
                        t = 0xFF;
                    }

                    if (D_80135E3C_vibLevel[n] < t) {
                        D_80135E3C_vibLevel[n] = t;
                    }

                    D_80135E40_vibLargeTimer[n]--;
                }

                if (on) {
                    k += D_80135E3C_vibLevel[n];
                }

                D_80135E3C_vibLevel[n] = 0;
                k >>= 5;

                if (k >= 8) {
                    k = 7;
                }

                if (on && k) {
                    D_8016A468_padAct[n].smallMotor = D_8012EE20_vibPatterns[((D_80135D00_frameCount >> 1) & 7) + k * 8];
                }
                break;
            }
        }
    }
}
