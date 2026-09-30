#include "ctx.h"

typedef struct {
    s16 x, y, w, h;
} RECT;

typedef struct {
    RECT disp;
    RECT screen;
    u8 isinter, isrgb24, pad0, pad1;
} DISPENV;

typedef struct {
    RECT clip;
    s16 ofs[2];
    RECT tw;
    u16 tpage;
    u8 dtd;
    u8 dfe;
    u8 isbg;
    u8 r0, g0, b0;
    u32 dr_env[16];
} DRAWENV;

typedef struct {
    u32 tag;
    u32 code[2];
} DR_AREA;

typedef struct {
    u32 tag;
    u8 r0, g0, b0, code;
    s16 x0, y0;
    s16 w, h;
} TILE;

typedef struct {
    s32 a;
    s16 b;
    s16 pad;
} Pair8;

extern s16 Ski_Rand_8011EF80(void);
extern void func_80127EB8(DISPENV *, s32, s32, s32, s32);
extern void func_80127DF8(DRAWENV *, s32, s32, s32, s32);
extern void func_80125F80(DR_AREA *, RECT *);
extern void func_80126000(DR_AREA *, s16 *);
extern void func_801280B8(TILE *);
extern void Ski_InitTextSprites_801012E8(void);
extern void func_80125618(void *, s32);
extern void Ski_LoadCourse_8011FF38(s16, s16);
extern void Ski_InitSky_80119E10(s32);
extern void Ski_SkipCountdown_80123660(void);
extern void Ski_SetupGrid_80123314(void);
extern void Ski_InitRacers_80111CC4(void);
extern void Ski_InitCameras_80117480(void);
extern void Ski_ResetRankChange_8010A294(void);
extern void Ski_InitRaceHud_80102018(void);
extern void Ski_InitTitleSprite_80104B64(void);
extern void Ski_StopLoopSE_8011F444(void);
extern void Snd_Tick_8012D298(void);
extern void Ski_StartLoopSE_80112354(void);
extern void Ski_PlayCourseBGM_8011F688(void);
extern void func_8012515C(s32);
extern void Ski_UpdatePads_8011F930(void);
extern void Ski_StartFrame_8011FADC(s32);
extern void Ski_FadeOutBGM_8011F490(s32);
extern void Ski_DrawWipe_80121A58(u8 *, u8 *, s32);
extern void Ski_PlaySE_8011F2E0(s32);
extern void Ski_ResetRecords_8012353C(s32);
extern void Ski_ApplySoundMode_8011F464(void);
extern void Ski_DrawPropText_8010147C(s32, s32, u8 *, s32);
extern void Ski_ResetTextCounts_80109F58(void);
extern void Ski_ShowBanner_8010A25C(void *, s32);
extern void Ski_UpdateRacers_80115C48(void);
extern void Ski_UpdateRumble_8011F6B0(void);
extern void Snd_SetSEVolScale_80134D18(s32, s32, s32);
extern void Ski_UpdateRanking_80104280(s32);
extern void Ski_UpdateCamera_80117B94(s32);
extern void func_80115D3C(s32, s32);
extern void Ski_DrawHud_801028BC(s32);
extern void Ski_StepMessages_80102624(s32);
extern void Ski_DrawText_80109F68(s32, s32, void *, s32);
extern void func_80127F58(u8 *, void *);
extern void Ski_DrawTerrain_8011C310(s32, s32);
extern void Ski_DrawTitleSprite_8010A2A0(void);
extern void Ski_UpdateChaseCamera_801175C8(s32, s32);
extern void Ski_DrawHud2P_80103A88(s32);
extern void func_801251F4(s32);

