// These functions are declared below with the call types this file's shipped code needs, not from their headers.
#define DECLARES_Ski_Fatal_8011F598
#define DECLARES_Ski_PlayMenuBGM_8010A094
#define DECLARES_Ski_ResetModelPrims_80117240
#include "ctx.h"
#include "libgpu.h"
#include "ski.h"

// Declared as taking no arguments (the definition takes 1): the shipped code in this file needs it.
void Ski_Fatal_8011F598(void);

// Declared as taking 1 argument (the definition takes none): the shipped code in this file needs it.
void Ski_PlayMenuBGM_8010A094(s16);

// Declared as unprototyped (no argument conversions) (the definition takes s16): the shipped code in this file needs
// it.
void Ski_ResetModelPrims_80117240();
extern int abs(int);

typedef struct {
    u8 len[4];
    u32 rgbc0;
    u32 xy0;
    u32 rgb1;
    u32 xy1;
    u32 rgb2;
    u32 xy2;
    u32 rgb3;
    u32 xy3;
} PolyG4;

typedef struct {
    u8 dat[0x40];
} DrEnv;

extern s32 D_801403FC_terrainPrimBufs;
extern s32 *D_8014037C_charSelectPack;
extern s32 D_80140394_padHeld;
extern u32 *D_801403A4_curOt;
extern s16 D_801403D0_bufIdx;
extern s16 D_8014039E_geomScreen[1];
extern s16 D_80140408_rightStickY;
extern s16 D_8014040A_rightStickYP2;
extern s16 D_8014040E_propTextCount;
extern s16 D_801403D8_textGlyphCount;
extern s32 D_80140450_pad1Pressed;
extern s32 D_80140454_pad2Pressed;
extern s16 D_801384D8_charSelectOrder[];
extern SVECTOR D_801384E4_charSelectPoseKeys[2][11];
extern u16 D_801384B4_menuScrollCurve[];
extern MATRIX D_80142C08_viewMatrix;
extern MATRIX D_80144E40_modelViewTrans;
extern u32 D_80144E98_modelOts[][2][0x40];
extern DRAWENV D_80179C80_drawEnvs[];
extern DR_MODE D_8015F228_textDrawModes[];
extern u8 D_801402AC_player1Str[];
extern u8 D_801402B4_player2Str[];

extern void DrawSync(s32);
extern void Ski_Free_8011F244(void *ptr);
extern void SetSprt(SPRT *);
extern void SetSemiTrans(void *, s32);
extern void SetShadeTex(SPRT *, s32);
extern void SetTile(TILE *);
extern void SetDrawMode(DR_MODE *, s32, s32, s32, s32);
extern s32 GetTPage(s32, s32, s32, s32);
extern void Ski_InitModels_8010F10C(void);
extern void Ski_InitMenuBackground_80104C60(s16 theme);
extern void SetDispMask(s32);
extern void Ski_ResetOTs_80123760(void);
extern void Ski_UpdatePads_8011F930(void);
extern void Ski_StartFrame_8011FADC(s16 stick);
extern void Ski_DrawMenuBackground_80105118(void);
extern void AddPrim(u32 *, void *);
extern void SetDefDrawEnv(DRAWENV *, s32, s32, s32, s32);
extern void SetDrawEnv(void *, DRAWENV *);
extern void RotMatrix(SVECTOR *, MATRIX *);
extern void ScaleMatrix(MATRIX *, VECTOR *);
extern void SetGeomScreen(s32);
extern void SetGeomOffset(s32, s32);
extern void ClearOTag(u32 *, s32);
extern void AddPrims(u32 *, void *, void *);
extern s16 Ski_PlaySE_8011F2E0(s16 idx);

