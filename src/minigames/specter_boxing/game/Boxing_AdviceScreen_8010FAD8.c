#include "ctx.h"
#include "boxer.h"

typedef struct {
    s16 x, y;
} DVec;

typedef struct {
    s16 x, y, w, h;
} Box;

typedef struct {
    u32 a, b, c;
} Spr;

typedef struct {
    s16 clip[4];
    s16 ofs[2];
    u8 pad[0x5C - 0xC];
} DrawEnv;

typedef struct {
    u8 pad[0x40];
} Blk40;

typedef struct {
    u8 pad0[0xC];
    u8 u0;                              // SPRT u0 of the sprite Boxing_DrawSprite_80101F00 just built
    u8 padD[3];
    s16 w;                              // SPRT width
} Prim;

extern s32 *D_800BCE44_models;
extern u8 *D_800BCE4C_hudOt;
extern s16 D_800BCE94_bufIdx;
extern s16 D_800BCE16_sceneTimer;
extern s16 D_800BCDFC_frameCount;
extern s16 D_800BCE04_gameFlags;
extern u16 D_800BCE06_playerFlags;
extern s32 D_800BCE1C_padHeld;
extern s16 D_800BCEBE_bgmIndex;
extern s16 D_800BCEC8_bgmVolume;
extern u8 *D_800BCE8C_curOt;
extern Prim *D_800BCE24_primCursor;
extern SVECTOR D_800BCE3C_camRot;
extern s32 D_800BCE88_padPressed;

extern u8 D_80159FA0_boxerModelCopies[];
extern DrawEnv D_8016A4D0_drawEnvs[];
extern Boxer D_80146380_boxers[];
extern u8 D_801473D0_hudOts[];
extern s8 *D_8012D0E8_adviceDemoScripts[];
extern u8 *D_8012D034_adviceText[];
extern u8 D_8012F478_pressToReturnText[];
extern MATRIX D_801360E0_camMatrix;
extern Blk40 D_8016A3E8_drawEnvPrims[];

extern void func_80118678(void *, void *, s32);
extern void func_8011A4F0(void *, DVec *);
extern void Boxing_InitBoxers_801053FC(void);
extern void Boxing_ResetRound_8010A19C(void);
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
extern void Boxing_PrintText_80104BA4(u8 *);
extern void Boxing_DrawArrows_80115334(Box *, u8 *, s32);
extern void func_8011CF98(SVECTOR *, MATRIX *);
extern void Boxing_UpdateBoxer_80108468(Boxer *);
extern void Boxing_DrawBoxer_80101620(Boxer *, s32, MATRIX *, u8 *, s32, s32);
extern void Boxing_DrawModel_80104818(u8 *, MATRIX *, u8 *, s32);
extern void func_8011C3C8(u8 *, void *);
extern void func_8011C408(u8 *, u8 *, u8 *);
extern void Boxing_PlaySE_80112038(s32);

