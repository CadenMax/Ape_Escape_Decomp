#include "ctx.h"
#include "tag24.h"
#include "game.h"
#include "pad.h"

typedef struct {
    u8 tag[3], len;
    u8 r, g, b, code;
    s16 x, y;
    u32 uvclut;
    s16 w, h;
} Sprt;

typedef struct {
    u8 tag[3], len;
    u8 r, g, b, code;
    s16 x, y;
    u32 uvclut;
} Sprite;

typedef struct {
    u8 tag[3], len;
    u32 mode;
} Mode;

typedef struct {
    s32 sel;
    s32 seVol;                          // SFX volume (SoundState.seVol), 0..0x7F
    s32 bgmVol;                         // music volume (SoundState.bgmVol), 0..0x7F
} Menu;

extern Game D_800EC410_game;
extern Menu D_800BF050_pauseOptions;
extern Pad D_800E53E0_pad;
extern u32 D_800B2918_optionsCursorUV;
extern u32 D_800B2900_optionsIconUVs[];
extern u8 D_800B2924_optionsStrings[];
extern void Pause_DrawWindow_80081FAC(s32, s32, s32, s32);
extern void Pause_DrawVolumeBar_800833FC(s32, s32, s32);
extern u8 *Str_Nth_800833CC(u8 *, s32);
extern void Font_DrawString_8008231C(u8 *, s32, s32, s32);
extern void Pause_DrawCursor_800821B0(s32, s32, s32);
extern void Text_SetPos_8008DE90(s32, s32);
extern void Text_Print_8008DEA8(u8 *);
extern void Sound_PlaySE_800878D0(s32);
extern s32 Sound_SetStereo_80087D3C(s32);
extern s32 Sound_SetVolume_800863BC(s32, s32);
extern void Sound_ResetVolume_80086500(s32);
extern void Sound_GetVolume_8008658C(void *);
extern void Pause_DrawLabels_80081DE8(void);

