#include "ctx.h"
#include "skiracer.h"
#include "libgpu.h"
#include "ski.h"
#include "minigame_pad.h"
#include "pad.h"

typedef struct {
    u32 d[3];
} DRMODE;

typedef struct {
    u32 d[5];
} PRIM14;

typedef struct {
    u16 w[8];
} Rec;

typedef struct {
    u16 pad[6];
    u16 chk;
    u16 flags;
    Rec rec[3];
} Save;

extern void Gcc_main_80101198(void);
extern void ResetCallback(void);
extern void ResetGraph(s32);
extern void SetGraphDebug(s32);
extern void SetVideoMode(s32);
extern void InitGeom(void);
extern void Ski_InitHeap_8011F5C8(void);
extern void Ski_InitCd_8011F170(void);
extern void Ski_SeedRand_8011EF70(void);
extern void Ski_InitTimeDigitTables_801017A0(void);
extern void VSync(s32);
extern s32 VSyncCallback(void *);
extern void PadInitDirect(void *, void *);
extern void PadSetAct(s32, void *, s32);
extern void PadStartCom(void);
extern void ChangeClearPAD(s32);
extern void Ski_InitStickDeadzone_8011E064(s16 a, s16 b);
extern void Ski_ClearVram_8011EB08(void);
extern void SetDefDispEnv(DISPENV *, s32, s32, s32, s32);
extern void SetDefDrawEnv(DRAWENV *, s32, s32, s32, s32);
extern void DrawSync(s32);
extern void SetDrawMode(DRMODE *, s32, s32, s32, s32);
extern void PutDrawEnv(DRAWENV *);
extern void DrawPrim(void *);
extern void SetDispMask(s32);
extern s32 strncmp(void *, void *, s32);
extern void strncpy(void *, void *, s32);
extern void Snd_Init_80132B98(void);
extern void Snd_SetTickRate_80133A78(s16 mode);
extern void Snd_SetMono_80133A6C(s16 on);
extern void Snd_SetMasterVolume_80133BB8(s32, s32);
extern void Snd_SetReverbType_80133808(s16 type);
extern void Snd_SetReverbDepth_801338CC(s16 depthL, s16 depthR);
extern void Snd_SetReverbDelay_8013395C(short value);
extern void Snd_SetReverbFeedback_80133A04(short value);
extern void Ski_Free_8011F244(void *);
extern s16 Snd_IsDmaBusy_801333D8(void);
extern s16 Snd_SetSEVoiceLimit_80133764(s16 limit);
extern s16 Snd_SetBankSEVolume_80133E20(s16 id, s16 vol);
extern void Ski_ApplySoundMode_8011F464(void);
extern void Ski_ResetBGM_8011F4E4(void);
extern s16 GetTPage(s32, s32, s32, s32);
extern void StoreImage(RECT *, u16 *);
extern void LoadImage(RECT *, u16 *);
extern void Ski_LoadCourse_8011FF38(s16 course, s16 alt);
extern s16 Ski_RunMode_80121244(s16 mode);
extern void Ski_PlayBGM_8011E9FC(s16 bgm);
extern s32 Snd_CloseBank_801333FC(s16 bank);
extern void Snd_Shutdown_80132EC4(void);
extern void StopRCnt(u32);
extern void PadStopCom(void);
extern void StopCallback(void);

extern volatile u16 D_80140502_vsyncFlags;
extern s32 D_801404E0_prevVSyncCallback;
extern s16 D_80140506; // set 0 here; nothing reads it
extern s16 D_80140504; // set 0 here; nothing reads it
extern s16 D_801404E4_vsyncCount;
extern u16 D_8014040C_options;
extern s16 D_80140438_frameCount;
extern s32 D_801403C0_models;
extern s32 D_80140440_courseData;
extern s32 D_801403FC_terrainPrimBufs;
extern s16 D_8014043A_course;
extern s16 D_80140508_loadedCourse;
extern s16 D_801403A0_player2Char;
extern s16 D_80140380_player1Char;
extern s16 D_801403B6_sameCharMode;
extern s16 D_801404DE_hasReplay;
extern u16 D_80140314_settingsToOptions[4];
extern u16 D_8014031C_optionsToSettings[4];
extern s16 D_801404D0_courseRanks[3];
extern u16 D_801404D8_fastestLapHolders[3];
extern u16 D_801404E8_record2Holders[3];
extern u16 D_801404FC_recordTimeHolders[3];
extern s32 *D_80140510_skfix;
extern s32 *D_8014043C_sndTables;
extern s16 D_8014037A_bgmBank;
extern s16 D_80140370_seBank;
extern s32 D_80140348_replayOt2Buf;
extern s16 D_80140344_textTpage;
extern u16 D_80140366_textClut;

