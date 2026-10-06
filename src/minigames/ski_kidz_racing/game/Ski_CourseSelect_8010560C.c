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
    u8 u, v;
    s16 clut;
} Spr8;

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

extern s32 D_801403FC_skyBuf;
extern s32 D_80140440_courseData;
extern s32 *D_8014038C_courseSelectPack;
extern s32 D_80140394_padHeld;
extern u8 *D_801403A4_curOt;
extern s16 D_801403D0_bufIdx;
extern s16 D_801403E6_timTpage;
extern s16 D_801403D4_timClut;
extern s16 D_80140408_rightStickY;
extern s16 D_8014040A_rightStickYP2;
extern s16 D_8014040E_propTextCount;
extern s16 D_801403D8_textGlyphCount;
extern u16 D_80140366_textClut;
extern s32 D_80140434_padPressed;
extern s16 D_8014043A_course;
extern u16 D_801384B4_menuScrollCurve[];
extern s16 D_801404D0_courseRanks[];
extern MATRIX D_80142C08_viewMatrix;
extern DrawEnv D_80179C80_drawEnvs[];
extern u8 D_8015F228_textDrawModes[][12];
extern Spr8 D_80140D30_textGlyphs[][0x80];
extern u8 D_80139904_recordTimeStr[];
extern u8 D_80139914_fastestLapStr[];
// A second lap-time slot, meaning not settled: the course select prints it under FASTEST LAP (another CLUT) when
// it beats fastestLapTimes; Ski_UpdateRacer_80112690 (still asm) stores a better lap here when the racer's flags & 0x200 and
// may then show the "REFERENCE RECORD" banner D_801398F0_strReferenceRecord. Probably a reference-run lap record.
extern u8 D_80179C18_record2Times[][4];
extern u8 D_80179C38_recordTimes[][4];
extern u8 D_80179D68_fastestLapTimes[][4];

extern void Ski_PlayMenuBGM_8010A094();
extern void Ski_Free_8011F0D4(s32);
extern void Ski_FreeIfSet_8011F198(s32);
extern void Ski_Fatal_8011F598();
extern s32 Ski_Decompress_8011E748(s32 *, s32);
extern void Ski_LoadTim_8011EC00(s32, s32, s32, s32, s32);
extern s32 Ski_Alloc_8011F054(s32);
extern void func_801251F4(s32);
extern void Ski_Free_8011F244(s32);
extern void func_80128098(Spr *);
extern void func_80127FD8(void *, s32);
extern void func_80128008(Spr *, s32);
extern void func_801280B8(Tile *);
extern void func_80128148(Mode *, s32, s32, s32, s32);
extern s32 func_80127EF8(s32, s32, s32, s32);
extern void Ski_InitMenuBackground_80104C60(s32);
extern void func_8012C4F8(s32);
extern void func_8012515C(s32);
extern void Ski_ResetOTs_80123760(void);
extern void Ski_UpdatePads_8011F930(void);
extern void Ski_StartFrame_8011FADC(s32);
extern void Ski_DrawMenuBackground_80105118(void);
extern void func_80127F58(u8 *, void *);
extern void func_80127DF8(DrawEnv *, s32, s32, s32, s32);
extern void func_80126040(void *, DrawEnv *);
extern void func_80128CD8(SVECTOR *, MATRIX *);
extern void func_801289B8(MATRIX *);
extern void func_801289E8(MATRIX *);
extern void func_80128A28(s32);
extern void func_80128A08(s32, s32);
extern void func_80125618(u8 *, s32);
extern s32 Ski_DrawCoursePreview_801051E8(u8 *, s32 *, s32, s32, s32);
extern void func_80127F98(u8 *, u8 *, u8 *);
extern u8 *Ski_FormatTime_8010198C(u8 *);
extern s16 Ski_CompareTime_8011ED9C(u8 *, u8 *);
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

static inline void drawicon(Spr *s, s16 x, s16 y, s16 m) {
    s16 k = D_801404D0_courseRanks[m] & 7;
    if (k < 3) {
        setspr(s, x, y, 0x28, 0x20, k * 0x28 + 0x80, 0xC0, k + 0x78E0);
        func_80127F58(D_801403A4_curOt + 0x10F8, s);
    }
}

