#include "ctx.h"
extern int abs(int);

typedef struct {
    s32 tag;
    u8 r, g, b, code;
    s16 x, y;
    u8 u, v;
    s16 clut;
    s16 w, h;
} Spr;

typedef struct {
    s32 tag;
    u8 r, g, b, code;
    s16 x, y;
    s16 w, h;
} Tile;

typedef struct {
    s32 unk0;
    s32 unk4;
    s32 unk8;
} Mode;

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

typedef struct {
    s16 clip[4];
    s16 ofs[2];
    s16 tw[4];
    u16 tpage;
    u8 dtd;
    u8 dfe;
    u8 isbg;
    u8 r0, g0, b0;
    u8 pad[0x40];
} DrawEnv;

extern s32 D_800BCEC4_skyBuf;
extern s32 *D_800BCE44_charSelectPack;
extern s32 D_800BCE5C_padHeld;
extern u8 *D_800BCE6C_curOt;
extern s16 D_800BCE98_bufIdx;
extern s16 D_800BCE66_geomScreen[1];
extern s16 D_800BCED0_rightStickY;
extern s16 D_800BCED2_rightStickYP2;
extern s16 D_800BCED6_propTextCount;
extern s16 D_800BCEA0_textGlyphCount;
extern s32 D_800BCF18_pad1Pressed;
extern s32 D_800BCF1C_pad2Pressed;
extern s16 D_801384D8_charSelectOrder[];
extern SVECTOR D_801384E4_charSelectPoseKeys[2][11];
extern u16 D_801384B4_menuScrollCurve[];
extern MATRIX D_80142C08_viewMatrix;
extern MATRIX D_80144E40_modelViewTrans;
extern u8 D_80144E98_modelOts[][2][0x100];
extern DrawEnv D_80179C80_drawEnvs[];
extern u8 D_8015F228_textDrawModes[][12];
extern u8 D_801402AC_player1Str[];
extern u8 D_801402B4_player2Str[];

extern void Ski_PlayMenuBGM_8010A094(s16);
extern void Ski_Free_8011F0D4(s32);
extern void Ski_Fatal_8011F598(void);
extern s32 Ski_Decompress_8011E748(s32 *, s32);
extern void Ski_LoadTim_8011EC00(s32, s32, s32, s32, s32);
extern void func_801251F4(s32);
extern void Ski_Free_8011F244(s32);
extern s32 Ski_Rand_8011EF80(void);
extern void func_80128098(Spr *);
extern void func_80127FD8(void *, s32);
extern void func_80128008(Spr *, s32);
extern void func_801280B8(Tile *);
extern void func_80128148(Mode *, s32, s32, s32, s32);
extern s32 func_80127EF8(s32, s32, s32, s32);
extern void Ski_InitModels_8010F10C(void);
extern void Ski_InitMenuBackground_80104C60(s32);
extern void func_8012515C(s32);
extern void Ski_ResetOTs_80123760(void);
extern void Ski_UpdatePads_8011F930(void);
extern void Ski_StartFrame_8011FADC(s32);
extern void Ski_DrawMenuBackground_80105118(void);
extern void func_80127F58(u8 *, void *);
extern void func_80127DF8(DrawEnv *, s32, s32, s32, s32);
extern void func_80126040(void *, DrawEnv *);
extern void Ski_ResetModelPrims_80117240();
extern void func_80128CD8(SVECTOR *, MATRIX *);
extern void func_80128878(MATRIX *, VECTOR *);
extern void func_80128A28(s32);
extern void func_80128A08(s32, s32);
extern void func_80125618(u8 *, s32);
extern s16 Ski_DrawModel_8010F374(s16, s32, s32, s32, s32, SVECTOR *, u8 *);
extern void func_80127F98(u8 *, u8 *, u8 *);
extern void Ski_DrawPropText_8010147C(s32, s32, u8 *, s32);
extern void Ski_PlaySE_8011F2E0(s32);

static inline void setspr(Spr *s, s16 x, s16 y, s16 w, s16 h, s16 u, s16 v, s16 clut) {
    func_80128098(s);
    func_80127FD8(s, 0);
    func_80128008(s, 1);
    s->r = 0x80;
    s->g = 0x80;
    s->b = 0x80;
    s->x = x;
    s->y = y;
    s->w = w;
    s->h = h;
    s->u = u;
    s->v = v;
    s->clut = clut;
}

