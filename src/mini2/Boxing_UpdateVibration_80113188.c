#include "ctx.h"

typedef struct Ent {
    u8 pad0[0x786];
    s16 unk786;
    u8 pad788[0xA0];
} Ent;

typedef struct Vib {
    u8 pad0[2];
    u8 unk2;
    u8 unk3;
    u8 pad4[4];
} Vib;

extern Ent D_80146380[];
extern Vib D_8016A468[];
extern u8 D_8012EE20[];
extern u32 D_800BCE00;
extern u32 D_800BCD58[2];
extern s16 D_800BCE06;
extern u16 D_800BCDFC;
extern s16 D_800BCF34[2];
extern s16 D_800BCF38[2];
extern s16 D_800BCF3C[2];

void Boxing_UpdateVibration_80113188(void) {
    s16 i;
    s16 n;
    s16 on;
    s16 t;
    s16 k;

    for (i = 0; i < 2; i++) {
        n = D_80146380[i].unk786;
        if (D_800BCE00 & D_800BCD58[i]) {
            on = (D_800BCE06 >> i) & 0x4000;
            switch ((D_800BCE06 >> (n * 2)) & 0x300) {
            case 0x100:
                if (D_800BCF34[n] != 0) {
                    if (on) {
                        D_8016A468[n].unk2 = 1;
                    }
                    D_800BCF34[n]--;
                }
                t = D_800BCF3C[n];
                if (t != 0) {
                    t = D_800BCF3C[n] + 0x80;
                    if (t > 0xFF) {
                        t = 0xFF;
                    }
                    if (D_800BCF38[n] < t) {
                        D_800BCF38[n] = t;
                    }
                    D_800BCF3C[n]--;
                }
                if (on) {
                    D_8016A468[n].unk3 = D_800BCF38[n];
                }
                D_800BCF38[n] = 0;
                break;
            case 0x200:
                k = 0;
                if (D_800BCF34[n] != 0) {
                    k = 0xC0;
                    D_800BCF34[n]--;
                }
                t = D_800BCF3C[n];
                if (t != 0) {
                    t = D_800BCF3C[n] + 0x80;
                    if (t > 0xFF) {
                        t = 0xFF;
                    }
                    if (D_800BCF38[n] < t) {
                        D_800BCF38[n] = t;
                    }
                    D_800BCF3C[n]--;
                }
                if (on) {
                    k += D_800BCF38[n];
                }
                D_800BCF38[n] = 0;
                k >>= 5;
                if (k >= 8) {
                    k = 7;
                }
                if (on && k) {
                    D_8016A468[n].unk2 = D_8012EE20[((D_800BCDFC >> 1) & 7) + k * 8];
                }
                break;
            }
        }
    }
}