static inline void setspr(SPRT *s, s16 x, s16 y, s16 w, s16 h, s16 u, s16 v, s16 clut) {
    SetSprt(s);
    SetSemiTrans(s, 0);
    SetShadeTex(s, 1);
    s->r0 = 0x80;
    s->g0 = 0x80;
    s->b0 = 0x80;
    s->x0 = x;
    s->y0 = y;
    s->w = w;
    s->h = h;
    s->u0 = u;
    s->v0 = v;
    s->clut = clut;
}

s16 Ski_CharacterSelect_80107170(s16 chr, u16 players) {
    s16 rnd[8];
    SVECTOR rot;
    SPRT sa[2];
    TILE tb[2];
    DR_MODE mc[2];
    SPRT sd[2];
    SPRT se[2];
    DR_MODE mf[2];
    SPRT sg[2][5];
    SPRT sh[2][5];
    DR_MODE mm[2];
    DrEnv pa[2];
    DrEnv pb[2][3];
    PolyG4 pc[2][3];
    s16 ya[4];
    SVECTOR pose[11];
    VECTOR scale;
    DRAWENV env;
    s16 scroll;
    s16 cur;
    s16 anim;
    s16 timer;
    s16 i;
    s16 j;
    s16 idx;
    s16 v;
    s16 d;
    s16 x;
    s16 t;
    s16 yo;
    s32 m;
    s32 h2;
    s32 tt;
    s32 base;
    s32 pad;
    s32 base2;
    s32 vb;
    s32 *p;
    s16 x0;
    s16 y0;
    s16 x1;
    s16 y1;
    s16 a;
    s16 f;
    SVECTOR *p0;
    SVECTOR *p1;
    u32 *w;

    for (i = 0; i < 4; i++) {
        if (D_801384D8_charSelectOrder[i] == chr) {
            break;
        }
    }

    cur = i;
    if (cur < 0) {
        cur = 0;
    }

    if (cur >= 5) {
        cur = 4;
    }

    Ski_PlayMenuBGM_8010A094(chr);

    if (D_801403FC_terrainPrimBufs != 0) {
        Ski_Free_8011F0D4((void *)D_801403FC_terrainPrimBufs);
        D_801403FC_terrainPrimBufs = 0;
    }

    for (i = (*D_8014037C_charSelectPack >> 2) - 2; i >= 0; i--) {
        p = (s32 *)((u8 *)D_8014037C_charSelectPack + D_8014037C_charSelectPack[i]);
        if (*p > 0x5480) {
            Ski_Fatal_8011F598();
        }

        p = (s32 *)Ski_Decompress_8011E748((u8 *)p, 0);
        Ski_LoadTim_8011EC00((u32 *)p, -1, -1, -1, -1);
        DrawSync(0);
        Ski_Free_8011F244(p);
    }

    for (i = 0; i < 5; i++) {
        rnd[i] = Ski_Rand_8011EF80() & 0xFFF;
    }

    for (i = 0; i < 2; i++) {
        setspr(&sa[i], 0xCE, 0x10, 0x68, 0x30, 0x60, 0x60, 0x7918);
        SetTile(&tb[i]);
        SetSemiTrans(&tb[i], 1);
        tb[i].x0 = 0xD4;
        tb[i].y0 = 0x16;
        tb[i].w = 0x68;
        tb[i].h = 0x30;
        (&tb[i])->g0 = 0x40;
        (&tb[i])->r0 = 0;
        (&tb[i])->b0 = 0x20;
        SetDrawMode(&mc[i], 0, 0, (u16)GetTPage(1, 0, 0x280, 0), 0);
        setspr(&sd[i], 0, 0, 0x40, 0x10, 0, 0, 0x78D8);
        se[i] = sd[i];
        SetSemiTrans(&se[i], 1);
        se[i].clut = 0x78DC;
        SetDrawMode(&mf[i], 0, 0, (u16)GetTPage(0, 2, 0x2C0, 0), 0);

        for (j = 0; j < 5; j++) {
            setspr(&sg[i][j], 0xD8, 0x78, 0x60, 0xC, 0, 0, 0x78D9);
            sh[i][j] = sg[i][j];
            SetSemiTrans(&sh[i][j], 1);
            sh[i][j].clut = 0x78DC;
        }

        SetDrawMode(&mm[i], 0, 0, (u16)GetTPage(0, 2, 0x280, 0), 0);
    }

    Ski_InitModels_8010F10C();
    Ski_InitMenuBackground_80104C60(0);
    scroll = 0;
    timer = 0;
    SetDispMask(1);
    Ski_ResetOTs_80123760();
    anim = 0;
    rot.vx = rot.vy = rot.vz = 0;
    D_80140394_padHeld = -1;

    for (;;) {
        scale.vx = scale.vy = scale.vz = 0x2000;
        Ski_UpdatePads_8011F930();
        Ski_StartFrame_8011FADC(1);
        Ski_DrawMenuBackground_80105118();
        AddPrim(D_801403A4_curOt + 1, &sa[D_801403D0_bufIdx]);
        AddPrim(D_801403A4_curOt + 1, &tb[D_801403D0_bufIdx]);
        AddPrim(D_801403A4_curOt + 1, &mc[D_801403D0_bufIdx]);
        v = abs(scroll) - 8;
        if (v <= 0) {
            x0 = 0xD6;
            y0 = 0x74;
            x1 = 0xD9;
            y1 = 0x77;
            sd[D_801403D0_bufIdx].x0 = 0xE0;
            sd[D_801403D0_bufIdx].y0 = 0x56;
            se[D_801403D0_bufIdx].x0 = 0xE5;
            se[D_801403D0_bufIdx].y0 = 0x5B;
        } else {
            d = v / 3;
            x0 = d + 0xD6;
            y0 = d + 0x74;
            x1 = 0xD9 - d;
            y1 = 0x77 - d;
            sd[D_801403D0_bufIdx].x0 = d + 0xE0;
            sd[D_801403D0_bufIdx].y0 = d + 0x56;
            se[D_801403D0_bufIdx].x0 = 0xE5 - v / 2;
            se[D_801403D0_bufIdx].y0 = 0x5B - v / 2;
        }

        sd[D_801403D0_bufIdx].v0 = se[D_801403D0_bufIdx].v0 = (u8)D_801384D8_charSelectOrder[cur] * 16;
        AddPrim(D_801403A4_curOt + 1, &sd[D_801403D0_bufIdx]);
        AddPrim(D_801403A4_curOt + 1, &se[D_801403D0_bufIdx]);
        AddPrim(D_801403A4_curOt + 1, &mf[D_801403D0_bufIdx]);

        for (i = 0; i < 5; i++) {
            if (i < 4) {
                yo = i * 18;
            } else {
                yo = 0x44;
            }

            sg[D_801403D0_bufIdx][i].y0 = y0 + yo;
            sg[D_801403D0_bufIdx][i].x0 = x0;
            sh[D_801403D0_bufIdx][i].x0 = x1;
            sh[D_801403D0_bufIdx][i].y0 = y1 + yo;
            sh[D_801403D0_bufIdx][i].u0 = sg[D_801403D0_bufIdx][i].u0 = (D_801384D8_charSelectOrder[cur] / 3) * 0x60;
            sh[D_801403D0_bufIdx][i].v0 = sg[D_801403D0_bufIdx][i].v0 = (D_801384D8_charSelectOrder[cur] % 3) * 60 + i * 12;
            AddPrim(D_801403A4_curOt + 1, &sg[D_801403D0_bufIdx][i]);
            AddPrim(D_801403A4_curOt + 1, &sh[D_801403D0_bufIdx][i]);
        }

        AddPrim(D_801403A4_curOt + 1, &mm[D_801403D0_bufIdx]);

        if (++anim >= 0x30) {
            anim = 0;
        }

        a = anim / 24;
        p0 = D_801384E4_charSelectPoseKeys[a & 1];
        p1 = D_801384E4_charSelectPoseKeys[(a + 1) & 1];
        f = anim - a * 24;

        for (i = 0; i < 11; i++) {
            pose[i].vx = p0[i].vx + ((p1[i].vx - p0[i].vx) * f) / 24;
            pose[i].vy = p0[i].vy + ((p1[i].vy - p0[i].vy) * f) / 24;
            pose[i].vz = p0[i].vz + ((p1[i].vz - p0[i].vz) * f) / 24;
        }

        for (i = 0; i < 5; i++) {
            j = 8;

            if (timer != 0) {
                j = 0x208 - (timer << 3);
            }

            if (D_801384D8_charSelectOrder[cur] == i) {
                rnd[i] += j + (j >> 2);
            } else {
                rnd[i] += 10;
            }
        }

        if (scroll >= 0) {
            h2 = D_801384B4_menuScrollCurve[scroll];
        } else {
            h2 = -D_801384B4_menuScrollCurve[-scroll];
        }

        idx = -1;

        for (i = j = 0; i < 5; i++) {
            // vb is never read; the assignment orders the add's operands, needed for the byte match
            tt = (i << 7) + (vb = h2 - 0xBC);
            t = tt;
            x = tt + 0x78;
            if (x >= 0) {
                ya[j] = tt;

                if ((s16)tt < 0) {
                    t = 0;
                }

                if (x >= 0x100) {
                    x = 0x100;
                }

                ya[j] = tt - t;
                SetDefDrawEnv(&env, 0x18, ((D_801403D0_bufIdx ^ 1) << 8) + t, 0xA0, x - t);
                env.isbg = 0;
                SetDrawEnv(&pb[D_801403D0_bufIdx][j], &env);
                {
                    PolyG4 *pg = &pc[D_801403D0_bufIdx][j];
                    pg->len[3] = 8;
                    pg->xy1 = 0xFF;
                    pg->rgbc0 = 0x38E08040;
                    pg->rgb1 = 0xF0B4A0;
                    pg->rgb2 = 0xF0B4A0;
                    pg->rgb3 = 0xFFF8C0;
                    pg->xy0 = 0;
                    pg->xy2 = 0x780000;
                    pg->xy3 = 0x7800A0;
                }

                j++;
                if (j >= 3) {
                    break;
                }
            } else {
                idx = i;
            }
        }

        D_80142C08_viewMatrix.t[0] = 0;
        D_80144E40_modelViewTrans.t[0] = 0;
        D_80142C08_viewMatrix.t[1] = 0x2C;
        D_80144E40_modelViewTrans.t[1] = 0xB0;
        D_80142C08_viewMatrix.t[2] = 0x190;
        D_80144E40_modelViewTrans.t[2] = 0x640;
        Ski_ResetModelPrims_80117240();
        base = cur + idx;
        m = D_801384D8_charSelectOrder[(base + 4) % 5];
        D_8014039E_geomScreen[0] = 0x1A0;
        rot.vy = rnd[m];
        rot.vx = 0x80;
        RotMatrix(&rot, &D_80142C08_viewMatrix);
        ScaleMatrix(&D_80142C08_viewMatrix, &scale);
        SetGeomScreen(D_8014039E_geomScreen[0]);
        SetGeomOffset(0x50, ya[0] + 0x3C);
        w = D_80144E98_modelOts[m][D_801403D0_bufIdx];
        ClearOTag(w, 0x40);
        Ski_DrawModel_8010F374(m, 0, 0, 0, 0, pose, w);
        AddPrims(D_801403A4_curOt + 0x41C, w, w + 0x3F);
        AddPrim(D_801403A4_curOt + 0x41C, &pc[D_801403D0_bufIdx][0]);
        AddPrim(D_801403A4_curOt + 0x41C, &pb[D_801403D0_bufIdx][0]);
        base2 = D_801384D8_charSelectOrder[(base + 5) % 5];
        rot.vy = rnd[base2];
        rot.vx = 0x80 - (D_80140408_rightStickY + D_8014040A_rightStickYP2) * 2;
        RotMatrix(&rot, &D_80142C08_viewMatrix);
        ScaleMatrix(&D_80142C08_viewMatrix, &scale);
        SetGeomScreen(D_8014039E_geomScreen[0]);
        SetGeomOffset(0x50, ya[1] + 0x3C);
        w = D_80144E98_modelOts[base2][D_801403D0_bufIdx];
        ClearOTag(w, 0x40);
        Ski_DrawModel_8010F374(base2, 0, 0, 0, 0, pose, w);
        AddPrims(D_801403A4_curOt + 0x41B, w, w + 0x3F);
        AddPrim(D_801403A4_curOt + 0x41B, &pc[D_801403D0_bufIdx][1]);
        AddPrim(D_801403A4_curOt + 0x41B, &pb[D_801403D0_bufIdx][1]);
        pad = D_801384D8_charSelectOrder[(base + 6) % 5];
        rot.vy = rnd[pad];
        rot.vx = 0x80;
        RotMatrix(&rot, &D_80142C08_viewMatrix);
        ScaleMatrix(&D_80142C08_viewMatrix, &scale);
        SetGeomScreen(D_8014039E_geomScreen[0]);
        SetGeomOffset(0x50, ya[2] + 0x3C);
        w = D_80144E98_modelOts[pad][D_801403D0_bufIdx];
        ClearOTag(w, 0x40);
        Ski_DrawModel_8010F374(pad, 0, 0, 0, 0, pose, w);
        AddPrims(D_801403A4_curOt + 0x41A, w, w + 0x3F);
        AddPrim(D_801403A4_curOt + 0x41A, &pc[D_801403D0_bufIdx][2]);
        AddPrim(D_801403A4_curOt + 0x41A, &pb[D_801403D0_bufIdx][2]);
        SetDrawEnv(&pa[D_801403D0_bufIdx], &D_80179C80_drawEnvs[D_801403D0_bufIdx]);
        AddPrim(D_801403A4_curOt + 0x41D, &pa[D_801403D0_bufIdx]);
        D_8014040E_propTextCount = 0;
        D_801403D8_textGlyphCount = 0;

        if (players & 4) {
            Ski_DrawPropText_8010147C(0xC, 0x10, D_801402AC_player1Str, 2);
        }

        if (players & 8) {
            Ski_DrawPropText_8010147C(0xC, 0x10, D_801402B4_player2Str, 2);
        }

        AddPrim(D_801403A4_curOt + 0x43E, &D_8015F228_textDrawModes[D_801403D0_bufIdx]);
        pad = 0;

        if (players & 1) {
            pad = D_80140450_pad1Pressed;
        }

        if (players & 2) {
            pad |= D_80140454_pad2Pressed;
        }

        if (timer == 0) {
            if (pad & 0x860) {
                timer = 1;
                Ski_PlaySE_8011F2E0(0);
            }

            if (pad & 0x1000) {
                if (--cur < 0) {
                    cur = 4;
                }

                scroll = -0x10;
                Ski_PlaySE_8011F2E0(1);
            }

            if (pad & 0x4000) {
                if (++cur >= 5) {
                    cur = 0;
                }

                scroll = 0x10;
                Ski_PlaySE_8011F2E0(1);
            }
        } else if (++timer >= 0x33) {
            break;
        }

        if (scroll != 0) {
            if (scroll >= 0) {
                if (--scroll < 0) {
                    scroll = 0;
                }
            } else {
                if (++scroll >= 0) {
                    scroll = 0;
                }
            }
        }
    }

    Ski_StartFrame_8011FADC(0);
    DrawSync(0);
    return cur >= 0 ? D_801384D8_charSelectOrder[cur] : -1;
}