// Pause OPTIONS page (Vibration, Sound Stereo/Mono, Music, SFX, Default
// Settings). Returns -1 when the player backs out.
s32 Pause_OptionsScreen_80082E3C(void) {
    s32 sel = D_800BF050_pauseOptions.sel;
    u32 *ot = D_800EC410_game.ot;
    u8 *p;
    u32 t;
    s32 i;
    u32 btn;
    s32 v;
    u8 *tbl;
    s32 t2;

    Pause_DrawWindow_80081FAC(0x1E, 0x1E, 0x130, 0xB0);
    p = D_800EC410_game.prim;
    ((Sprt *)p)->len = 4;
    ((Sprt *)p)->code = 0x65;
    t = (D_800EC410_game.frame >> 2) % 3;

    if (sel < 5) {
        ((Sprt *)p)->x = 0x1C;
        ((Sprt *)p)->y = sel * 26 - (t - 0x1C);
    } else {
        ((Sprt *)p)->x = 0xDC;
        ((Sprt *)p)->y = 0x9E - t;
    }

    ((Sprt *)p)->uvclut = D_800B2918_optionsCursorUV;
    ((Sprt *)p)->w = 0x20;
    ((Sprt *)p)->h = 0x20;
    addPrim24(ot, p);
    p += 0x14;

    for (i = 0; i < 5; i++) {
        ((Sprite *)p)->len = 3;
        ((Sprite *)p)->code = 0x7D;
        ((Sprite *)p)->x = 0x34;
        ((Sprite *)p)->y = 0x34 + i * 26;
        ((Sprite *)p)->uvclut = D_800B2900_optionsIconUVs[i];
        addPrim24(ot, p);
        p += 0x10;
    }

    D_800EC410_game.prim = p;
    Pause_DrawVolumeBar_800833FC(0xA8, 0x68, D_800BF050_pauseOptions.bgmVol);
    Pause_DrawVolumeBar_800833FC(0xA8, 0x82, D_800BF050_pauseOptions.seVol);
    p = D_800EC410_game.prim;
    ((Mode *)p)->len = 1;
    ((Mode *)p)->mode = 0xE100023A;
    addPrim24(ot, p);
    p += 8;
    D_800EC410_game.prim = p;

    for (i = 0; i < 5; i++) {
        Font_DrawString_8008231C(Str_Nth_800833CC(D_800B2924_optionsStrings, i), 0x54, 0x34 + i * 26, 2);
    }

    tbl = D_800B2924_optionsStrings;
    Font_DrawString_8008231C(Str_Nth_800833CC(tbl, 5), 0xB8, 0x34, 1);
    Font_DrawString_8008231C(Str_Nth_800833CC(tbl, 6), 0xF4, 0x34, 1);
    Pause_DrawCursor_800821B0(D_800EC410_game.vibration ? 0xC8 : 0x104, 0x34, 0x40);
    Font_DrawString_8008231C(Str_Nth_800833CC(tbl, 7), 0xB4, 0x4E, 1);
    Font_DrawString_8008231C(Str_Nth_800833CC(tbl, 8), 0x104, 0x4E, 1);
    Pause_DrawCursor_800821B0(D_800EC410_game.stereo ? 0xD4 : 0x124, 0x4E, 0x58);
    Font_DrawString_8008231C(Str_Nth_800833CC(tbl, 9), 0x104, 0xB6, 0);
    Text_SetPos_8008DE90(0xE4, 0xB6);
    Text_Print_8008DEA8(Str_Nth_800833CC(tbl, 0xB));
    btn = D_800E53E0_pad.held & D_800E53E0_pad.changed;

    switch (sel) {
    case 0:
        if (btn & 0xA0F0) {
            D_800EC410_game.vibration ^= 1;
            Sound_PlaySE_800878D0(3);
        }
        break;
    case 1:
        if (btn & 0xA0F0) {
            D_800EC410_game.stereo ^= 1;
            Sound_SetStereo_80087D3C(D_800EC410_game.stereo);
            Sound_PlaySE_800878D0(3);
        }
        break;
    case 2:
        v = D_800BF050_pauseOptions.bgmVol;

        if (btn & 0x2000) {
            v += 8;
        }

        if (btn & 0x8000) {
            v -= 8;
        }

        if (btn & 0xA000) {
            Sound_PlaySE_800878D0(0x10);
        }

        if (v >= 0) {
            if (v < 0x80) {
                t2 = v;
            } else {
                t2 = 0x7F;
            }
        } else {
            t2 = 0;
        }

        v = t2;
        D_800BF050_pauseOptions.bgmVol = v;
        Sound_SetVolume_800863BC(D_800BF050_pauseOptions.seVol, v);
        break;
    case 3:
        v = D_800BF050_pauseOptions.seVol;

        if (btn & 0x2000) {
            v += 8;
        }

        if (btn & 0x8000) {
            v -= 8;
        }

        if (btn & 0xA000) {
            Sound_PlaySE_800878D0(0x10);
        }

        if (v >= 0) {
            if (v < 0x80) {
                t2 = v;
            } else {
                t2 = 0x7F;
            }
        } else {
            t2 = 0;
        }

        v = t2;
        D_800BF050_pauseOptions.seVol = v;
        Sound_SetVolume_800863BC(v, D_800BF050_pauseOptions.bgmVol);
        break;
    case 4:
        if (btn & 0xF0) {
            Sound_ResetVolume_80086500(1);
            Sound_GetVolume_8008658C(&D_800BF050_pauseOptions.seVol);
            D_800EC410_game.vibration = 1;
            D_800EC410_game.stereo = 1;
            Sound_SetStereo_80087D3C(1);
            Sound_PlaySE_800878D0(3);
        }
        break;
    }

    if (btn & 0x1000) {
        sel--;
        Sound_PlaySE_800878D0(0);
    }

    if (btn & 0x4000) {
        Sound_PlaySE_800878D0(0);
        sel++;
    }

    sel = (sel + 5) % 5;

    if (btn & 0x800) {
        Sound_PlaySE_800878D0(1);
        return -1;
    }

    D_800BF050_pauseOptions.sel = sel;
    Pause_DrawLabels_80081DE8();
    return 0;
}
