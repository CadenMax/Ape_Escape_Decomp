#include "ctx.h"
#include "skiracer.h"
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
    u8 pad0[8];
    s16 x;
    s16 y;
    u8 u;
    u8 v;
    s16 clut;
} Glyph;

typedef struct {
    s16 tp;
    u8 u;
    u8 pad3;
    u8 v;
    u8 pad5;
    u16 h;
} Pic;

typedef struct {
    Spr a[2];
    Tile b[2];
    Mode c[2];
    Spr d[2][7];
    Spr e[2][7];
    Mode f[2];
    Spr g[2][3];
    Tile h[2][3];
    Mode m[2][3];
    Spr n[2][2];
    s16 ya[4];
    s16 yb[4];
} Work;

extern s32 D_801403FC_terrainPrimBufs;
extern s32 *D_80140354_hubMenuPack;
extern u16 D_801403F8_raceFlags;
extern s16 D_80140380_player1Char;
extern s16 D_801403A0_player2Char;
extern s32 D_80140394_padHeld;
extern s16 D_80140430_bgmVolume;
extern u8 *D_801403A4_curOt;
extern s16 D_801403D0_bufIdx;
extern s16 D_8014040E_propTextCount;
extern s16 D_801403D8_textGlyphCount;
extern s16 D_80140366_textClut;
extern s16 D_8014043A_course;
extern s32 D_80140434_padPressed;
extern s32 D_80140450_pad1Pressed;
extern s16 D_80140364_activePad;

extern s16 D_801385AC_hubMenuLabelRows[];
extern u16 D_8013863C_charNameU[];
extern SkiRacer D_80141E30_racers[];
extern u16 D_801384B4_menuScrollCurve[];
extern Pic D_801385DC_hubMenuPics[];
extern s16 D_80179D58_gridOrder[];
extern u8 *D_80139948_gridLabels[];
extern u8 *D_8013995C_courseNames[];
extern u8 D_801402BC_vsStr[];
extern Glyph D_80140D30_textGlyphs[][0x80];
extern u8 D_8015F228_textDrawModes[][12];
extern s16 D_80138594_hubMenuSE[];
extern s16 D_801385C4_hubMenuActions[];
extern s16 D_801404DE_hasReplay __attribute__((section(".data")));

extern void Ski_Free_8011F0D4(s32);
extern void Ski_Fatal_8011F598(void);
extern s32 Ski_Decompress_8011E748(s32 *, s32);
extern void Ski_LoadTim_8011EC00(s32, s32, s32, s32, s32);
extern void DrawSync(s32);
extern void Ski_Free_8011F244(s32);
extern void SetSprt(Spr *);
extern void SetSemiTrans(void *, s32);
extern void SetShadeTex(Spr *, s32);
extern void SetTile(Tile *);
extern void SetDrawMode(Mode *, s32, s32, s32, s32);
extern void Ski_InitMenuBackground_80104C60(s32);
extern void SetDispMask(s32);
extern void Ski_ResetOTs_80123760(void);
extern void Ski_StopAllSE_8011F424(void);
extern void VSync(s32);
extern void Ski_StartLoopSE_80112354(void);
extern void Ski_PlayBGM_8011E9FC(s32);
extern void Ski_UpdatePads_8011F930(void);
extern void Ski_StartFrame_8011FADC(s32);
extern void Ski_DrawMenuBackground_80105118(void);
extern void AddPrim(u8 *, void *);
extern void Ski_PlaySE_8011F2E0(s32);

static inline void text(s16 x, s16 y, u8 *str, s16 clut) {
    u8 c;
    s16 x0;
    u8 *t;
    Glyph *g;

    x0 = x;
    t = D_801403A4_curOt + 0x10F8;

    for (;;) {
        c = *str++;
        if (c == 0) {
            return;
        }

        if (c < 0x20) {
            if (c == 0xA) {
                x = x0;
                y += 8;
            }

            if (c >= 0x10) {
                clut = D_80140366_textClut + c - 0x10;
            }
        } else {
            if (c != 0x20) {
                c -= 0x20;

                if (D_801403D8_textGlyphCount >= 0x80) {
                    return;
                }

                g = &D_80140D30_textGlyphs[D_801403D0_bufIdx][D_801403D8_textGlyphCount++];
                g->u = (c & 0xF) << 3;
                g->clut = clut;
                g->x = x;
                g->y = y;
                g->v = (c & 0x70) >> 1;
                AddPrim(t, g);
            }

            x += 8;
        }
    }
}

