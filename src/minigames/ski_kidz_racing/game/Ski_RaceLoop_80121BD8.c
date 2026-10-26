#include "ctx.h"
#include "libgpu.h"
#include "ski.h"
#include "minigame_pad.h"
#include "pad.h"

extern void SetDefDispEnv(DISPENV *, s32, s32, s32, s32);
extern void SetDefDrawEnv(DRAWENV *, s32, s32, s32, s32);
extern void SetDrawArea(DR_AREA *, RECT *);
extern void SetDrawOffset(DR_AREA *, s16 *);
extern void SetTile(TILE *);
extern void Ski_InitTextSprites_801012E8(void);
extern void ClearOTag(void *, s32);
extern void Ski_LoadCourse_8011FF38(s16, s16);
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
extern void SetDispMask(s32);
extern void Ski_UpdatePads_8011F930(void);
extern void Ski_StartFrame_8011FADC(s16 stick);
extern void Ski_FadeOutBGM_8011F490(s16 frames);
extern s16 Ski_PlaySE_8011F2E0(s16 idx);
extern void Ski_ApplySoundMode_8011F464(void);
extern void Ski_ResetTextCounts_80109F58(void);
extern void Ski_UpdateRacers_80115C48(void);
extern void Ski_UpdateRumble_8011F6B0(void);
extern void Snd_SetSEVolScale_80134D18(s16 seq, s16 volL, s16 volR);
extern void Ski_UpdateCamera_80117B94(s32);
extern void Ski_DrawRacers_80115D3C(s32 unused, s16 view);
extern void Ski_DrawHud_801028BC(s16 active);
extern void Ski_StepMessages_80102624(s16 active);
extern void Ski_DrawText_80109F68(s16 x, s16 y, u8 *str, s16 clut);
extern void AddPrim(u32 *, void *);
extern void Ski_DrawTerrain_8011C310(s32 unused, s16 view);
extern void Ski_DrawTitleSprite_8010A2A0(void);
extern void Ski_UpdateChaseCamera_801175C8(s16 flag, s16 id);
extern void Ski_DrawHud2P_80103A88(s16 active);
extern void DrawSync(s32);

extern u16 D_801403F8_raceFlags;
extern u16 D_80140350_raceSeed;
extern u16 D_801403BE_sessionSeed;
extern u8 *D_80140348_replayOt2Buf;
// Ordering-table entries per buffer (the ClearOTag length); the buffers sit back to back.
#define OT_LEN 0x440

extern u32 *D_80140418_ot2Bufs;
extern u32 *D_8014041C_ot2Buf1;
extern s16 D_80140378_racerCount;
extern s16 D_80140412_geomOffsetX;
extern s16 D_80140414_geomOffsetY;
extern s16 D_80140410_viewWidth;
extern s16 D_80140400_viewHeight;
extern s16 D_801404F0_rumbleSmall;
extern s16 D_801404F4_rumbleLarge;
extern s16 D_801404F2_rumbleSmallP2;
extern s16 D_801404F6_rumbleLargeP2;
extern s32 D_801403B0_pad2Held;
extern s32 D_801403A8_pad1Held;
extern s32 D_80140394_padHeld;
extern s16 D_801403D0_bufIdx;
extern u32 *D_801403A4_curOt;
extern u32 *D_80140340_curOt2;
extern u16 D_8014040C_options;
extern s16 D_8014043A_course;
extern u16 D_801403E2_raceFrame;
extern s32 D_80140434_padPressed;
extern s16 D_8014050A_countdown;
extern s16 D_801404F8_padState[2];
extern s16 D_80140366_textClut;