s16 Ski_CharacterSelect_80107170(s16 chr, u16 players) {
    s16 rnd[8];
    SVECTOR rot;
    Spr sa[2];
    Tile tb[2];
    Mode mc[2];
    Spr sd[2];
    Spr se[2];
    Mode mf[2];
    Spr sg[2][5];
    Spr sh[2][5];
    Mode mm[2];
    DrEnv pa[2];
    DrEnv pb[2][3];
    PolyG4 pc[2][3];
    s16 ya[4];
    SVECTOR pose[11];
    VECTOR scale;
    DrawEnv env;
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
    u8 *w;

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
    if (D_800BCEC4_skyBuf != 0) {
        Ski_Free_8011F0D4(D_800BCEC4_skyBuf);
        D_800BCEC4_skyBuf = 0;
    }
    for (i = (*D_800BCE44_charSelectPack >> 2) - 2; i >= 0; i--) {
        p = (s32 *)((u8 *)D_800BCE44_charSelectPack + D_800BCE44_charSelectPack[i]);
        if (*p > 0x5480) {
            Ski_Fatal_8011F598();
        }
        p = (s32 *)Ski_Decompress_8011E748(p, 0);
        Ski_LoadTim_8011EC00((s32)p, -1, -1, -1, -1);
        func_801251F4(0);
        Ski_Free_8011F244((s32)p);
    }
    for (i = 0; i < 5; i++) {
        rnd[i] = Ski_Rand_8011EF80() & 0xFFF;
    }
    for (i = 0; i < 2; i++) {
        setspr(&sa[i], 0xCE, 0x10, 0x68, 0x30, 0x60, 0x60, 0x7918);
        func_801280B8(&tb[i]);
        func_80127FD8(&tb[i], 1);
        tb[i].x = 0xD4;
        tb[i].y = 0x16;
        tb[i].w = 0x68;
        tb[i].h = 0x30;
        (&tb[i])->g = 0x40;
        (&tb[i])->r = 0;
        (&tb[i])->b = 0x20;
        func_80128148(&mc[i], 0, 0, (u16)func_80127EF8(1, 0, 0x280, 0), 0);
        setspr(&sd[i], 0, 0, 0x40, 0x10, 0, 0, 0x78D8);
        se[i] = sd[i];
        func_80127FD8(&se[i], 1);
        se[i].clut = 0x78DC;
        func_80128148(&mf[i], 0, 0, (u16)func_80127EF8(0, 2, 0x2C0, 0), 0);
        for (j = 0; j < 5; j++) {
            setspr(&sg[i][j], 0xD8, 0x78, 0x60, 0xC, 0, 0, 0x78D9);
            sh[i][j] = sg[i][j];
            func_80127FD8(&sh[i][j], 1);
            sh[i][j].clut = 0x78DC;
        }
        func_80128148(&mm[i], 0, 0, (u16)func_80127EF8(0, 2, 0x280, 0), 0);
    }
    Ski_InitModels_8010F10C();
    Ski_InitMenuBackground_80104C60(0);
    scroll = 0;
    timer = 0;
    func_8012515C(1);
    Ski_ResetOTs_80123760();
    anim = 0;
    rot.vx = rot.vy = rot.vz = 0;
    D_800BCE5C_padHeld = -1;
    for (;;) {
        scale.vx = scale.vy = scale.vz = 0x2000;
        Ski_UpdatePads_8011F930();
        Ski_StartFrame_8011FADC(1);
        Ski_DrawMenuBackground_80105118();
        func_80127F58(D_800BCE6C_curOt + 4, &sa[D_800BCE98_bufIdx]);
        func_80127F58(D_800BCE6C_curOt + 4, &tb[D_800BCE98_bufIdx]);
        func_80127F58(D_800BCE6C_curOt + 4, &mc[D_800BCE98_bufIdx]);
        v = abs(scroll) - 8;
        if (v <= 0) {
            x0 = 0xD6;
            y0 = 0x74;
            x1 = 0xD9;
            y1 = 0x77;
            sd[D_800BCE98_bufIdx].x = 0xE0;
            sd[D_800BCE98_bufIdx].y = 0x56;
            se[D_800BCE98_bufIdx].x = 0xE5;
            se[D_800BCE98_bufIdx].y = 0x5B;
        } else {
            d = v / 3;
            x0 = d + 0xD6;
            y0 = d + 0x74;
            x1 = 0xD9 - d;
            y1 = 0x77 - d;
            sd[D_800BCE98_bufIdx].x = d + 0xE0;
            sd[D_800BCE98_bufIdx].y = d + 0x56;
            se[D_800BCE98_bufIdx].x = 0xE5 - v / 2;
            se[D_800BCE98_bufIdx].y = 0x5B - v / 2;
        }
        sd[D_800BCE98_bufIdx].v = se[D_800BCE98_bufIdx].v = (u8)D_801384D8_charSelectOrder[cur] * 16;
        func_80127F58(D_800BCE6C_curOt + 4, &sd[D_800BCE98_bufIdx]);
        func_80127F58(D_800BCE6C_curOt + 4, &se[D_800BCE98_bufIdx]);
        func_80127F58(D_800BCE6C_curOt + 4, &mf[D_800BCE98_bufIdx]);
        for (i = 0; i < 5; i++) {
            if (i < 4) {
                yo = i * 18;
            } else {
                yo = 0x44;
            }
            sg[D_800BCE98_bufIdx][i].y = y0 + yo;
            sg[D_800BCE98_bufIdx][i].x = x0;
            sh[D_800BCE98_bufIdx][i].x = x1;
            sh[D_800BCE98_bufIdx][i].y = y1 + yo;
            sh[D_800BCE98_bufIdx][i].u = sg[D_800BCE98_bufIdx][i].u = (D_801384D8_charSelectOrder[cur] / 3) * 0x60;
            sh[D_800BCE98_bufIdx][i].v = sg[D_800BCE98_bufIdx][i].v = (D_801384D8_charSelectOrder[cur] % 3) * 60 + i * 12;
            func_80127F58(D_800BCE6C_curOt + 4, &sg[D_800BCE98_bufIdx][i]);
            func_80127F58(D_800BCE6C_curOt + 4, &sh[D_800BCE98_bufIdx][i]);
        }
        func_80127F58(D_800BCE6C_curOt + 4, &mm[D_800BCE98_bufIdx]);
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
                func_80127DF8(&env, 0x18, ((D_800BCE98_bufIdx ^ 1) << 8) + t, 0xA0, x - t);
                env.isbg = 0;
                func_80126040(&pb[D_800BCE98_bufIdx][j], &env);
                {
                    PolyG4 *pg = &pc[D_800BCE98_bufIdx][j];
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
                vb = 0;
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
        D_800BCE66_geomScreen[0] = 0x1A0;
        rot.vy = rnd[m];
        rot.vx = 0x80;
        func_80128CD8(&rot, &D_80142C08_viewMatrix);
        func_80128878(&D_80142C08_viewMatrix, &scale);
        func_80128A28(D_800BCE66_geomScreen[0]);
        func_80128A08(0x50, ya[0] + 0x3C);
        w = D_80144E98_modelOts[m][D_800BCE98_bufIdx];
        func_80125618(w, 0x40);
        Ski_DrawModel_8010F374(m, 0, 0, 0, 0, pose, w);
        func_80127F98(D_800BCE6C_curOt + 0x1070, w, w + 0xFC);
        func_80127F58(D_800BCE6C_curOt + 0x1070, &pc[D_800BCE98_bufIdx][0]);
        func_80127F58(D_800BCE6C_curOt + 0x1070, &pb[D_800BCE98_bufIdx][0]);
        base2 = D_801384D8_charSelectOrder[(base + 5) % 5];
        rot.vy = rnd[base2];
        rot.vx = 0x80 - (D_800BCED0_rightStickY + D_800BCED2_rightStickYP2) * 2;
        func_80128CD8(&rot, &D_80142C08_viewMatrix);
        func_80128878(&D_80142C08_viewMatrix, &scale);
        func_80128A28(D_800BCE66_geomScreen[0]);
        func_80128A08(0x50, ya[1] + 0x3C);
        w = D_80144E98_modelOts[base2][D_800BCE98_bufIdx];
        func_80125618(w, 0x40);
        Ski_DrawModel_8010F374(base2, 0, 0, 0, 0, pose, w);
        func_80127F98(D_800BCE6C_curOt + 0x106C, w, w + 0xFC);
        func_80127F58(D_800BCE6C_curOt + 0x106C, &pc[D_800BCE98_bufIdx][1]);
        func_80127F58(D_800BCE6C_curOt + 0x106C, &pb[D_800BCE98_bufIdx][1]);
        pad = D_801384D8_charSelectOrder[(base + 6) % 5];
        rot.vy = rnd[pad];
        rot.vx = 0x80;
        func_80128CD8(&rot, &D_80142C08_viewMatrix);
        func_80128878(&D_80142C08_viewMatrix, &scale);
        func_80128A28(D_800BCE66_geomScreen[0]);
        func_80128A08(0x50, ya[2] + 0x3C);
        w = D_80144E98_modelOts[pad][D_800BCE98_bufIdx];
        func_80125618(w, 0x40);
        Ski_DrawModel_8010F374(pad, 0, 0, 0, 0, pose, w);
        func_80127F98(D_800BCE6C_curOt + 0x1068, w, w + 0xFC);
        func_80127F58(D_800BCE6C_curOt + 0x1068, &pc[D_800BCE98_bufIdx][2]);
        func_80127F58(D_800BCE6C_curOt + 0x1068, &pb[D_800BCE98_bufIdx][2]);
        func_80126040(&pa[D_800BCE98_bufIdx], &D_80179C80_drawEnvs[D_800BCE98_bufIdx]);
        func_80127F58(D_800BCE6C_curOt + 0x1074, &pa[D_800BCE98_bufIdx]);
        D_800BCED6_propTextCount = 0;
        D_800BCEA0_textGlyphCount = 0;
        if (players & 4) {
            Ski_DrawPropText_8010147C(0xC, 0x10, D_801402AC_player1Str, 2);
        }
        if (players & 8) {
            Ski_DrawPropText_8010147C(0xC, 0x10, D_801402B4_player2Str, 2);
        }
        func_80127F58(D_800BCE6C_curOt + 0x10F8, D_8015F228_textDrawModes[D_800BCE98_bufIdx]);
        pad = 0;
        if (players & 1) {
            pad = D_800BCF18_pad1Pressed;
        }
        if (players & 2) {
            pad |= D_800BCF1C_pad2Pressed;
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
    func_801251F4(0);
    return cur >= 0 ? D_801384D8_charSelectOrder[cur] : -1;
}