static inline void setspr(Spr *s, s16 x, s16 y, s16 w, s16 h, s16 u, s16 v, s16 clut) {
    SetSprt(s);
    SetSemiTrans(s, 0);
    SetShadeTex(s, 1);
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

// Returns D_801385C4_hubMenuActions[ofs + cur]: 1P rows 0,1,2,3,4,5,-1 and Match Race rows 0,1,6,5,-1 (ofs 7); the replay row (index 4) is skipped while D_801404DE_hasReplay is 0.
s16 Ski_HubMenu_801085E4(u16 sel, s16 mode) {
    Spr sa[2];
    Tile tb[2];
    Mode mc[2];
    Spr sd[2][7];
    Spr se[2][7];
    Mode mf[2];
    Spr sg[2][3];
    Tile th[2][3];
    Mode mm[2][3];
    Spr sn[2][2];
    s16 ya[4];
    s16 yb[4];
    s16 scroll;
    s16 cur;
    u16 count;
    u16 ofs;
    s16 timer;
    s16 j;
    s16 k;
    s16 n;
    s16 idx;
    s16 i;
    s16 d;
    s16 v;
    s32 h2;
    s32 vb;
    s16 clut;
    s32 id;
    s16 t;
    s32 tt;
    s16 dir;
    s32 base;
    s16 y;
    s32 h;
    s32 *p;
    Spr *s;
    Spr *s2;
    Tile *tl;
    Pic *e;
    u16 u0;
    s16 x;
    s16 ww;
    u16 *tab;

    if (mode == 0) {
        count = 7;
        ofs = 0;
    } else {
        count = 5;
        ofs = 7;
    }

    if (D_801403FC_terrainPrimBufs != 0) {
        Ski_Free_8011F0D4(D_801403FC_terrainPrimBufs);
        D_801403FC_terrainPrimBufs = 0;
    }

    for (i = (*D_80140354_hubMenuPack >> 2) - 2; i >= 0; i--) {
        p = (s32 *)((u8 *)D_80140354_hubMenuPack + D_80140354_hubMenuPack[i]);
        if (*p > 0x5480) {
            Ski_Fatal_8011F598();
        }

        p = (s32 *)Ski_Decompress_8011E748(p, 0);
        Ski_LoadTim_8011EC00((s32)p, -1, -1, -1, -1);
        DrawSync(0);
        Ski_Free_8011F244((s32)p);
    }

    cur = sel;

    for (i = 0; i < 2; i++) {
        setspr(&sa[i], 0xCE, 0x10, 0x68, 0x30, 0, 0xD0, 0x7918);
        SetTile(&tb[i]);
        SetSemiTrans(&tb[i], 1);
        tb[i].x = 0xD4;
        tb[i].y = 0x16;
        tb[i].w = 0x68;
        tb[i].h = 0x30;
        (&tb[i])->g = 0x40;
        (&tb[i])->r = 0;
        (&tb[i])->b = 0x20;
        SetDrawMode(&mc[i], 0, 0, 0x8A, 0);

        for (j = 0; j < count; j++) {
            setspr(&sd[i][j], 0, 0, 0x60, 0xC, 0, D_801385AC_hubMenuLabelRows[ofs + j] * 12, 0x78D8);
            se[i][j] = sd[i][j];
            SetSemiTrans(&se[i][j], 1);
            se[i][j].clut = 0x78DC;
        }

        SetDrawMode(&mf[i], 0, 0, 0x4B, 0);

        for (j = 0; j < 3; j++) {
            setspr(&sg[i][j], 0, 0, 0, 0, 0, 0, 0x78DD);
            SetTile(&th[i][j]);
            SetSemiTrans(&th[i][j], 0);
            (&th[i][j])->r = 0;
            (&th[i][j])->g = 0;
            (&th[i][j])->b = 0x20;
        }

        if (!(D_801403F8_raceFlags & 0x400)) {
            // id is not read after this; the (id = id2) copy decides the register
            // allocation; needed for the byte match
            {
                s32 id2 = D_80141E30_racers[D_80140380_player1Char].character;
                t = id2 * 2;
                setspr(&sn[0][i], D_8013863C_charNameU[t + 1] + 0xD0, 0xDC, D_8013863C_charNameU[t + 2] - D_8013863C_charNameU[t], 0x14, D_8013863C_charNameU[t], 0x20, (id = id2) + 0x7C58);
            }
        } else {
            id = D_80140380_player1Char;
            t = id * 2;
            setspr(&sn[0][i], D_8013863C_charNameU[t + 1] + 0xD4, 0xC8, D_8013863C_charNameU[t + 2] - D_8013863C_charNameU[t], 0x14, D_8013863C_charNameU[t], 0x20, id + 0x7C58);
            {
                s32 id2 = D_801403A0_player2Char;
                t = id2 * 2;
                setspr(&sn[1][i], D_8013863C_charNameU[t + 1] + 0x104, 0xD0, D_8013863C_charNameU[t + 2] - D_8013863C_charNameU[t], 0x14, D_8013863C_charNameU[t], 0x20, id2 + 0x7C58);
            }
        }
    }

    Ski_InitMenuBackground_80104C60(1);
    scroll = 0;
    timer = 0;
    SetDispMask(1);
    Ski_ResetOTs_80123760();
    D_80140394_padHeld = -1;
    n = count;

    for (;;) {
        if (D_80140430_bgmVolume == 0) {
            Ski_StopAllSE_8011F424();
            VSync(0);
            Ski_StartLoopSE_80112354();
            Ski_PlayBGM_8011E9FC(1);
        }

        i = 0x16;
        Ski_UpdatePads_8011F930();
        Ski_StartFrame_8011FADC(1);
        Ski_DrawMenuBackground_80105118();
        AddPrim(D_801403A4_curOt + 4, &sa[D_801403D0_bufIdx]);
        AddPrim(D_801403A4_curOt + 4, &tb[D_801403D0_bufIdx]);
        AddPrim(D_801403A4_curOt + 4, &mc[D_801403D0_bufIdx]);

        if (mode == 0) {
            i = 0x11;
        }

        for (j = 0; j < n; j++) {
            y = j * i;
            d = 0;

            if (j == cur) {
                v = abs(scroll) - 8;
                if (v > 0) {
                    d = v / 3;
                }

                clut = 0x78DA;
            } else {
                clut = 0x78D8;
            }

            if (ofs + j == 4 && D_801404DE_hasReplay == 0) {
                clut++;
            }

            sd[D_801403D0_bufIdx][j].x = d + 0xD0;
            sd[D_801403D0_bufIdx][j].y = d + (s16)(y + 0x54);
            se[D_801403D0_bufIdx][j].x = 0xD3 - d;
            se[D_801403D0_bufIdx][j].y = (s16)(y + 0x57) - d;
            sd[D_801403D0_bufIdx][j].clut = clut;
            AddPrim(D_801403A4_curOt + 4, &sd[D_801403D0_bufIdx][j]);
            AddPrim(D_801403A4_curOt + 4, &se[D_801403D0_bufIdx][j]);
        }

        AddPrim(D_801403A4_curOt + 4, &mf[D_801403D0_bufIdx]);

        if (scroll >= 0) {
            h2 = D_801384B4_menuScrollCurve[scroll];
        } else {
            h2 = -D_801384B4_menuScrollCurve[-scroll];
        }

        idx = -1;

        for (i = j = 0, vb = h2 - 0xBC; i < 5; i++) {
            tt = (i << 7) + vb;
            t = tt;
            x = tt + 0x78;
            if (x >= 0) {
                yb[j] = ya[j] = tt;

                if ((s16)tt < 0) {
                    t = 0;
                }

                if (x >= 0x100) {
                    x = 0x100;
                }

                ya[j] -= t;
                j++;
                if (j >= 3) {
                    break;
                }
            } else {
                idx = i;
            }
        }

        base = cur + idx + n;
        s = &sg[D_801403D0_bufIdx][0];
        tl = &th[D_801403D0_bufIdx][0];
        s->x = 0x18;
        tl->x = 0x18;
        tl->y = yb[0];
        s->y = yb[0] + 4;
        s->w = 0xA0;
        tl->w = 0xA0;
        e = &D_801385DC_hubMenuPics[ofs + (base - 1) % n];
        s->h = e->h;
        tl->h = 0x70;
        s->u = e->u;
        s->v = e->v;
        SetDrawMode(&mm[D_801403D0_bufIdx][0], 0, 0, e->tp + 0xA, 0);
        AddPrim(D_801403A4_curOt + 0x10F8, s);
        AddPrim(D_801403A4_curOt + 0x10F8, tl);
        AddPrim(D_801403A4_curOt + 0x10F8, &mm[D_801403D0_bufIdx][0]);
    
        s = &sg[D_801403D0_bufIdx][1];
        tl = &th[D_801403D0_bufIdx][1];
        s->x = 0x18;
        tl->x = 0x18;
        tl->y = yb[1];
        s->y = yb[1] + 4;
        s->w = 0xA0;
        tl->w = 0xA0;
        e = &D_801385DC_hubMenuPics[ofs + base % n];
        s->h = e->h;
        tl->h = 0x70;
        s->u = e->u;
        s->v = e->v;
        SetDrawMode(&mm[D_801403D0_bufIdx][1], 0, 0, e->tp + 0xA, 0);
        AddPrim(D_801403A4_curOt + 0x10F8, s);
        AddPrim(D_801403A4_curOt + 0x10F8, tl);
        AddPrim(D_801403A4_curOt + 0x10F8, &mm[D_801403D0_bufIdx][1]);
    
        s = &sg[D_801403D0_bufIdx][2];
        tl = &th[D_801403D0_bufIdx][2];
        s->x = 0x18;
        tl->x = 0x18;
        tl->y = yb[2];
        s->y = yb[2] + 4;
        s->w = 0xA0;
        tl->w = 0xA0;
        e = &D_801385DC_hubMenuPics[ofs + (base + 1) % n];
        s->h = e->h;
        tl->h = 0x70;
        s->u = e->u;
        s->v = e->v;
        SetDrawMode(&mm[D_801403D0_bufIdx][2], 0, 0, e->tp + 0xA, 0);
        AddPrim(D_801403A4_curOt + 0x10F8, s);
        AddPrim(D_801403A4_curOt + 0x10F8, tl);
        AddPrim(D_801403A4_curOt + 0x10F8, &mm[D_801403D0_bufIdx][2]);
    
        D_8014040E_propTextCount = 0;
        D_801403D8_textGlyphCount = 0;

        if (mode == 0) {
            for (i = 0; i < 5; i++) {
                if (D_80179D58_gridOrder[i] == D_80140380_player1Char) {
                    break;
                }
            }

            AddPrim(D_801403A4_curOt + 0x10F8, &sn[0][D_801403D0_bufIdx]);
            text(0xEC, 0xE8, D_80139948_gridLabels[i], D_80140366_textClut + 3);
            text(0xEC, 0xDC, D_8013995C_courseNames[D_8014043A_course], D_80140366_textClut + 5);
        } else {
            AddPrim(D_801403A4_curOt + 0x10F8, &sn[0][D_801403D0_bufIdx]);
            AddPrim(D_801403A4_curOt + 0x10F8, &sn[1][D_801403D0_bufIdx]);
            text(0xEE, 0xD6, D_801402BC_vsStr, D_80140366_textClut);
            text(0xD4, 0xEC, D_8013995C_courseNames[D_8014043A_course], D_80140366_textClut + 5);
        }

        AddPrim(D_801403A4_curOt + 0x10F8, D_8015F228_textDrawModes[D_801403D0_bufIdx]);

        if (timer == 0) {
            if (D_80140434_padPressed & 0x860) {
                if (D_80140450_pad1Pressed & 0x860) {
                    D_80140364_activePad = 0;
                } else {
                    D_80140364_activePad = 1;
                }

                timer = 1;
                Ski_PlaySE_8011F2E0(D_80138594_hubMenuSE[ofs + cur]);
            }

            dir = 0;

            if (D_80140434_padPressed & 0x1000) {
                cur--;
                if (cur < 0) {
                    cur = count - 1;
                }

                scroll = -0x10;
                Ski_PlaySE_8011F2E0(1);
                dir = -1;
            }

            if (D_80140434_padPressed & 0x4000) {
                cur++;
                if (cur >= n) {
                    cur = 0;
                }

                scroll = 0x10;
                Ski_PlaySE_8011F2E0(1);
                dir = 1;
            }

            if (ofs + cur == 4 && D_801404DE_hasReplay == 0) {
                cur += dir;
            }
        } else if (++timer >= 5) {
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

    if (cur >= 0) {
        return D_801385C4_hubMenuActions[ofs + cur];
    }

    return cur;
}