extern s32 D_80140354_hubMenuPack __attribute__((section(".data")));
extern s32 D_8014038C_courseSelectPack __attribute__((section(".data")));
extern s32 D_8014037C_charSelectPack __attribute__((section(".data")));

extern MinigamePadAct D_80179C28_padAct[];
extern PadRecv D_80179BD0_padBufs[2];
extern u8 D_80179C2A_padActMotor0[];
extern DISPENV D_80179C58_dispEnvs[];
extern DRAWENV D_80179C80_drawEnvs[];
extern u8 D_8010044C_skloadName[];
extern u8 D_8010045C_sktimName[];
extern u8 D_80100468_skfixName[];
extern u8 D_80100474_sksndName[];
extern PRIM14 D_80139B78_loadScreenSprites[];
extern SkiRacer D_80141E30_racers[];
extern u8 D_801399F8_saveSignature[];
// Printed under "FASTEST LAP" (MINI1.EXE D_80139914_fastestLapStr); save words 0/1.
extern SkiTime D_80179D68_fastestLapTimes[];
// Second lap-time slot (save words 2/3), meaning not settled: see Ski_CourseSelect_8010560C.
extern SkiTime D_80179C18_record2Times[];
// Printed under "RECORD TIME" (MINI1.EXE D_80139904_recordTimeStr): the whole-race record; save words 4/5.
extern SkiTime D_80179C38_recordTimes[];
extern s16 D_80139BB4_textClutTints[];

