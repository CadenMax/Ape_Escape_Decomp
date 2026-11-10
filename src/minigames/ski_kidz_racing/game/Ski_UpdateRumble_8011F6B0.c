// These are declared below as this file's shipped code needs them, not from their headers.
#define DECLARES_D_8014040C_options
#define DECLARES_D_801404F0_rumbleSmall
#include "ctx.h"
#include "ski.h"
#include "minigame_pad.h"
#include "pad.h"

// Declared as `s16 D_8014040C_options` (ski.h declares `u16 D_8014040C_options`): the shipped code in this file needs
// it.
extern s16 D_8014040C_options;

// Declared as `s16 D_801404F0_rumbleSmall[2]` (ski.h declares `s16 D_801404F0_rumbleSmall`): the shipped code in this
// file needs it.
s16 D_801404F0_rumbleSmall[2] = { 0 };

// Data only this file uses. A definition here is placed at its original address; what is still extern
// lives in the image's disassembly.
s32 D_80140304_vibrationBits[2] = { 1, 128 };
// Small-motor patterns by strength: 8 rows of 8 frames, indexed by vol >> 4 with vol clamped to 0 .. 0x80 (row 0, vol
// under 0x10, is never read). vol = 0x80 exactly would read row 8, which is D_80139B78_loadScreenSprites, so the table is
// the 8 rows up to it.
u8 D_80139B38_rumblePatterns[8][8] = {
    { 0, 0, 0, 1, 0, 0, 0, 0 },
    { 0, 1, 0, 0, 0, 1, 0, 0 },
    { 0, 0, 1, 0, 1, 0, 0, 1 },
    { 1, 0, 1, 0, 1, 0, 1, 0 },
    { 1, 1, 0, 1, 1, 0, 1, 0 },
    { 0, 1, 1, 1, 0, 1, 1, 1 },
    { 0, 1, 1, 1, 1, 1, 1, 1 },
    { 1, 1, 1, 1, 1, 1, 1, 1 },
};

// Data other files use too (declared in their headers), defined in the file that owns it.
s16 D_801404F4_rumbleLarge[2] = { 0 };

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

    if (!(D_801403F8_raceFlags & SKI_RACE_MATCH_RACE)) {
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
            case 0x100: // a PadStateStable (DualShock) pad: both motors
                vol = vol + (vol >> 2);
                if (vol < 0) {
                    vol = 0;
                }

                if (vol >= 0x81) {
                    vol = 0x7F;
                }

                idx = vol >> 4;
                if (idx != 0) {
                    D_80179C28_padAct[i].smallMotor = D_80139B38_rumblePatterns[idx][D_801403E2_raceFrame & 7];
                }

                if ((u16)(att - 1) < 0x7F) {
                    att = (att >> 1) + 0x40;
                }

                D_80179C28_padAct[i].largeMotor = att;
                break;
            case 0x200: // a FindCTP1 pad (PadSetAct from unk1, 3 bytes): small motor only
                vol = vol + ((vol + att) >> 1);
                if (vol < 0) {
                    vol = 0;
                }

                if (vol >= 0x81) {
                    vol = 0x7F;
                }

                idx = vol >> 4;
                if (idx != 0) {
                    D_80179C28_padAct[i].smallMotor = D_80139B38_rumblePatterns[idx][(D_801403E2_raceFrame >> 1) & 7];
                }

                D_80179C28_padAct[i].largeMotor = 0;
                break;
            }
        }
    }
}