static inline void puttext(s16 x, s16 y, u8 *s, u16 clut) {
    s16 x0 = x;
    u8 *ot = D_801403A4_curOt + 0x10F8;
    s16 t;
    s16 n;
    Spr8 *p;

    for (;;) {
        u8 c = *s++;
        if (c == 0) {
            break;
        }
        if (c < 0x20) {
            if (c == '\n') {
                x = x0;
                y += 8;
            }
            if (c >= 0x10) {
                clut = D_80140366_textClut + c - 0x10;
            }
            continue;
        }
        if (c != ' ') {
            n = D_801403D8_textGlyphCount;
            t = c - 0x20;
            if (n >= 0x80) {
                break;
            }
            D_801403D8_textGlyphCount++;
            p = &D_80140D30_textGlyphs[D_801403D0_bufIdx][n];
            p->u = (t & 0xF) * 8;
            p->clut = clut;
            p->x = x;
            p->y = y;
            p->v = (t & 0x70) >> 1;
            func_80127F58(ot, p);
        }
        x += 8;
    }
}

s16 Ski_CourseSelect_8010560C(u16 flags) {
    s16 ma[4];
    s16 mb[4];
    Spr sa[2];
    Tile tb[2];
    Mode mc[2];
    Spr sd[2];
    Spr se[2];
    Spr sf[2];
    Spr sg[2];
    Spr sh[2];
    Spr si[2];
    Spr sj[2];
    Spr sk[2];
    Mode mm[2];
    Spr sl[3][2];
    Mode mn[2];
    SVECTOR rot;
    DrEnv pa[2];
    DrEnv pb[2][3];
    PolyG4 pc[2][3];
    s16 ya[4];
    s16 yb[4];
    u8 wb[2][3][0x400];
    DrawEnv env;
    s16 cur;
    s16 scroll;
    s16 timer;
    s16 i;
    s16 j;
    s16 v;
    s16 d;
    s16 x;
    s16 idx;
    s16 m;
    s16 t;
    s32 tt;
    s32 h2;
    s32 vb;
    s32 buf0;
    s32 buf;
    s32 *model;
    s32 r;
    s32 *p;
    u8 *w;
    PolyG4 *pg;

    cur = D_8014043A_course;
    Ski_PlayMenuBGM_8010A094();
    if (D_801403FC_skyBuf != 0) {
        Ski_Free_8011F0D4(D_801403FC_skyBuf);
        D_801403FC_skyBuf = 0;
    }
    if (D_80140440_courseData != 0) {
        Ski_FreeIfSet_8011F198(D_80140440_courseData);
        D_80140440_courseData = 0;
    }
    for (i = (*D_8014038C_courseSelectPack >> 2) - 2; i > 0; i--) {
        p = (s32 *)((u8 *)D_8014038C_courseSelectPack + D_8014038C_courseSelectPack[i]);
        if (*p > 0x5480) {
            Ski_Fatal_8011F598();
        }
        p = (s32 *)Ski_Decompress_8011E748(p, 0);
        Ski_LoadTim_8011EC00((s32)p, -1, -1, -1, -1);
        if (i - 1 < 3) {
            ma[i - 1] = D_801403E6_timTpage;
            mb[i - 1] = D_801403D4_timClut;
        }
        func_801251F4(0);
        Ski_Free_8011F244((s32)p);
    }
    model = (s32 *)Ski_Decompress_8011E748((s32 *)((u8 *)D_8014038C_courseSelectPack + *D_8014038C_courseSelectPack), 0);
    buf0 = Ski_Alloc_8011F054(0x9C04);
    if (buf0 == 0) {
        Ski_Fatal_8011F598();
    }
    if (cur < 0) {
        cur = 0;
    }
    if (cur >= 3) {
        cur = 2;
    }
    for (i = 0; i < 2; i++) {
        setspr(&sa[i], 0xCE, 0x10, 0x68, 0x30, 0x60, 0x90, 0x7958);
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
        setspr(&sd[i], 0xCC, 0x50, 0x42, 0xC, 0, 0xB8, 0x78D9);
        se[i] = sd[i];
        func_80127FD8(&se[i], 1);
        se[i].clut = 0x78DC;
        setspr(&sf[i], 0xCC, 0x50, 0x2A, 0xC, 0x42, 0xB8, 0x78D9);
        sg[i] = sf[i];
        func_80127FD8(&sg[i], 1);
        sg[i].clut = 0x78DC;
        setspr(&sh[i], 0xCC, 0x50, 0x2A, 0xC, 0x70, 0xB8, 0x78D9);
        si[i] = sh[i];
        func_80127FD8(&si[i], 1);
        si[i].clut = 0x78DC;
        setspr(&sj[i], 0xCC, 0x60, 0x70, 0x10, 0x70, 0xD0, 0x78D8);
        sk[i] = sj[i];
        func_80127FD8(&sk[i], 1);
        sk[i].clut = 0x78DC;
        func_80128148(&mm[i], 0, 0, (u16)func_80127EF8(0, 2, 0x280, 0), 0);
        func_80128148(&mn[i], 0, 0, (u16)func_80127EF8(0, 0, 0x180, 0), 0);
    }
    Ski_InitMenuBackground_80104C60(0);
    scroll = 0;
    timer = 0;
    func_8012C4F8(0);
    func_8012515C(1);
    Ski_ResetOTs_80123760();
    rot.vx = rot.vy = rot.vz = 0;
    D_80140394_padHeld = -1;
    for (;;) {
        Ski_UpdatePads_8011F930();
        Ski_StartFrame_8011FADC(1);
        Ski_DrawMenuBackground_80105118();
        func_80127F58(D_801403A4_curOt + 4, &sa[D_801403D0_bufIdx]);
        func_80127F58(D_801403A4_curOt + 4, &tb[D_801403D0_bufIdx]);
        func_80127F58(D_801403A4_curOt + 4, &mc[D_801403D0_bufIdx]);
        v = abs(scroll) - 8;
        if (v <= 0) {
            sd[D_801403D0_bufIdx].x = 0xCC;
            sd[D_801403D0_bufIdx].y = 0x50;
            se[D_801403D0_bufIdx].x = 0xCF;
            se[D_801403D0_bufIdx].y = 0x53;
            sf[D_801403D0_bufIdx].x = 0x104;
            sf[D_801403D0_bufIdx].y = 0x84;
            sg[D_801403D0_bufIdx].x = 0x107;
            sg[D_801403D0_bufIdx].y = 0x87;
            sh[D_801403D0_bufIdx].x = 0x104;
            sh[D_801403D0_bufIdx].y = 0x92;
            si[D_801403D0_bufIdx].x = 0x107;
            si[D_801403D0_bufIdx].y = 0x95;
            sj[D_801403D0_bufIdx].x = 0xCC;
            sj[D_801403D0_bufIdx].y = 0x68;
            sk[D_801403D0_bufIdx].x = 0xD1;
            sk[D_801403D0_bufIdx].y = 0x6D;
        } else {
            d = v / 3;
            sd[D_801403D0_bufIdx].x = d + 0xCC;
            sd[D_801403D0_bufIdx].y = d + 0x50;
            se[D_801403D0_bufIdx].x = 0xCF - d;
            se[D_801403D0_bufIdx].y = 0x53 - d;
            sf[D_801403D0_bufIdx].x = d + 0x104;
            sf[D_801403D0_bufIdx].y = d + 0x84;
            sg[D_801403D0_bufIdx].x = 0x107 - d;
            sg[D_801403D0_bufIdx].y = 0x87 - d;
            sh[D_801403D0_bufIdx].x = d + 0x104;
            sh[D_801403D0_bufIdx].y = d + 0x92;
            si[D_801403D0_bufIdx].x = 0x107 - d;
            si[D_801403D0_bufIdx].y = 0x95 - d;
            sj[D_801403D0_bufIdx].x = d + 0xCC;
            sj[D_801403D0_bufIdx].y = d + 0x68;
            sk[D_801403D0_bufIdx].x = 0xD1 - v / 2;
            sk[D_801403D0_bufIdx].y = 0x6D - v / 2;
        }
        sd[D_801403D0_bufIdx].v = se[D_801403D0_bufIdx].v = cur * 12 + 0xB8;
        sf[D_801403D0_bufIdx].v = sg[D_801403D0_bufIdx].v = cur * 12 + 0xB8;
        sh[D_801403D0_bufIdx].v = si[D_801403D0_bufIdx].v = cur < 2 ? 0xB8 : 0xC4;
        sj[D_801403D0_bufIdx].v = sk[D_801403D0_bufIdx].v = (cur << 4) - 0x30;
        func_80127F58(D_801403A4_curOt + 4, &sd[D_801403D0_bufIdx]);
        func_80127F58(D_801403A4_curOt + 4, &se[D_801403D0_bufIdx]);
        func_80127F58(D_801403A4_curOt + 4, &sf[D_801403D0_bufIdx]);
        func_80127F58(D_801403A4_curOt + 4, &sg[D_801403D0_bufIdx]);
        func_80127F58(D_801403A4_curOt + 4, &sh[D_801403D0_bufIdx]);
        func_80127F58(D_801403A4_curOt + 4, &si[D_801403D0_bufIdx]);
        func_80127F58(D_801403A4_curOt + 4, &sj[D_801403D0_bufIdx]);
        func_80127F58(D_801403A4_curOt + 4, &sk[D_801403D0_bufIdx]);
        func_80127F58(D_801403A4_curOt + 4, &mm[D_801403D0_bufIdx]);
        rot.vy += 8;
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
                yb[j] = tt;
                if ((s16)tt < 0) {
                    t = 0;
                }
                if (x >= 0x100) {
                    x = 0x100;
                }
                ya[j] -= (s16)t;
                func_80127DF8(&env, 0x18, ((D_801403D0_bufIdx ^ 1) << 8) + (s16)t, 0xA0, x - (s16)t);
                env.isbg = 0;
                func_80126040(&pb[D_801403D0_bufIdx][j], &env);
                pg = &pc[D_801403D0_bufIdx][j];
                pg->len[3] = 8;
                pg->rgbc0 = 0x38000000;
                pg->rgb1 = 0x400000;
                pg->rgb2 = 0x400000;
                pg->rgb3 = 0x600000;
                pg->xy1 = 0xFF;
                pg->xy0 = 0;
                pg->xy2 = 0x780000;
                pg->xy3 = 0x7800A0;
                if (++j >= 3) {
                    break;
                }
            } else {
                idx = i;
                vb = 0;
            }
        }
        buf = buf0;
        D_80142C08_viewMatrix.t[1] = 0;
        D_80142C08_viewMatrix.t[0] = 0;
        D_80142C08_viewMatrix.t[2] = 0x800;
        if (D_801403D0_bufIdx != 0) {
            buf = buf0 + 0x4E00;
        }

        rot.vx = 0x200;
        func_80128CD8(&rot, &D_80142C08_viewMatrix);
        func_801289B8(&D_80142C08_viewMatrix);
        func_801289E8(&D_80142C08_viewMatrix);
        func_80128A28(0x1C0);
        func_80128A08(0x50, ya[0] + 0x3C);
        w = wb[D_801403D0_bufIdx][0];
        m = (cur + idx + 2) % 3;
        func_80125618(w, 0x100);
        r = Ski_DrawCoursePreview_801051E8(w, model + (model[m] >> 2), buf, ma[m], mb[m]);
        func_80127F98(D_801403A4_curOt + 0x1070, w, w + 0x3FC);
        func_80127F58(D_801403A4_curOt + 0x1070, &pc[D_801403D0_bufIdx][0]);
        func_80127F58(D_801403A4_curOt + 0x1070, &pb[D_801403D0_bufIdx][0]);
        if (flags & 1) {
            drawicon(&sl[0][D_801403D0_bufIdx], 0x1C, yb[0] + 0x4C, m);
        }

        if (timer != 0) {
            i = timer;
            if (i >= 9) {
                i = 8;
            }
            rot.vx = i * 0x30 + 0x200;
        } else {
            rot.vx = 0x200 - (D_80140408_rightStickY + D_8014040A_rightStickYP2) * 2;
        }
        func_80128CD8(&rot, &D_80142C08_viewMatrix);
        func_801289B8(&D_80142C08_viewMatrix);
        func_801289E8(&D_80142C08_viewMatrix);
        func_80128A28(0x1C0);
        func_80128A08(0x50, ya[1] + 0x3C);
        w = wb[D_801403D0_bufIdx][1];
        m = (cur + idx + 3) % 3;
        func_80125618(w, 0x100);
        r = Ski_DrawCoursePreview_801051E8(w, model + (model[m] >> 2), r, ma[m], mb[m]);
        func_80127F98(D_801403A4_curOt + 0x106C, w, w + 0x3FC);
        func_80127F58(D_801403A4_curOt + 0x106C, &pc[D_801403D0_bufIdx][1]);
        func_80127F58(D_801403A4_curOt + 0x106C, &pb[D_801403D0_bufIdx][1]);
        if (flags & 1) {
            drawicon(&sl[1][D_801403D0_bufIdx], 0x1C, yb[1] + 0x4C, m);
        }

        rot.vx = 0x200;
        func_80128CD8(&rot, &D_80142C08_viewMatrix);
        func_801289B8(&D_80142C08_viewMatrix);
        func_801289E8(&D_80142C08_viewMatrix);
        func_80128A28(0x1C0);
        func_80128A08(0x50, ya[2] + 0x3C);
        w = wb[D_801403D0_bufIdx][2];
        m = (cur + idx + 4) % 3;
        func_80125618(w, 0x100);
        r = Ski_DrawCoursePreview_801051E8(w, model + (model[m] >> 2), r, ma[m], mb[m]);
        func_80127F98(D_801403A4_curOt + 0x1068, w, w + 0x3FC);
        func_80127F58(D_801403A4_curOt + 0x1068, &pc[D_801403D0_bufIdx][2]);
        func_80127F58(D_801403A4_curOt + 0x1068, &pb[D_801403D0_bufIdx][2]);
        if (flags & 1) {
            drawicon(&sl[2][D_801403D0_bufIdx], 0x1C, yb[2] + 0x4C, m);
        }
        func_80126040(&pa[D_801403D0_bufIdx], &D_80179C80_drawEnvs[D_801403D0_bufIdx]);
        func_80127F58(D_801403A4_curOt + 0x1074, &pa[D_801403D0_bufIdx]);
        func_80127F58(D_801403A4_curOt + 0x10F8, &mn[D_801403D0_bufIdx]);
        if (r - buf >= 0x4E00) {
            Ski_Fatal_8011F598();
        }
        D_8014040E_propTextCount = 0;
        D_801403D8_textGlyphCount = 0;
        if (flags & 1) {
            puttext(0xD0, 0xC4, D_80139904_recordTimeStr, D_80140366_textClut);
            puttext(0xD8, 0xCC, Ski_FormatTime_8010198C(D_80179C38_recordTimes[cur]), D_80140366_textClut);
            puttext(0xD0, 0xDC, D_80139914_fastestLapStr, D_80140366_textClut);
            puttext(0xD8, 0xE4, Ski_FormatTime_8010198C(D_80179D68_fastestLapTimes[cur]), D_80140366_textClut);
            if (Ski_CompareTime_8011ED9C(D_80179D68_fastestLapTimes[cur], D_80179C18_record2Times[cur]) > 0) {
                puttext(0xD8, 0xEC, Ski_FormatTime_8010198C(D_80179C18_record2Times[cur]), D_80140366_textClut + 5);
            }
        }
        func_80127F58(D_801403A4_curOt + 0x10F8, D_8015F228_textDrawModes[D_801403D0_bufIdx]);
        if (timer == 0) {
            if (D_80140434_padPressed & 0x860) {
                timer = 1;
                Ski_PlaySE_8011F2E0(0);
            }
            if (D_80140434_padPressed & 0x1000) {
                if (--cur < 0) {
                    cur = 2;
                }
                scroll = -0x10;
                Ski_PlaySE_8011F2E0(1);
            }
            if (D_80140434_padPressed & 0x4000) {
                if (++cur >= 3) {
                    cur = 0;
                }
                scroll = 0x10;
                Ski_PlaySE_8011F2E0(1);
            }
        } else if (++timer >= 0x1F) {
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
    Ski_Free_8011F0D4(buf0);
    Ski_Free_8011F244((s32)model);
    if (cur >= 0) {
        D_8014043A_course = cur;
    }
    return cur;
}
