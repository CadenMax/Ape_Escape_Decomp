#include "ctx.h"

typedef struct {
    s16 x, y, w, h;
} Box;

typedef struct {
    s16 x, y, w, h;
} Rct;

typedef struct {
    Rct clip;
    s16 ofs[2];
    u8 pad[0x5C - 0xC];
} DrawEnv;

typedef struct {
    u8 pad[0x40];
} Blk40;

typedef struct {
    s16 unk0;
    s16 var1;                           // first variable slot (reserved by FF51): ModeSelect writes "1"/"2" (((cur - 3) & 1) + 0x31), but this record has no FF41 code, so it is not drawn
} Txt;

typedef struct {
    s16 w;
    u8 b2;
    u8 b3;
    u8 pad[0x1E];
} Pad22;

extern s32 *D_80135D48_models;
extern u8 *D_80135D50_hudOt;
extern s16 D_80135D98_bufIdx;
extern s16 D_80135D1A_sceneTimer;
extern s16 D_80135D00_frameCount;
extern s16 D_80135D08_gameFlags;
extern s32 D_80135D20_padHeld;
extern s16 D_80135DC2_bgmIndex;
extern s16 D_80135DCC_bgmVolume;
extern u8 *D_80135D90_curOt;
extern u8 *D_80135D28_primCursor;
extern s32 D_80135D8C_padPressed;
extern s32 D_80135DA4_pad1Pressed;
extern s16 D_80135DD4_modeSelectCursor;
extern s16 D_80135D0C_menuPadPort;
extern u8 *D_80135C4C_strAdviceReturn[2];

extern u8 D_80159FA0_boxerModelCopies[];
extern DrawEnv D_8016A4D0_drawEnvs[];
extern u8 D_801473D0_hudOts[];
extern s16 D_8012CFFC_carouselSpin[];
extern Blk40 D_8016A3E8_drawEnvPrims[];
extern Txt D_8012F440_noAnalogText[];
extern u8 *D_8012D020_modeNames[];
extern s16 D_8012D02C_modeActions[];
extern s16 D_80135E2C_padState[4] __attribute__((section(".data")));
extern Pad22 D_8016A3A0_padBufs[];

extern void func_80118678(void *, void *, s32);
extern void Boxing_ClearOTs_80117EC4(void);
extern void func_8011964C(s32);
extern void func_801196E4(s32);
extern void func_801209D8(s32);
extern void Boxing_PlayBgm_8011187C(s32);
extern void Boxing_FadeOutBgm_801121B4(s32);
extern void Boxing_BeginFrame_801135E8(s32);
extern void func_80119B08(void *, s32);
extern void Boxing_DrawSprite_80101F00(u8 *, s32, s32, s32);
extern void Boxing_DrawBackdrop_8010CCCC(void);
extern void Boxing_PrintText_80104BA4(void *);
extern void Boxing_GetTextRect_80104CB4(void *, Box *);
extern void Boxing_DrawWindow_80118290(Box *);
extern void Boxing_DrawFrame_80114F98(Box *, u8 *, s32);
extern void Boxing_DrawArrows_80115334(Box *, u8 *, s32);
extern void func_8011CF98(SVECTOR *, MATRIX *);
extern void func_8011CB68(MATRIX *, VECTOR *);
extern void Boxing_DrawModel_80104818(u8 *, MATRIX *, u8 *, s32);
extern void func_8011C3C8(u8 *, void *);
extern void func_8011C408(u8 *, u8 *, u8 *);
extern void func_8011A470(u8 *, Rct *);
extern void Boxing_PlaySE_80112038(s32);
extern int abs(int);