s32 Ski_Main_801200C0(void) {
    struct {
        DRMODE dm[3];
        s32 pad;
        u16 pal0[16];
        u16 pal1[16];
        RECT rc0;
        u16 pal2[16];
        u16 pal3[16];
        RECT rc1;
        u16 pal4[16];
        u16 pal5[16];
        u16 pal6[16];
        u16 pal7[16];
        RECT rc2;
    } w;

    s16 i;
    s32 *p;
    s32 *p0;
    s32 *q;
    Save *s;
    s16 sum;
    s32 size;
    s16 r;
    s32 t;
    s32 a;

    Gcc_main_80101198();
    ResetCallback();
    ResetGraph(0);
    SetGraphDebug(0);
    SetVideoMode(1);
    InitGeom();
    Ski_InitHeap_8011F5C8();
    Ski_InitCd_8011F170();
    Ski_SeedRand_8011EF70();
    Ski_InitTimeDigitTables_801017A0();
    VSync(0);
    D_80140502_vsyncFlags = 0;
    D_801404E0_prevVSyncCallback = VSyncCallback(Ski_VSyncCallback_8011FDFC);

    for (i = 0; i < 2; i++) {
        *(u32 *)&D_80179C28_padAct[i].unk0 = 0x4001;     // plain stores, not member stores: keeps the original order
        *(u16 *)&D_80179C28_padAct[i].unk4 = 0;
    }

    PadInitDirect(&D_80179BD0_padBufs[0], &D_80179BD0_padBufs[1]);
    PadSetAct(0, D_80179C2A_padActMotor0, 2);
    PadSetAct(0x10, D_80179C2A_padActMotor0 + sizeof(MinigamePadAct), 2);
    PadStartCom();
    ChangeClearPAD(0);
    D_80140506 = 0;
    D_80140504 = 0;
    Ski_InitStickDeadzone_8011E064(0x30, 0x7C);
    Ski_ClearVram_8011EB08();
    SetDefDispEnv(&D_80179C58_dispEnvs[0], 0, 0, 0x140, 0x100);
    SetDefDispEnv(&D_80179C58_dispEnvs[1], 0, 0x100, 0x140, 0x100);
    SetDefDrawEnv(&D_80179C80_drawEnvs[0], 0, 0x100, 0x140, 0x100);
    SetDefDrawEnv(&D_80179C80_drawEnvs[1], 0, 0, 0x140, 0x100);
    D_80179C58_dispEnvs[0].screen.y = D_80179C58_dispEnvs[1].screen.y = 0x10;
    D_80179C58_dispEnvs[0].screen.h = D_80179C58_dispEnvs[1].screen.h = 0x100;
    // Called through a cast where the bytes need it: it passes void * where the function takes char *; it passes s32 where the function takes u8 *; it reads the u8 * return value as s32 *.
    p0 = ((s32 *(*)(void *, s32))Ski_LoadFile_8011E4E0)(D_8010044C_skloadName, 0);
    Ski_LoadTim_8011EC00((u32 *)((u8 *)p0 + p0[0]), 0x200, 0, 0x200, 0x1FE);
    Ski_LoadTim_8011EC00((u32 *)((u8 *)p0 + p0[1]), 0x200, 0x100, 0x200, 0x1FF);
    DrawSync(0);
    Ski_FreeIfSet_8011F198(p0);
    SetDrawMode(&w.dm[0], 0, 0, 0x88, 0);
    SetDrawMode(&w.dm[1], 0, 0, 0x8A, 0);
    SetDrawMode(&w.dm[2], 0, 0, 0x18, 0);

    for (i = 0; i < 2; i++) {
        VSync(0);
        PutDrawEnv(&D_80179C80_drawEnvs[i]);
        DrawPrim(&w.dm[0]);
        DrawPrim(&D_80139B78_loadScreenSprites[0]);
        DrawPrim(&w.dm[1]);
        DrawPrim(&D_80139B78_loadScreenSprites[1]);

        if (i != 0) {
            DrawPrim(&w.dm[2]);
            DrawPrim(&D_80139B78_loadScreenSprites[2]);
        }
    }

    VSync(0);
    *(volatile s16 *)&D_801404E4_vsyncCount = 0;
    D_80140502_vsyncFlags = 8;
    VSync(0);
    i = 0;
    SetDispMask(1);
    D_8014040C_options = 3;
    D_80140438_frameCount = 0;
    D_801403C0_models = 0;
    D_80140440_courseData = 0;
    D_801403FC_terrainPrimBufs = 0;
    D_80140354_hubMenuPack = 0;
    D_8014038C_courseSelectPack = 0;
    D_8014037C_charSelectPack = 0;
    D_8014043A_course = 0;
    D_80140508_loadedCourse = -1;
    D_801403A0_player2Char = 0;
    D_80140380_player1Char = 0;
    D_801403B6_sameCharMode = 0;
    D_801404DE_hasReplay = 0;
    Ski_ResetRecords_8012353C();

    for (; i < 5; i++) {
        D_80141E30_racers[i].character = i;
    }

    s = (Save *)0x1F800002;
    sum = 0;
    i = *(u16 *)0x1F800000;
    D_8014040C_options = D_80140314_settingsToOptions[i & 3];

    for (i = 0; i < 0x40;) {
        sum += ((u16 *)s)[i++];
    }

    if (sum == 0 && strncmp(s, D_801399F8_saveSignature, 0xC) == 0) {
        for (i = 0; i < 3; i++) {
            Rec *rc = &s->rec[i];
            D_801404D0_courseRanks[i] = rc->w[0] >> 12;
            D_80179D68_fastestLapTimes[i].seconds = rc->w[0] & 0xFFF;
            D_80179D68_fastestLapTimes[i].ticks = rc->w[1] & 0xFFF;
            D_801404D8_fastestLapHolders[i] = (rc->w[1] >> 12) & 7;
            D_80179C18_record2Times[i].seconds = rc->w[2] & 0xFFF;
            D_80179C18_record2Times[i].ticks = rc->w[3] & 0xFFF;
            D_801404E8_record2Holders[i] = (rc->w[3] >> 12) & 7;
            D_80179C38_recordTimes[i].seconds = rc->w[4] & 0xFFF;
            D_80179C38_recordTimes[i].ticks = rc->w[5] & 0xFFF;
            D_801404FC_recordTimeHolders[i] = (rc->w[5] >> 12) & 7;
        }

        D_8014040C_options |= s->flags & 0x8080;

        for (i = 0; i < 3; i++) {
            if (D_801404D0_courseRanks[i] >= 9) {
                break;
            }
        }

        if (i >= 3) {
            D_8014040C_options |= 0xC000;
        }

        for (i = 0; i < 3; i++) {
            if (D_801404D0_courseRanks[i] > 0) {
                break;
            }
        }

        if (i >= 3) {
            D_8014040C_options |= 0x2000;
        }

        if (D_8014040C_options & 0x4000) {
            for (i = 0; i < 3; i++) {
                if (D_801404D0_courseRanks[i] & 8) {
                    D_801404D0_courseRanks[i] = 4;
                }
            }
        }
    } else {
        D_8014040C_options &= ~0x80;
        if (D_8014040C_options & 1) {
            D_8014040C_options |= 0x80;
        }
    }

    Snd_Init_80132B98();
    Snd_SetTickRate_80133A78(1);
    Snd_SetMono_80133A6C(0);
    Snd_SetMasterVolume_80133BB8(0x7F, 0x7F);
    Snd_SetReverbType_80133808(4);
    Snd_SetReverbDepth_801338CC(0, 0);
    Snd_SetReverbDelay_8013395C(0);
    Snd_SetReverbFeedback_80133A04(0);
    D_80140502_vsyncFlags |= 2;
    // Called through a cast where the bytes need it: it passes void * where the function takes char *; it passes s32 where the function takes u8 *; it reads the u8 * return value as s32 *.
    p = ((s32 *(*)(void *, s32))Ski_LoadFile_8011E4E0)(D_8010045C_sktimName, 0);
    for (i = 0; i < (p[0] >> 2) - 1; i++) {
        void *t = Ski_Decompress_8011E748((u8 *)p + p[i], 0);
        Ski_LoadTim_8011EC00(t, -1, -1, -1, -1);
        DrawSync(0);
        Ski_Free_8011F244(t);
    }

    Ski_FreeIfSet_8011F198(p);
    // Called through a cast where the bytes need it: it passes void * where the function takes char *; it passes s32 where the function takes u8 *; it reads the u8 * return value as s32 *.
    q = ((s32 *(*)(void *, s32))Ski_LoadFile_8011E4E0)(D_80100468_skfixName, 0);
    D_80140510_skfix = q;
    D_801403C0_models = (s32)q + q[0];
    D_8014037C_charSelectPack = (s32)q + q[1];
    D_8014038C_courseSelectPack = (s32)q + q[2];
    D_80140354_hubMenuPack = (s32)q + q[3];
    D_8014043C_sndTables = (s32 *)((s32)q + q[4]);
    // Called through a cast where the bytes need it: it passes void * where the function takes char *; it passes s32 where the function takes u8 *; it reads the u8 * return value as s32 *.
    p = ((s32 *(*)(void *, s32))Ski_LoadFile_8011E4E0)(D_80100474_sksndName, 0);
    size = 0x1010;
    while ((D_8014037A_bgmBank = Snd_OpenBank_80133230((s32)((u8 *)p + p[1]), (struct SndBankHdr *)((u8 *)D_8014043C_sndTables + D_8014043C_sndTables[1]), size)) < 0) {
    }
    while (Snd_IsDmaBusy_801333D8() != 0) {
    }

    size += p[2] - p[1];
    while ((D_80140370_seBank = Snd_OpenBank_80133230((s32)((u8 *)p + p[0]), (struct SndBankHdr *)((u8 *)D_8014043C_sndTables + D_8014043C_sndTables[0]), size)) < 0) {
    }
    while (Snd_IsDmaBusy_801333D8() != 0) {
    }

    Ski_FreeIfSet_8011F198(p);
    Snd_SetSEVoiceLimit_80133764(0x18);
    Snd_SetBankSEVolume_80133E20(D_80140370_seBank, 0x7F);
    Ski_ApplySoundMode_8011F464();
    Ski_ResetBGM_8011F4E4();

    if ((D_80140348_replayOt2Buf = (s32)Ski_Alloc_8011F054(0xB000)) == 0) {
        // Called through a cast where the bytes need it: it passes no arguments to a function that takes 1.
        ((void (*)(void))Ski_Fatal_8011F598)();
    }

    D_80140344_textTpage = GetTPage(0, 0, 0x140, 0);
    D_80140366_textClut = 0x7818;
    w.rc0.x = 0x180;
    w.rc0.y = 0x1E0;
    w.rc0.w = 0x10;
    w.rc0.h = 1;
    StoreImage(&w.rc0, w.pal0);
    DrawSync(0);
    {
        s16 j, k;
        s16 *tintFrom = D_80139BB4_textClutTints;
        s16 *tintTo = D_80139BB4_textClutTints + 15;

        for (j = 1; j < 6; j++) {
            for (k = 0; k < 16; k++) {
                s16 c = *(k + w.pal0);
                if (c != 0) {
                    s32 g = c & 0x3E0, b = c & 0x7C00, r = c & 0x1F;
                    s16 l = ((r + (g >> 5) + (b >> 10)) << 5) / 94;
                    s32 rr = (tintFrom[0] * 31 + (tintTo[0] - tintFrom[0]) * l + 0xFF) >> 8;
                    s32 gg = (tintFrom[1] * 31 + (tintTo[1] - tintFrom[1]) * l + 0xFF) >> 8;
                    s32 bb = (tintFrom[2] * 31 + (tintTo[2] - tintFrom[2]) * l + 0xFF) >> 8;
                    c = rr | ((c & ~0x7FFF) | (bb << 10) | (gg << 5));
                    if (c == 0) {
                        c = 0x8000;
                    }
                }

                *(k + w.pal1) = c;
            }

            w.rc0.x += 0x10;
            LoadImage(&w.rc0, w.pal1);
            DrawSync(0);
            tintFrom += 3;
            tintTo += 3;
        }
    }

    w.rc1.x = 0x240;
    w.rc1.y = 0x1E3;
    w.rc1.w = 0x10;
    w.rc1.h = 1;
    StoreImage(&w.rc1, w.pal2);
    DrawSync(0);
    {
        s16 j, k;

        for (j = 1; j < 4; j++) {
            for (k = 0; k < 16; k++) {
                s16 c = *(k + w.pal2);
                if (c != 0) {
                    u16 r;
                    s32 ng;
                    u16 nb;
                    s32 t;
                    u32 g;
                    u32 b;
                    g = (c & 0x3E0) >> 5;
                    b = (c & 0x7C00) >> 10;
                    r = c & 0x1F;

                    switch (j) {
                    case 1:
                    default:
                        nb = r;
                        ng = g;
                        t = b + (b >> 2);
                        r = t;
                        break;
                    case 2:
                        ng = g;
                        r = b;
                        t = b + (b >> 2);
                        nb = t;
                        break;
                    }

                    if (t >= 0x20) {
                        r = 0x1F;
                    }

                    c = r | ((c & ~0x7FFF) | (nb << 10) | (ng << 5));
                }

                *(k + w.pal3) = c;
            }

            w.rc1.x += 0x10;
            LoadImage(&w.rc1, w.pal3);
            DrawSync(0);
        }
    }

    w.rc2.x = 0x180;
    w.rc2.y = 0x1F0;
    w.rc2.w = 0x10;
    w.rc2.h = 1;
    StoreImage(&w.rc2, w.pal4);
    w.rc2.x = 0x200;
    StoreImage(&w.rc2, w.pal5);
    w.rc2.x = 0x270;
    StoreImage(&w.rc2, w.pal6);
    DrawSync(0);
    {
        s16 j, k;

        for (j = 1; j < 15; j++) {
            for (k = 0; k < 16; k++) {
                u16 c0, c1;
                s16 f;
                s16 r0, g0, b0, g1, b1;

                if (j < 8) {
                    c0 = *(k + w.pal4);
                    c1 = *(k + w.pal5);
                    f = j * 32;
                } else {
                    f = ((j - 8) << 8) / 7;
                    c0 = *(k + w.pal5);
                    c1 = *(k + w.pal6);
                }

                r0 = c0 & 0x1F;
                g0 = (c0 & 0x3E0) >> 5;
                b0 = (c0 & 0x7C00) >> 10;
                g1 = (c1 & 0x3E0) >> 5;
                b1 = (c1 & 0x7C00) >> 10;
                r0 += (((c1 & 0x1F) - r0) * f) / 256;
                g0 += ((g1 - g0) * f) / 256;
                b0 += ((b1 - b0) * f) / 256;
                c0 = r0 | ((c0 & 0x8000) | (b0 << 10) | (g0 << 5));
                *(k + w.pal7) = c0;
            }

            w.rc2.x = (j << 4) + 0x180;
            LoadImage(&w.rc2, w.pal7);
            DrawSync(0);

            if (j == 8) {
                j++;
            }
        }
    }

    Ski_LoadCourse_8011FF38(-1, 0);
    VSync(0);
    D_80140502_vsyncFlags &= ~8;
    SetDispMask(0);
    Ski_ClearFrameBuffers_8011EB8C();
    Snd_SetReverbDepth_801338CC(0xF, 0xF);

    for (;;) {
        if (D_80140440_courseData != 0 && D_80140508_loadedCourse >= 0) {
            D_8014043A_course = D_80140508_loadedCourse & 0xFF;
        }

        r = Ski_RunMode_80121244(0);
        VSync(0);
        DrawSync(0);
        SetDispMask(0);
        Ski_ClearFrameBuffers_8011EB8C();
        t = r;
        if (t < 0) {
            break;
        }

        if (t != 3) {
            a = 1;
            D_8014043A_course = 0;
            D_80140380_player1Char = 0;
        } else {
            a = 2;
            D_8014043A_course = 0;
            D_80140380_player1Char = 0;
            D_801403A0_player2Char = t;
        }

        Ski_RunMode_80121244(a);
        VSync(0);
        DrawSync(0);
        SetDispMask(0);
        Ski_ClearFrameBuffers_8011EB8C();
    }

    Ski_ClearVram_8011EB08();
    Ski_PlayBGM_8011E9FC(-1);
    VSync(0x1E);
    Sound_StopAllSE_80134BE0(1);
    D_80140502_vsyncFlags = 0;
    s = (Save *)0x1F800002;
    Snd_CloseBank_801333FC(D_80140370_seBank);
    Snd_CloseBank_801333FC(D_8014037A_bgmBank);
    Snd_Shutdown_80132EC4();
    VSync(0);
    VSyncCallback((void *)D_801404E0_prevVSyncCallback);
    i = D_8014031C_optionsToSettings[D_8014040C_options & 3];
    *(u16 *)0x1F800000 = i;

    for (i = 0; i < 0x40; i++) {
        ((u16 *)s)[i] = 0;
    }

    strncpy(s, D_801399F8_saveSignature, 0xC);
    s->flags = D_8014040C_options & 0xC080;

    for (i = 0; i < 3; i++) {
        Rec *rc = &s->rec[i];
        rc->w[0] = D_80179D68_fastestLapTimes[i].seconds & 0xFFF;
        rc->w[1] = (D_80179D68_fastestLapTimes[i].ticks & 0xFFF) | ((D_801404D8_fastestLapHolders[i] & 7) << 12);
        rc->w[2] = D_80179C18_record2Times[i].seconds & 0xFFF;
        rc->w[3] = (D_80179C18_record2Times[i].ticks & 0xFFF) | ((D_801404E8_record2Holders[i] & 7) << 12);
        rc->w[4] = D_80179C38_recordTimes[i].seconds & 0xFFF;
        rc->w[5] = (D_80179C38_recordTimes[i].ticks & 0xFFF) | ((D_801404FC_recordTimeHolders[i] & 7) << 12);
        rc->w[0] |= (D_801404D0_courseRanks[i] & 0xF) << 12;
        rc->w[6] = 0;
        rc->w[7] = 0;
    }

    s->chk = 0;
    sum = 0;

    for (i = 0; i < 0x40;) {
        sum += ((u16 *)s)[i++];
    }

    s->chk = -sum;
    VSync(0);
    StopRCnt(0xF2000000);
    StopRCnt(0xF2000001);
    StopRCnt(0xF2000002);
    StopRCnt(0xF2000003);
    ResetGraph(3);
    PadStopCom();
    StopCallback();
    return 0;
}