void Boxing_AdviceScreen_8010FAD8(void) {
    Spr spr[2];
    u8 *bufs[4];
    DVec ofs;
    Box box;
    SVECTOR rot;
    MATRIX m;
    s16 i;
    u8 *dst;
    u8 *base;
    u8 *src;
    s32 len;
    s16 sel;
    s8 *seq;
    s16 mark;
    s16 cnt;
    s16 old;
    s16 c;
    s16 d;
    s8 k;
    Prim *p;
    Boxer *e;

    dst = D_80159FA0_boxerModelCopies;
    for (i = 0; i < 2; i++) {
        base = (u8 *)D_800BCE44_models;
        src = base + ((s32 *)base)[i + 14];
        bufs[i] = src;
        bufs[i + 2] = dst;
        len = base + ((s32 *)base)[i + 15] - src;
        func_80118678(dst, src, len);
        dst += len;
    }
    for (i = 0; i < 2; i++) {
        ofs.x = D_8016A4D0_drawEnvs[i].ofs[0] - 0x5D;
        ofs.y = D_8016A4D0_drawEnvs[i].ofs[1];
        func_8011A4F0(&spr[i], &ofs);
    }
    Boxing_InitBoxers_801053FC();
    Boxing_ResetRound_8010A19C();
    D_80146380_boxers[0].z = -0x20;
    Boxing_ClearOTs_80117EC4();
    D_800BCE4C_hudOt = D_801473D0_hudOts;
    mark = 0;
    cnt = 0;
    D_800BCE94_bufIdx = 0;
    D_800BCE16_sceneTimer = 0;
    D_800BCDFC_frameCount = 0;
    D_800BCE04_gameFlags = 0x210;
    D_800BCE06_playerFlags |= 0xC000;
    func_8011964C(1);
    D_800BCE1C_padHeld = -1;
    func_801196E4(0);
    func_801209D8(0);
    e = D_80146380_boxers;
    e->stick[3] = 0;
    e->stick[2] = 0;
    e->stick[1] = 0;
    e->stick[0] = 0;
    sel = 0;
    seq = D_8012D0E8_adviceDemoScripts[0] - 5;
    do {
        if (D_800BCEBE_bgmIndex != 1 || D_800BCEC8_bgmVolume == 0) {
            if (D_800BCEBE_bgmIndex < 0 || D_800BCEC8_bgmVolume == 0) {
                Boxing_PlayBgm_8011187C(1);
            } else {
                Boxing_FadeOutBgm_801121B4(0x32);
            }
        }
        Boxing_BeginFrame_801135E8(0);
        func_80119B08(D_800BCE8C_curOt, 0x400);
        D_800BCDFC_frameCount++;
        Boxing_DrawSprite_80101F00(D_800BCE4C_hudOt, 8, 0xC, 0x19);
        Boxing_DrawBackdrop_8010CCCC();
        Boxing_PrintText_80104BA4(D_8012F478_pressToReturnText);
        Boxing_PrintText_80104BA4(D_8012D034_adviceText[sel]);
        p = D_800BCE24_primCursor;
        Boxing_DrawSprite_80101F00(D_800BCE4C_hudOt + 0x34, 0xA8, 0xE1, 0x20);
        p->w = 0x12;
        if (D_800BCDFC_frameCount & 0x10) {
            p->u0 += 0x12;
        }
        if (D_800BCDFC_frameCount & 8) {
            box.x = 0xAC;
            box.y = 0x31;
            box.w = 0xC;
            box.h = 0x10;
            Boxing_DrawArrows_80115334(&box, D_800BCE4C_hudOt + 0x34, 3);
        }
        if (mark != 0 && ((D_800BCDFC_frameCount - mark) & 0x18)) {
            Boxing_DrawSprite_80101F00(D_800BCE4C_hudOt + 0x34, 0x2D, 0x90, 0x1F);
        }
        D_800BCE3C_camRot.vx = 0x240;
        D_800BCE3C_camRot.vz = 0;
        D_800BCE3C_camRot.vy = ((D_800BCE1C_padHeld & 0xC) != 0) << 11;
        func_8011CF98(&D_800BCE3C_camRot, &D_801360E0_camMatrix);
        D_801360E0_camMatrix.t[1] = 0x50;
        D_801360E0_camMatrix.t[0] = 0;
        D_801360E0_camMatrix.t[2] = 0x12C0;
        if (--cnt < 0) {
            seq += 5;
            cnt = seq[0];
            while (cnt == 0) {
                k = seq[1];
                if (k < 0) {
                    if (k != -1) {
                        mark = D_800BCDFC_frameCount | 0xFF00;
                    } else {
                        mark = 0;
                    }
                    seq += 2;
                } else {
                    seq = D_8012D0E8_adviceDemoScripts[sel] + k;
                }
                cnt = seq[0];
            }
        }
        e = D_80146380_boxers;
        for (i = 0; i < 4; i++) {
            c = seq[i + 1];
            d = c - e->stick[i];
            if (d >= 0) {
                d += 0x10;
            } else {
                d -= 0x10;
            }
            e->stick[i] += d / 4;
            if ((d ^ (c - e->stick[i])) < 0) {
                e->stick[i] = c;
            }
        }
        Boxing_UpdateBoxer_80108468(e);
        Boxing_DrawBoxer_80101620(e, 0, &D_801360E0_camMatrix, D_800BCE8C_curOt, 0, 0);
        for (i = 0; i < 4; i += 2) {
            m.t[0] = i * 36 - 36;
            m.t[1] = 0x90;
            m.t[2] = 0xE10;
            rot.vx = -0x180;
            rot.vy = 0;
            rot.vz = 0;
            func_8011CF98(&rot, &m);
            Boxing_DrawModel_80104818(bufs[i + 1], &m, D_800BCE8C_curOt, 0x10);
            rot.vx = -0x180 - e->stick[i + 1] * 8;
            rot.vy = -e->stick[i] * 8;
            rot.vz = 0;
            func_8011CF98(&rot, &m);
            Boxing_DrawModel_80104818(bufs[i], &m, D_800BCE8C_curOt, 0);
        }
        func_8011C3C8(D_800BCE4C_hudOt + 0x10, &D_8016A3E8_drawEnvPrims[D_800BCE94_bufIdx]);
        func_8011C408(D_800BCE4C_hudOt + 0x10, D_800BCE8C_curOt, D_800BCE8C_curOt + 0xFFC);
        func_8011C3C8(D_800BCE4C_hudOt + 0x10, &spr[D_800BCE94_bufIdx]);
        i = sel;
        if (D_800BCE88_padPressed & 0x8000) {
            if (--sel < 0) {
                sel = 3;
            }
        }
        if (D_800BCE88_padPressed & 0x2000) {
            if (++sel >= 4) {
                sel = 0;
            }
        }
        if (i != sel) {
            Boxing_PlaySE_80112038(1);
            cnt = 0;
            mark = 0;
            seq = D_8012D0E8_adviceDemoScripts[sel] - 5;
        }
    } while (!(D_800BCE88_padPressed & 0x860));
    func_801196E4(0);
    func_801209D8(0);
    Boxing_PlaySE_80112038(1);
}