s16 Boxing_ModeSelect_8010F348(s16 initial) {
    u8 *bufs[6];
    SVECTOR rot;
    VECTOR sc;
    MATRIX m;
    Rct r;
    Box b1;
    Box b2;
    s16 i;
    u8 *dst;
    u8 *base;
    u8 *src;
    s32 len;
    s16 cur;
    s16 zoom;
    s16 spin;
    s16 sel;
    s16 ret;
    s16 ang;
    s16 k;
    s16 t;
    s16 a;
    s32 v;
    s32 z;
    u8 *txt;

    cur = initial;
    dst = D_80159FA0_boxerModelCopies;
    for (i = 0; i < 3; i++) {
        base = (u8 *)D_80135D48_models;
        src = base + ((s32 *)base)[i + 11];
        bufs[i] = src;
        bufs[i + 3] = dst;
        len = base + ((s32 *)base)[i + 12] - src;
        func_80118678(dst, src, len);
        dst += len;
    }
    Boxing_ClearOTs_80117EC4();
    spin = 0;
    zoom = (cur == 0) << 3;
    sel = D_80135DD4_modeSelectCursor;
    D_80135D50_hudOt = D_801473D0_hudOts;
    D_80135D98_bufIdx = 0;
    D_80135D1A_sceneTimer = 0;
    D_80135D00_frameCount = 0;
    D_80135D08_gameFlags = 0x100;
    func_8011964C(1);
    D_80135D20_padHeld = -1;
    func_801196E4(0);
    func_801209D8(0);
    do {
        do {
            if (D_80135DC2_bgmIndex != 1 || D_80135DCC_bgmVolume == 0) {
                if (D_80135DC2_bgmIndex < 0 || D_80135DCC_bgmVolume == 0) {
                    Boxing_PlayBgm_8011187C(1);
                } else {
                    Boxing_FadeOutBgm_801121B4(0x32);
                }
            }
            Boxing_BeginFrame_801135E8(1);
            func_80119B08(D_80135D90_curOt, 0x400);
            ang = -0x100;
            D_80135D00_frameCount++;
            Boxing_DrawSprite_80101F00(D_80135D50_hudOt, 8, 0xC, 0x18);
            Boxing_DrawBackdrop_8010CCCC();
            rot.vx = 0x28;
            rot.vz = 0;
            if (spin >= 0) {
                ang += D_8012CFFC_carouselSpin[spin];
            } else {
                ang -= D_8012CFFC_carouselSpin[-spin];
            }
            for (i = -1; i < 4; i++) {
                k = (sel + i + 5) % 6;
                rot.vy = -ang * 2;
                func_8011CF98(&rot, &m);
                t = (abs(ang) - 8) >> 2;
                m.t[0] = ang * 2;
                z = m.m[2][2];
                m.t[1] = 0x38;
                z = 0x1770 - ((z * 7) >> 7);
                m.t[2] = z;
                if (t > 0x20) {
                    t = 0x20;
                }
                if (t < 0) {
                    t = 0;
                }
                v = (0x20 - t) * zoom;
                sc.vx = sc.vy = sc.vz = (v << 2) + 0xC00;
                func_8011CB68(&m, &sc);
                ang += 0x80;
                Boxing_DrawModel_80104818(bufs[k], &m, D_80135D90_curOt, -0x7D0);
            }
            func_8011C408(D_80135D50_hudOt + 0x10, D_80135D90_curOt, D_80135D90_curOt + 0xFFC);
            r = D_8016A4D0_drawEnvs[D_80135D98_bufIdx].clip;
            r.x = 0x20;
            r.w = 0x100;
            func_8011A470(D_80135D28_primCursor, &r);
            func_8011C3C8(D_80135D50_hudOt + 0x10, D_80135D28_primCursor);
            D_80135D28_primCursor += 0xC;
            func_8011C3C8(D_80135D50_hudOt + 0x14, &D_8016A3E8_drawEnvPrims[D_80135D98_bufIdx]);
            if (cur >= 3) {
                D_8012F440_noAnalogText[0].var1 = ((cur - 3) & 1) + 0x31;
                Boxing_PrintText_80104BA4(D_8012F440_noAnalogText);
                Boxing_GetTextRect_80104CB4(D_8012F440_noAnalogText, &b1);
                Boxing_DrawWindow_80118290(&b1);
            }
            for (i = 0; i < 3; i++) {
                if (i != 0) {
                    txt = D_80135C4C_strAdviceReturn[i - 1];
                } else {
                    txt = D_8012D020_modeNames[sel];
                }
                Boxing_PrintText_80104BA4(txt);
                if (i == cur) {
                    Boxing_GetTextRect_80104CB4(txt, &b2);
                    Boxing_DrawFrame_80114F98(&b2, D_80135D50_hudOt + 0x34, 0xF);
                    if (i == 0 && (D_80135D00_frameCount & 8)) {
                        Boxing_DrawArrows_80115334(&b2, D_80135D50_hudOt + 0x34, 3);
                    }
                }
            }
            if (spin != 0) {
                if (spin >= 0) {
                    spin--;
                } else {
                    spin++;
                }
            }
            if (cur < 3) {
                if ((D_80135D8C_padPressed & 0x1000) && cur > 0) {
                    cur--;
                    Boxing_PlaySE_80112038(1);
                }
                if ((D_80135D8C_padPressed & 0x4000) && cur < 2) {
                    cur++;
                    Boxing_PlaySE_80112038(1);
                }
            }
            if (cur == 0) {
                if (zoom < 8) {
                    zoom++;
                }
                if (D_80135D8C_padPressed & 0x8000) {
                    sel--;
                    spin = -0x10;
                    if (sel < 0) {
                        sel = 2;
                    }
                    Boxing_PlaySE_80112038(1);
                }
                if (D_80135D8C_padPressed & 0x2000) {
                    sel++;
                    spin = 0x10;
                    if (sel >= 3) {
                        sel = 0;
                    }
                    Boxing_PlaySE_80112038(1);
                }
            } else if (zoom != 0) {
                zoom--;
            }
        } while (!(D_80135D8C_padPressed & 0x860));
        D_80135D0C_menuPadPort = !(D_80135DA4_pad1Pressed & 0x860);
        if (cur != 0) {
            ret = D_8012D02C_modeActions[cur - 1];
        } else {
            ret = sel;
        }
        cur = 0;
        if ((u16)ret < 3) {
            if (ret == 1) {
            for (k = 1; k >= 0; k--) {
                t = D_8016A3A0_padBufs[k].w & ~0xF00;
                if (D_80135E2C_padState[k] != 2 || t != 0x7000) {
                    cur = k + 3;
                    ret = -2;
                }
            }
            }
        }
        if (ret >= 0) {
            Boxing_PlaySE_80112038(0);
        } else {
            Boxing_PlaySE_80112038(1);
        }
    } while (ret < -1);
    func_801196E4(0);
    func_801209D8(0);
    D_80135DD4_modeSelectCursor = sel;
    return ret;
}