extern DISPENV D_80179C58_dispEnvs[];
extern DRAWENV D_80179C80_drawEnvs[];
extern MinigamePadAct D_80179C28_padAct[];
extern u32 D_80142C28_otBufs[];
extern s16 D_80139AB4_rivalTypesUnlocked[];
extern s16 D_80139A94_rivalTypes[][5];
extern s16 D_80139AA8_rivalTypesAttract[];
extern s16 D_80179D48_racerCpuTypes[];
extern u16 D_80139BF0_menuActions[][6];
extern s16 D_80139C74_menuStartCursor[];
extern PadRecv D_80179BD0_padBufs[];
extern s16 D_80139C2C_menuItemCounts[];
extern u8 *D_80139980_menuItems[][6];
extern s16 func_80139C38[][6];
extern u8 D_8013989C_pressStartStr[];
extern u8 D_80140324_banner3[];
extern u8 D_80140328_banner2[];
extern u8 D_8014032C_banner1[];
extern u8 D_80140330_bannerGo[];
extern SkiLoopVoices D_8016F258_loopSEVoices[];
extern u8 D_801402A4_pauseStr[];
extern u8 *D_80139968_pauseMenuItems[];
extern u8 D_801402C0_replayStr[];
extern DR_MODE D_8015F228_textDrawModes[];

