#include "ctx.h"

typedef struct {
    u8 pad0[2];
    u8 motor0;                          // 0 / 1 from D_80139B38_rumblePatterns; PadSetAct byte [0] on a PadStateStable pad (options 0x100), [1] on a FindCTP1 pad (0x200)
    u8 motor1;                          // 0, or a level 0x60..0xC0 from D_801404F4_rumbleLarge on a PadStateStable pad (options 0x100); 0 on a FindCTP1 pad (0x200)
    u8 pad4[4];
} Ch;

extern u16 D_801403F8_raceFlags;
extern u16 D_80140364_activePad;
extern s16 D_8014040C_options;
extern s32 D_80140304_vibrationBits[2];
extern s16 D_801404F4_rumbleLarge[2];
extern s16 D_801404F0_rumbleSmall[2];
extern u16 D_801403E2_raceFrame;
extern Ch D_80179C28_padAct[];
extern u8 D_80139B38_rumblePatterns[][8];

void Ski_UpdateRumble_8011F6B0(void) {
    s16 i;
    s16 ch;
    s16 sel;
    s16 vol;
    s16 att;
    s16 v;
    s16 w;
    s16 idx;
    s32 mode;
    s16 t;

    sel = 0;

    if (!(D_801403F8_raceFlags & 0x400)) {
        sel = D_80140364_activePad;
    }

    for (i = 0; i < 2; i++) {
        ch = i ^ sel;
        if (D_8014040C_options & D_80140304_vibrationBits[ch]) {
            vol = 0;
            v = D_801404F4_rumbleLarge[i];
            att = 0;

            if (v != 0) {
                att = v >> 2;
                if (att >= 0x80) {
                    att = 0x80;
                }

                att += 0x40;

                if (v < 0x400) {
                    D_801404F4_rumbleLarge[i] = v - 0x80;
                    if (D_801404F4_rumbleLarge[i] < 0) {
                        D_801404F4_rumbleLarge[i] = 0;
                    }
                } else {
                    t = D_801404F4_rumbleLarge[i] - 0x80;
                    D_801404F4_rumbleLarge[i] = t - ((v - 0x400) >> 3);
                }
            }

            w = D_801404F0_rumbleSmall[i];
            if (w != 0) {
                vol = w >> 2;
                D_801404F0_rumbleSmall[i] = w - 0x80;
                if (D_801404F0_rumbleSmall[i] < 0) {
                    D_801404F0_rumbleSmall[i] = 0;
                }
            }

            mode = (D_8014040C_options >> (i * 2)) & 0x300;
            switch (mode) {
            case 0x100:
                vol = vol + (vol >> 2);
                if (vol < 0) {
                    vol = 0;
                }

                if (vol >= 0x81) {
                    vol = 0x7F;
                }

                idx = vol >> 4;
                if (idx != 0) {
                    D_80179C28_padAct[i].motor0 = D_80139B38_rumblePatterns[idx][D_801403E2_raceFrame & 7];
                }

                if ((u16)(att - 1) < 0x7F) {
                    att = (att >> 1) + 0x40;
                }

                D_80179C28_padAct[i].motor1 = att;
                break;
            case 0x200:
                vol = vol + ((vol + att) >> 1);
                if (vol < 0) {
                    vol = 0;
                }

                if (vol >= 0x81) {
                    vol = 0x7F;
                }

                idx = vol >> 4;
                if (idx != 0) {
                    D_80179C28_padAct[i].motor0 = D_80139B38_rumblePatterns[idx][(D_801403E2_raceFrame >> 1) & 7];
                }

                D_80179C28_padAct[i].motor1 = 0;
                break;
            }
        }
    }
}