extern u16 D_800BCEC0;
extern u16 D_800BCE18;
extern u16 D_800BCE86;
extern u8 *D_800BCE10;
extern u8 *D_800BCEE0;
extern u8 *D_800BCEE4;
extern s16 D_800BCE40;
extern s16 D_800BCEDA;
extern s16 D_800BCEDC;
extern s16 D_800BCED8;
extern s16 D_800BCEC8;
extern s16 D_800BCFB8;
extern s16 D_800BCFBC;
extern s16 D_800BCFBA;
extern s16 D_800BCFBE;
extern s32 D_800BCE78;
extern s32 D_800BCE70;
extern s32 D_800BCE5C;
extern s16 D_800BCE98;
extern u8 *D_800BCE6C;
extern u8 *D_800BCE08;
extern u16 D_800BCED4;
extern s16 D_800BCF02;
extern u16 D_800BCEAA;
extern s32 D_800BCEFC;
extern s16 D_800BCFD2;
extern s16 D_800BCFC0[2];
extern s16 D_800BCE2E;

extern DISPENV D_80179C58[];
extern DRAWENV D_80179C80[];
extern Pair8 D_80179C28[];
extern u8 D_80142C28[];
extern s16 D_80139AB4[];
extern s16 D_80139A94[][5];
extern s16 D_80139AA8[];
extern s16 D_80179D48[];
extern u16 D_80139BF0[][6];
extern s16 D_80139C74[];
extern s16 D_80179BD0[][17];
extern s16 D_80139C2C[];
extern u8 *D_80139980[][6];
extern s16 func_80139C38[][6];
extern u8 D_8013989C[];
extern u8 D_80140324[];
extern u8 D_80140328[];
extern u8 D_8014032C[];
extern u8 D_80140330[];
extern s16 D_8016F258[][2];
extern u8 D_801402A4[];
extern u8 *D_80139968[];
extern u8 D_801402C0[];
extern u8 D_8015F228[][12];