// Mode flags (D_801403F8_raceFlags): 0x10 replay (seed D_80140350_raceSeed reused), 0x20 attract/title with the menus, 0x40 race (new seed, 3/2/1/GO over the 200-frame countdown D_8014050A_countdown), 0x80 time trial, 0x400 split screen; in a replay 0x100 toggles the HUD and 0x800 switches Ski_UpdateCamera to camera mode 7.
s16 Ski_RaceLoop_80121BD8(u16 mode) {
    u8 buf[2][0x2D0];
    DR_AREA area0[2];
    DR_AREA area1[2];
    DR_AREA area2[2];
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
    u8 *str;
    s16 *src;
    s16 y;
    s16 cnt;
    s16 k;
    u16 w;
    u8 *s;

    D_801403F8_raceFlags = mode;

    switch (mode & 0x70) {
    case 0x10:
        D_801403BE_sessionSeed = D_80140350_raceSeed;
        break;
    case 0x20:
        D_801403BE_sessionSeed = Ski_Rand_8011EF80();
        break;
    case 0x40:
        D_801403BE_sessionSeed = D_80140350_raceSeed = Ski_Rand_8011EF80();
        break;
    }

    D_80140418_ot2Bufs = (u32 *)D_80140348_replayOt2Buf;
    D_8014041C_ot2Buf1 = (u32 *)D_80140348_replayOt2Buf + OT_LEN;

    if (!(D_801403F8_raceFlags & 0x400)) {
        D_80140378_racerCount = 5;
        SetDefDispEnv(&D_80179C58_dispEnvs[0], 0, 0, 0x140, 0x100);
        SetDefDispEnv(&D_80179C58_dispEnvs[1], 0, 0x100, 0x140, 0x100);
        SetDefDrawEnv(&D_80179C80_drawEnvs[0], 0, 0x100, 0x140, 0x100);
        SetDefDrawEnv(&D_80179C80_drawEnvs[1], 0, 0, 0x140, 0x100);
        D_80179C58_dispEnvs[0].screen.y = D_80179C58_dispEnvs[1].screen.y = 0x10;
        D_80140412_geomOffsetX = 0xA0;
        D_80179C58_dispEnvs[0].screen.h = D_80179C58_dispEnvs[1].screen.h = 0x100;
        D_80140414_geomOffsetY = 0x80;
        D_80140410_viewWidth = 0x140;
        D_80140400_viewHeight = 0x100;
    } else {
        D_80140378_racerCount = 2;
        SetDefDispEnv(&D_80179C58_dispEnvs[0], 0, 0, 0x100, 0x100);
        SetDefDispEnv(&D_80179C58_dispEnvs[1], 0, 0x100, 0x100, 0x100);
        SetDefDrawEnv(&D_80179C80_drawEnvs[0], 0, 0x100, 0x100, 0x100);
        SetDefDrawEnv(&D_80179C80_drawEnvs[1], 0, 0, 0x100, 0x100);
        D_80179C58_dispEnvs[0].screen.y = D_80179C58_dispEnvs[1].screen.y = 0x10;
        D_80140412_geomOffsetX = 0x78;
        D_80140414_geomOffsetY = 0x40;
        D_80140410_viewWidth = 0xF0;
        D_80179C58_dispEnvs[0].screen.h = D_80179C58_dispEnvs[1].screen.h = 0x100;
        D_80140400_viewHeight = 0x80;
    }

    D_80179C80_drawEnvs[0].isbg = D_80179C80_drawEnvs[1].isbg = 0;
    D_80179C80_drawEnvs[0].dtd = D_80179C80_drawEnvs[1].dtd = 1;

    for (i = 0; i < 2; i++) {
        DRAWENV *e = &D_80179C80_drawEnvs[i];
        TILE *t;
        r.x = 8;
        r.y = e->clip.y;
        r.w = 0xF0;
        r.h = 0x80;
        SetDrawArea(&area0[i], &r);
        off[0] = r.x;
        off[1] = e->ofs[1];
        SetDrawOffset(&o0[i], off);
        r.y += 0x80;
        SetDrawArea(&area1[i], &r);
        off[0] = r.x;
        off[1] += 0x80;
        SetDrawOffset(&o1[i], off);
        r = e->clip;
        r.x = 8;
        r.w = 0xF0;
        SetDrawArea(&area2[i], &r);
        off[0] = e->clip.x - (0x140 - e->clip.w) / 2;
        off[1] = e->clip.y;
        SetDrawOffset(&o2[i], off);
        t = &tl[i];
        SetTile(t);
        t->h = 2;
        t->x0 = 0;
        t->y0 = 0x80;
        t->w = 0x140;
        (&tl[i])->r0 = 0;
        (&tl[i])->g0 = 0;
        (&tl[i])->b0 = 0;
    }

    *(u32 *)&D_80179C28_padAct[0].unk0 = 0x4001;
    *(u32 *)&D_80179C28_padAct[1].unk0 = 0x4001;
    *(u16 *)&D_80179C28_padAct[0].unk4 = 0;
    *(u16 *)&D_80179C28_padAct[1].unk4 = 0;
    Ski_InitTextSprites_801012E8();
    D_801404F0_rumbleSmall = 0;
    D_801404F4_rumbleLarge = 0;
    D_801404F2_rumbleSmallP2 = 0;
    D_801404F6_rumbleLargeP2 = 0;
    ClearOTag(D_80142C28_otBufs, OT_LEN);
    ClearOTag(D_80142C28_otBufs + OT_LEN, OT_LEN);

    if (D_801403F8_raceFlags & 0x400) {
        ClearOTag(D_80140418_ot2Bufs, OT_LEN);
        ClearOTag(D_8014041C_ot2Buf1, OT_LEN);
    }

    D_80140394_padHeld = D_801403A8_pad1Held = D_801403B0_pad2Held = -1;
    D_801403D0_bufIdx = 0;
    D_801403A4_curOt = D_80142C28_otBufs;
    D_80140340_curOt2 = D_80140418_ot2Bufs;

    switch (D_801403F8_raceFlags & 0x70) {
    case 0x40:
        if (D_8014040C_options & 0x4000) {
            src = D_80139AB4_rivalTypesUnlocked;
        } else {
            src = D_80139A94_rivalTypes[D_8014043A_course];
        }

        for (i = 0; i < 5; i++) {
            D_80179D48_racerCpuTypes[i] = src[i];
        }
        break;
    case 0x20:
        if (D_8014040C_options & 0x4000) {
            src = D_80139AB4_rivalTypesUnlocked;
        } else {
            src = D_80139AA8_rivalTypesAttract;
        }

        for (i = 0; i < 5; i++) {
            D_80179D48_racerCpuTypes[i] = src[i];
        }
        break;
    case 0x10:
        break;
    }

    Ski_LoadCourse_8011FF38(-1, (D_801403F8_raceFlags & 0x400));
    Ski_InitSky_80119E10(D_8014043A_course);

    if (D_801403F8_raceFlags & 0x80) {
        Ski_SkipCountdown_80123660();
    } else {
        Ski_SetupGrid_80123314();
    }

    timer = 0;
    Ski_InitRacers_80111CC4();
    Ski_InitCameras_80117480();
    D_801404F0_rumbleSmall = 0;
    D_801404F4_rumbleLarge = 0;
    D_801404F2_rumbleSmallP2 = 0;
    D_801404F6_rumbleLargeP2 = 0;
    Ski_ResetRankChange_8010A294();

    switch (D_801403F8_raceFlags & 0xF0) {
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
    ClearOTag(D_80142C28_otBufs, OT_LEN);
    ClearOTag(D_80142C28_otBufs + OT_LEN, OT_LEN);

    if (D_801403F8_raceFlags & 0x400) {
        ClearOTag(D_80140418_ot2Bufs, OT_LEN);
        ClearOTag(D_8014041C_ot2Buf1, OT_LEN);
    }

    frame = 0;
    menu = 0;
    D_801403D0_bufIdx = 0;
    D_801403A4_curOt = D_80142C28_otBufs;
    D_80140340_curOt2 = D_80140418_ot2Bufs;
    SetDispMask(1);
    active = 1;
    cursor = 0;
    sel = 0;
    D_80140394_padHeld = D_801403A8_pad1Held = D_801403B0_pad2Held = -1;
    D_801403E2_raceFrame = 0;

    for (;;) {
        Ski_UpdatePads_8011F930();
        Ski_StartFrame_8011FADC(1);
        D_801403F8_raceFlags &= ~0x200;

        if (timer != 0) {
            if (timer == 0x80) {
                Ski_FadeOutBGM_8011F490(0x64);
            }

            if (timer < 0x40) {
                Ski_DrawWipe_80121A58((s32)(D_801403A4_curOt + 0x43F), (struct Prim *)buf[D_801403D0_bufIdx], timer);
            }
        }

        switch (D_801403F8_raceFlags & 0x70) {
        case 0x20:
            if (--timer == 0) {
                sel = 1;
                break;
            }

            if (D_80140434_padPressed & 0x860) {
                if (menu != 0) {
                    i = D_80139BF0_menuActions[menu - 1][cursor];
                    Ski_PlaySE_8011F2E0(0);

                    switch (i & 0xFF00) {
                    default:
                        sel = i;
                        break;
                    case 0x100:
                        menu = i & 0xFF;
                        cursor = D_80139C74_menuStartCursor[menu];
                        break;
                    case 0x200:
                        D_8014040C_options ^= 1 << (u16)i;

                        if (i == 0x201) {
                            Ski_ApplySoundMode_8011F464();
                        }
                        break;
                    case 0x300:
                        // Called through a cast where the bytes need it: it passes 1 argument to a function that takes 0.
                        ((void (*)(s32))Ski_ResetRecords_8012353C)(i);
                        menu = 0;
                        break;
                    case 0x400:
                    case 0x500:
                        sel = i & 0xFF;

                        if ((i & 0xFF00) == 0x400) {
                            for (k = 1; k >= 0; k--) {
                                s16 t = *(s16 *)&D_80179BD0_padBufs[k].status & ~0xF00;
                                if (D_801404F8_padState[k] != 2 || t != 0x7000) {
                                    menu = 5;
                                    cursor = 0;
                                    sel = 0;
                                }
                            }
                        }
                        break;
                    }

                    if (sel != 0) {
                        // goto done leaves the frame loop from inside the switch; a flag or a copied tail changes the code; needed for the byte match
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

                n = D_80139C2C_menuItemCounts[menu - 1];
                if (n != 0) {
                    if (D_80140434_padPressed & 0x1000) {
                        if (--cursor < 0) {
                            cursor = 0;
                        } else {
                            Ski_PlaySE_8011F2E0(1);
                        }
                    }

                    if (D_80140434_padPressed & 0x4000) {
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

                            if (D_801403E2_raceFrame & 8) {
                                hl = 1;
                            }
                        }

                        s = D_80139980_menuItems[menu - 1][i];
                        w = D_80139BF0_menuActions[menu - 1][i];

                        if (((s16)D_80139BF0_menuActions[menu - 1][i] & 0xFF00) == 0x200 &&
                            !(((s16)D_8014040C_options >> w) & 1)) {
                            while (*s++ != 0) {
                            }
                        }

                        if (hl >= 0) {
                            // Called through a cast where the bytes need it: it passes s32 where the function takes s16.
                            ((void (*)(s32, s32, u8 *, s32))Ski_DrawPropText_8010147C)(0x80A0, func_80139C38[menu - 1][i] + 0x10, s, hl);
                        }
                    }
                } else {
                    str = D_80139980_menuItems[menu - 1][cursor];
                    cnt = *str++;
                    y = 0x7E - cnt * 10;

                    for (i = 0; i < cnt; i++) {
                        // Called through a cast where the bytes need it: it passes s32 where the function takes s16.
                        ((void (*)(s32, s32, u8 *, s32))Ski_DrawPropText_8010147C)(0x80A0, y, str, 1);

                        while (*str++ != 0) {
                        }

                        y += 0x14;
                    }
                }
            } else if (D_801403E2_raceFrame & 0x10) {
                // Called through a cast where the bytes need it: it passes s32 where the function takes s16.
                ((void (*)(s32, s32, u8 *, s32))Ski_DrawPropText_8010147C)(0x80A0, 0x6C, D_8013989C_pressStartStr, 1);
            }
            break;
        case 0x40:
            if ((active == 0 && (D_80140434_padPressed & 0x860)) || (D_8014050A_countdown == 0 && (D_80140434_padPressed & 0x800))) {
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
                if ((D_801403F8_raceFlags & 0x88) == 8) {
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
            if ((D_80140434_padPressed & 0x860) && timer > 0x40) {
                timer = 0x40;
                Ski_FadeOutBGM_8011F490(0x32);
            }

            if ((D_801403F8_raceFlags & 0x88) == 8 && timer > 0x190) {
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
            D_801403E2_raceFrame++;

            if (D_8014050A_countdown != 0) {
                D_8014050A_countdown--;

                if ((D_801403F8_raceFlags & 0xC0) == 0x40) {
                    if (D_8014050A_countdown == 0x96) {
                        // Called through a cast where the bytes need it: it passes 2 arguments to a function that takes 3; it passes s32 where the function takes s16.
                        ((void (*)(s32, s32))Ski_ShowBanner_8010A25C)((s32)D_80140324_banner3, 0x8014);
                        Ski_PlaySE_8011F2E0(0xA);
                    }

                    if (D_8014050A_countdown == 0x64) {
                        // Called through a cast where the bytes need it: it passes 2 arguments to a function that takes 3; it passes s32 where the function takes s16.
                        ((void (*)(s32, s32))Ski_ShowBanner_8010A25C)((s32)D_80140328_banner2, 0x8014);
                        Ski_PlaySE_8011F2E0(0xA);
                    }

                    if (D_8014050A_countdown == 0x32) {
                        // Called through a cast where the bytes need it: it passes 2 arguments to a function that takes 3; it passes s32 where the function takes s16.
                        ((void (*)(s32, s32))Ski_ShowBanner_8010A25C)((s32)D_8014032C_banner1, 0x8014);
                        Ski_PlaySE_8011F2E0(0xA);
                    }

                    if (D_8014050A_countdown == 0) {
                        // Called through a cast where the bytes need it: it passes 2 arguments to a function that takes 3; it passes s32 where the function takes s16.
                        ((void (*)(s32, s32))Ski_ShowBanner_8010A25C)((s32)D_80140330_bannerGo, 0x8014);
                        Ski_PlaySE_8011F2E0(0xB);
                    }
                }
            }

            Ski_UpdateRacers_80115C48();
            Ski_UpdateRumble_8011F6B0();
        } else {
            for (i = 0; i < 4; i++) {
                Snd_SetSEVolScale_80134D18(D_8016F258_loopSEVoices[i].voice0, 0, 0);
                Snd_SetSEVolScale_80134D18(D_8016F258_loopSEVoices[i].voice1, 0, 0);
            }

            if (D_80140434_padPressed & 0x1000) {
                if (--cursor < 0) {
                    cursor = 0;
                } else {
                    Ski_PlaySE_8011F2E0(1);
                }
            }

            if (D_80140434_padPressed & 0x4000) {
                if (++cursor >= 2) {
                    cursor = 1;
                } else {
                    Ski_PlaySE_8011F2E0(1);
                }
            }

            // Called through a cast where the bytes need it: it passes s32 where the function takes s16.
            ((void (*)(s32, s32, u8 *, s32))Ski_DrawPropText_8010147C)(0x80A0, 0x68, D_801402A4_pauseStr, 2);
            base = 4;

            if (!(D_801403F8_raceFlags & 0x400)) {
                base = ((D_801403F8_raceFlags & 0xC0) == 0x40) * 2;
            }

            for (i = 0; i < 2; i++) {
                hl = (i == cursor);
                if (!hl || (frame & 8)) {
                    // Called through a cast where the bytes need it: it passes s32 where the function takes s16.
                    ((void (*)(s32, s32, u8 *, s32))Ski_DrawPropText_8010147C)(0x80A0, i * 20 + 0x7C, D_80139968_pauseMenuItems[base + i], hl);
                }
            }

            frame++;
        }

        switch (D_801403F8_raceFlags & 0x4F0) {
        case 0x10:
        case 0x90:
            Ski_UpdateRanking_80104280(active);
            Ski_UpdateCamera_80117B94(active);
            Ski_DrawRacers_80115D3C(active, 0);

            if (D_801403F8_raceFlags & 0x100) {
                Ski_DrawHud_801028BC(active);
            } else {
                Ski_StepMessages_80102624(active);

                if (D_801403E2_raceFrame & 0x10) {
                    Ski_DrawText_80109F68(0x10, 0x10, D_801402C0_replayStr, D_80140366_textClut);
                }

                AddPrim(D_801403A4_curOt + 0x43E, &D_8015F228_textDrawModes[D_801403D0_bufIdx]);
            }

            if (D_80140434_padPressed & 2) {
                D_801403F8_raceFlags ^= 0x100;
            }

            if (D_80140434_padPressed & 8) {
                D_801403F8_raceFlags ^= 0x800;
            }

            Ski_DrawTerrain_8011C310(active, 0);
            break;
        case 0x40:
        case 0xC0:
            Ski_UpdateRanking_80104280(active);
            Ski_UpdateCamera_80117B94(active);
            Ski_DrawRacers_80115D3C(active, 0);
            Ski_DrawHud_801028BC(active);
            Ski_DrawTerrain_8011C310(active, 0);
            break;
        case 0x20:
        case 0xA0:
            Ski_UpdateCamera_80117B94(active);
            Ski_DrawRacers_80115D3C(active, 0);
            AddPrim(D_801403A4_curOt + 0x43E, &D_8015F228_textDrawModes[D_801403D0_bufIdx]);

            if (menu == 0) {
                Ski_DrawTitleSprite_8010A2A0();
            }

            Ski_DrawTerrain_8011C310(active, 0);
            break;
        default:
            Ski_UpdateRanking_80104280(active);
            Ski_UpdateChaseCamera_801175C8(active, 0);
            Ski_DrawRacers_80115D3C(active, 0);
            Ski_DrawTerrain_8011C310(active, 0);
            AddPrim(D_801403A4_curOt, &o0[D_801403D0_bufIdx]);
            AddPrim(D_801403A4_curOt, &area0[D_801403D0_bufIdx]);
            D_801403A4_curOt = D_80140340_curOt2;
            Ski_UpdateChaseCamera_801175C8(active, 1);
            Ski_DrawRacers_80115D3C(active, 1);
            Ski_DrawTerrain_8011C310(active, 1);
            AddPrim(D_801403A4_curOt, &o1[D_801403D0_bufIdx]);
            AddPrim(D_801403A4_curOt, &area1[D_801403D0_bufIdx]);
            D_801403A4_curOt = D_80142C28_otBufs + D_801403D0_bufIdx * OT_LEN;
            Ski_DrawHud2P_80103A88(active);
            AddPrim(D_801403A4_curOt + 0x43E, &tl[D_801403D0_bufIdx]);
            AddPrim(D_801403A4_curOt + 0x43E, &o2[D_801403D0_bufIdx]);
            AddPrim(D_801403A4_curOt + 0x43E, &area2[D_801403D0_bufIdx]);
            break;
        }
    }
done:
    Ski_StopLoopSE_8011F444();
    Ski_StartFrame_8011FADC(0);
    DrawSync(0);
    return sel;
}
