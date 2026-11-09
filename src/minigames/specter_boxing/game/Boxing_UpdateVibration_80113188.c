#include "ctx.h"
#include "boxer.h"
#include "minigame_pad.h"
#include "boxing.h"

// Data only this file uses. A definition here is placed at its original address; what is still extern
// lives in the image's disassembly.
extern u8 D_8012EE20_vibPatterns[];
u32 D_80135C5C_vibrationBits[2] = { 2, 0x10000 };

// Data other files use too (declared in their headers), defined in the file that owns it.
s16 D_80135E38_vibSmallTimer[2] = { 0 };
s16 D_80135E3C_vibLevel[2] = { 0 };
s16 D_80135E40_vibLargeTimer[2] = { 0 };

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