// Mode flags (D_800BCEC0): 0x10 replay (seed D_800BCE18 reused), 0x20 attract/title with the menus, 0x40 race (new seed, 3/2/1/GO over the 200-frame countdown D_800BCFD2), 0x80 time trial, 0x400 split screen; 0x100 / 0x800 are replay HUD toggles.
s16 Ski_RaceLoop_80121BD8(u16 mode) {
    u8 buf[2][0x2D0];
    DR_AREA a0[2];
    DR_AREA a1[2];
    DR_AREA a2[2];
    DR_AREA o0[2];
    DR_AREA o1[2];
    DR_AREA o2[2];
    TILE tl[2];
    s16 off[2];
    RECT r;
    u16 frame;
    s16 menu;
    s16 i;
    s16 sel;
    s16 timer;
    s16 active;
    s16 cursor;
    s16 n;
    s16 hl;
    s32 base;
    u16 v;
    u8 *str;
    s16 *src;
    s16 y;
    s16 cnt;
    s16 k;
    u16 w;
    u8 *s;

    D_800BCEC0 = mode;
    switch (mode & 0x70) {
    case 0x10:
        D_800BCE86 = D_800BCE18;
        break;
    case 0x20:
        D_800BCE86 = Ski_Rand_8011EF80();
        break;
    case 0x40:
        D_800BCE86 = D_800BCE18 = Ski_Rand_8011EF80();
        break;
    }
    D_800BCEE0 = D_800BCE10;
    D_800BCEE4 = D_800BCE10 + 0x1100;
    if (!(D_800BCEC0 & 0x400)) {
        D_800BCE40 = 5;
        func_80127EB8(&D_80179C58[0], 0, 0, 0x140, 0x100);
        func_80127EB8(&D_80179C58[1], 0, 0x100, 0x140, 0x100);
        func_80127DF8(&D_80179C80[0], 0, 0x100, 0x140, 0x100);
        func_80127DF8(&D_80179C80[1], 0, 0, 0x140, 0x100);
        D_80179C58[0].screen.y = D_80179C58[1].screen.y = 0x10;
        D_800BCEDA = 0xA0;
        D_80179C58[0].screen.h = D_80179C58[1].screen.h = 0x100;
        D_800BCEDC = 0x80;
        D_800BCED8 = 0x140;
        D_800BCEC8 = 0x100;
    } else {
        D_800BCE40 = 2;
        func_80127EB8(&D_80179C58[0], 0, 0, 0x100, 0x100);
        func_80127EB8(&D_80179C58[1], 0, 0x100, 0x100, 0x100);
        func_80127DF8(&D_80179C80[0], 0, 0x100, 0x100, 0x100);
        func_80127DF8(&D_80179C80[1], 0, 0, 0x100, 0x100);
        D_80179C58[0].screen.y = D_80179C58[1].screen.y = 0x10;
        D_800BCEDA = 0x78;
        D_800BCEDC = 0x40;
        D_800BCED8 = 0xF0;
        D_80179C58[0].screen.h = D_80179C58[1].screen.h = 0x100;
        D_800BCEC8 = 0x80;
    }
    D_80179C80[0].isbg = D_80179C80[1].isbg = 0;
    D_80179C80[0].dtd = D_80179C80[1].dtd = 1;
    for (i = 0; i < 2; i++) {
        DRAWENV *e = &D_80179C80[i];
        TILE *t;
        r.x = 8;
        r.y = e->clip.y;
        r.w = 0xF0;
        r.h = 0x80;
        func_80125F80(&a0[i], &r);
        off[0] = r.x;
        off[1] = e->ofs[1];
        func_80126000(&o0[i], off);
        r.y += 0x80;
        func_80125F80(&a1[i], &r);
        off[0] = r.x;
        off[1] += 0x80;
        func_80126000(&o1[i], off);
        r = e->clip;
        r.x = 8;
        r.w = 0xF0;
        func_80125F80(&a2[i], &r);
        off[0] = e->clip.x - (0x140 - e->clip.w) / 2;
        off[1] = e->clip.y;
        func_80126000(&o2[i], off);
        t = &tl[i];
        func_801280B8(t);
        t->h = 2;
        t->x0 = 0;
        t->y0 = 0x80;
        t->w = 0x140;
        (&tl[i])->r0 = 0;
        (&tl[i])->g0 = 0;
        (&tl[i])->b0 = 0;
    }
    D_80179C28[0].a = 0x4001;
    D_80179C28[1].a = 0x4001;
    D_80179C28[0].b = 0;
    D_80179C28[1].b = 0;
    Ski_InitTextSprites_801012E8();
    D_800BCFB8 = 0;
    D_800BCFBC = 0;
    D_800BCFBA = 0;
    D_800BCFBE = 0;
    func_80125618(D_80142C28, 0x440);
    func_80125618(D_80142C28 + 0x1100, 0x440);
    if (D_800BCEC0 & 0x400) {
        func_80125618(D_800BCEE0, 0x440);
        func_80125618(D_800BCEE4, 0x440);
    }
    D_800BCE5C = D_800BCE70 = D_800BCE78 = -1;
    D_800BCE98 = 0;
    D_800BCE6C = D_80142C28;
    D_800BCE08 = D_800BCEE0;
    switch (D_800BCEC0 & 0x70) {
    case 0x40:
        if (D_800BCED4 & 0x4000) {
            src = D_80139AB4;
        } else {
            src = D_80139A94[D_800BCF02];
        }
        for (i = 0; i < 5; i++) {
            D_80179D48[i] = src[i];
        }
        break;
    case 0x20:
        if (D_800BCED4 & 0x4000) {
            src = D_80139AB4;
        } else {
            src = D_80139AA8;
        }
        for (i = 0; i < 5; i++) {
            D_80179D48[i] = src[i];
        }
        break;
    case 0x10:
        break;
    }
    Ski_LoadCourse_8011FF38(-1, (u16)(D_800BCEC0 & 0x400));
    Ski_InitSky_80119E10(D_800BCF02);
    if (D_800BCEC0 & 0x80) {
        Ski_SkipCountdown_80123660();
    } else {
        Ski_SetupGrid_80123314();
    }
    timer = 0;
    Ski_InitRacers_80111CC4();
    Ski_InitCameras_80117480();
    D_800BCFB8 = 0;
    D_800BCFBC = 0;
    D_800BCFBA = 0;
    D_800BCFBE = 0;
    Ski_ResetRankChange_8010A294();
    switch (D_800BCEC0 & 0xF0) {
    case 0x10:
    case 0x90:
        timer = 0x2C00;
    case 0x40:
    case 0xC0:
        Ski_InitRaceHud_80102018();
        break;
    case 0x20:
    case 0xA0:
        timer = 0x1194;
        Ski_InitTitleSprite_80104B64();
        break;
    }
    Ski_StopLoopSE_8011F444();
    Snd_Tick_8012D298();
    Ski_StartLoopSE_80112354();
    Ski_PlayCourseBGM_8011F688();
    func_80125618(D_80142C28, 0x440);
    func_80125618(D_80142C28 + 0x1100, 0x440);
    if (D_800BCEC0 & 0x400) {
        func_80125618(D_800BCEE0, 0x440);
        func_80125618(D_800BCEE4, 0x440);
    }
    frame = 0;
    menu = 0;
    D_800BCE98 = 0;
    D_800BCE6C = D_80142C28;
    D_800BCE08 = D_800BCEE0;
    func_8012515C(1);
    active = 1;
    cursor = 0;
    sel = 0;
    D_800BCE5C = D_800BCE70 = D_800BCE78 = -1;
    D_800BCEAA = 0;
    for (;;) {
        Ski_UpdatePads_8011F930();
        Ski_StartFrame_8011FADC(1);
        D_800BCEC0 &= ~0x200;
        if (timer != 0) {
            if (timer == 0x80) {
                Ski_FadeOutBGM_8011F490(0x64);
            }
            if (timer < 0x40) {
                Ski_DrawWipe_80121A58(D_800BCE6C + 0x10FC, buf[D_800BCE98], timer);
            }
        }
        switch (D_800BCEC0 & 0x70) {
        case 0x20:
            if (--timer == 0) {
                sel = 1;
                break;
            }
            if (D_800BCEFC & 0x860) {
                if (menu != 0) {
                    i = D_80139BF0[menu - 1][cursor];
                    Ski_PlaySE_8011F2E0(0);
                    switch (i & 0xFF00) {
                    default:
                        sel = i;
                        break;
                    case 0x100:
                        menu = i & 0xFF;
                        cursor = D_80139C74[menu];
                        break;
                    case 0x200:
                        D_800BCED4 ^= 1 << (u16)i;
                        if (i == 0x201) {
                            Ski_ApplySoundMode_8011F464();
                        }
                        break;
                    case 0x300:
                        Ski_ResetRecords_8012353C(i);
                        menu = 0;
                        break;
                    case 0x400:
                    case 0x500:
                        sel = i & 0xFF;
                        if ((i & 0xFF00) == 0x400) {
                            for (k = 1; k >= 0; k--) {
                                s16 t = D_80179BD0[k][0] & ~0xF00;
                                if (D_800BCFC0[k] != 2 || t != 0x7000) {
                                    menu = 5;
                                    cursor = 0;
                                    sel = 0;
                                }
                            }
                        }
                        break;
                    }
                    if (sel != 0) {
                        goto done;
                    }
                } else if (timer >= 0x80) {
                    Ski_PlaySE_8011F2E0(3);
                    menu = 1;
                    cursor = 0;
                    frame = 0;
                }
            }
            if (menu != 0) {
                if (timer < 0x12C) {
                    timer = 0x12C;
                }
                n = D_80139C2C[menu - 1];
                if (n != 0) {
                    if (D_800BCEFC & 0x1000) {
                        if (--cursor < 0) {
                            cursor = 0;
                        } else {
                            Ski_PlaySE_8011F2E0(1);
                        }
                    }
                    if (D_800BCEFC & 0x4000) {
                        if (++cursor >= n) {
                            cursor = n - 1;
                        } else {
                            Ski_PlaySE_8011F2E0(1);
                        }
                    }
                    for (i = 0; i < n; i++) {
                        hl = 0;
                        if (i == cursor) {
                            hl = -1;
                            if (D_800BCEAA & 8) {
                                hl = 1;
                            }
                        }
                        s = D_80139980[menu - 1][i];
                        w = D_80139BF0[menu - 1][i];
                        if (((s16)D_80139BF0[menu - 1][i] & 0xFF00) == 0x200 &&
                            !(((s16)D_800BCED4 >> w) & 1)) {
                            while (*s++ != 0) {
                            }
                        }
                        if (hl >= 0) {
                            Ski_DrawPropText_8010147C(0x80A0, func_80139C38[menu - 1][i] + 0x10, s, hl);
                        }
                    }
                } else {
                    str = D_80139980[menu - 1][cursor];
                    cnt = *str++;
                    y = 0x7E - cnt * 10;
                    for (i = 0; i < cnt; i++) {
                        Ski_DrawPropText_8010147C(0x80A0, y, str, 1);
                        while (*str++ != 0) {
                        }
                        y += 0x14;
                    }
                }
            } else if (D_800BCEAA & 0x10) {
                Ski_DrawPropText_8010147C(0x80A0, 0x6C, D_8013989C, 1);
            }
            break;
        case 0x40:
            if ((active == 0 && (D_800BCEFC & 0x860)) || (D_800BCFD2 == 0 && (D_800BCEFC & 0x800))) {
                Ski_PlaySE_8011F2E0(2);
                active ^= 1;
                if (active != 0) {
                    if (cursor == 1) {
                        sel = -1;
                        break;
                    }
                } else {
                    cursor = 0;
                    frame = 0;
                }
            }
            if (timer == 0) {
                if ((D_800BCEC0 & 0x88) == 8) {
                    timer = 0xFA;
                }
                break;
            }
            if (active != 0) {
                if (--timer == 0) {
                    sel = 1;
                }
            }
            break;
        case 0x10:
            if ((D_800BCEFC & 0x860) && timer > 0x40) {
                timer = 0x40;
                Ski_FadeOutBGM_8011F490(0x32);
            }
            if ((D_800BCEC0 & 0x88) == 8 && timer > 0x190) {
                timer = 0xFA;
            }
            if (timer == 0) {
                break;
            }
            if (active != 0) {
                if (--timer == 0) {
                    sel = 1;
                }
            }
            break;
        }
        if (sel != 0) {
            break;
        }
        Ski_ResetTextCounts_80109F58();
        if (active != 0) {
            D_800BCEAA++;
            if (D_800BCFD2 != 0) {
                D_800BCFD2--;
                if ((D_800BCEC0 & 0xC0) == 0x40) {
                    if (D_800BCFD2 == 0x96) {
                        Ski_ShowBanner_8010A25C(D_80140324, 0x8014);
                        Ski_PlaySE_8011F2E0(0xA);
                    }
                    if (D_800BCFD2 == 0x64) {
                        Ski_ShowBanner_8010A25C(D_80140328, 0x8014);
                        Ski_PlaySE_8011F2E0(0xA);
                    }
                    if (D_800BCFD2 == 0x32) {
                        Ski_ShowBanner_8010A25C(D_8014032C, 0x8014);
                        Ski_PlaySE_8011F2E0(0xA);
                    }
                    if (D_800BCFD2 == 0) {
                        Ski_ShowBanner_8010A25C(D_80140330, 0x8014);
                        Ski_PlaySE_8011F2E0(0xB);
                    }
                }
            }
            Ski_UpdateRacers_80115C48();
            Ski_UpdateRumble_8011F6B0();
        } else {
            for (i = 0; i < 4; i++) {
                Snd_SetSEVolScale_80134D18(D_8016F258[i][0], 0, 0);
                Snd_SetSEVolScale_80134D18(D_8016F258[i][1], 0, 0);
            }
            if (D_800BCEFC & 0x1000) {
                if (--cursor < 0) {
                    cursor = 0;
                } else {
                    Ski_PlaySE_8011F2E0(1);
                }
            }
            if (D_800BCEFC & 0x4000) {
                if (++cursor >= 2) {
                    cursor = 1;
                } else {
                    Ski_PlaySE_8011F2E0(1);
                }
            }
            Ski_DrawPropText_8010147C(0x80A0, 0x68, D_801402A4, 2);
            base = 4;
            if (!(D_800BCEC0 & 0x400)) {
                base = ((D_800BCEC0 & 0xC0) == 0x40) * 2;
            }
            for (i = 0; i < 2; i++) {
                hl = (i == cursor);
                if (!hl || (frame & 8)) {
                    Ski_DrawPropText_8010147C(0x80A0, i * 20 + 0x7C, D_80139968[base + i], hl);
                }
            }
            frame++;
        }
        switch (D_800BCEC0 & 0x4F0) {
        case 0x10:
        case 0x90:
            Ski_UpdateRanking_80104280(active);
            Ski_UpdateCamera_80117B94(active);
            func_80115D3C(active, 0);
            if (D_800BCEC0 & 0x100) {
                Ski_DrawHud_801028BC(active);
            } else {
                Ski_StepMessages_80102624(active);
                if (D_800BCEAA & 0x10) {
                    Ski_DrawText_80109F68(0x10, 0x10, D_801402C0, D_800BCE2E);
                }
                func_80127F58(D_800BCE6C + 0x10F8, D_8015F228[D_800BCE98]);
            }
            if (D_800BCEFC & 2) {
                D_800BCEC0 ^= 0x100;
            }
            if (D_800BCEFC & 8) {
                D_800BCEC0 ^= 0x800;
            }
            Ski_DrawTerrain_8011C310(active, 0);
            break;
        case 0x40:
        case 0xC0:
            Ski_UpdateRanking_80104280(active);
            Ski_UpdateCamera_80117B94(active);
            func_80115D3C(active, 0);
            Ski_DrawHud_801028BC(active);
            Ski_DrawTerrain_8011C310(active, 0);
            break;
        case 0x20:
        case 0xA0:
            Ski_UpdateCamera_80117B94(active);
            func_80115D3C(active, 0);
            func_80127F58(D_800BCE6C + 0x10F8, D_8015F228[D_800BCE98]);
            if (menu == 0) {
                Ski_DrawTitleSprite_8010A2A0();
            }
            Ski_DrawTerrain_8011C310(active, 0);
            break;
        default:
            Ski_UpdateRanking_80104280(active);
            Ski_UpdateChaseCamera_801175C8(active, 0);
            func_80115D3C(active, 0);
            Ski_DrawTerrain_8011C310(active, 0);
            func_80127F58(D_800BCE6C, &o0[D_800BCE98]);
            func_80127F58(D_800BCE6C, &a0[D_800BCE98]);
            D_800BCE6C = D_800BCE08;
            Ski_UpdateChaseCamera_801175C8(active, 1);
            func_80115D3C(active, 1);
            Ski_DrawTerrain_8011C310(active, 1);
            func_80127F58(D_800BCE6C, &o1[D_800BCE98]);
            func_80127F58(D_800BCE6C, &a1[D_800BCE98]);
            D_800BCE6C = D_80142C28 + D_800BCE98 * 0x1100;
            Ski_DrawHud2P_80103A88(active);
            func_80127F58(D_800BCE6C + 0x10F8, &tl[D_800BCE98]);
            func_80127F58(D_800BCE6C + 0x10F8, &o2[D_800BCE98]);
            func_80127F58(D_800BCE6C + 0x10F8, &a2[D_800BCE98]);
            break;
        }
    }
done:
    Ski_StopLoopSE_8011F444();
    Ski_StartFrame_8011FADC(0);
    func_801251F4(0);
    return sel;
}
