#include "ctx.h"
#include "skiracer.h"

typedef struct {
    s16 x, y, w, h;
} RECT;

typedef struct {
    RECT disp;
    RECT screen;
    u8 isinter, isrgb24, pad0, pad1;
} DISPENV;

typedef struct {
    u8 d[0x5C];
} DRAWENV;

typedef struct {
    u32 d[3];
} DRMODE;

typedef struct {
    u32 d[5];
} PRIM14;

typedef struct {
    s32 a;
    s16 b;
    s16 pad;
} Pair8;

typedef struct {
    u16 x, y;
} XY;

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
extern void func_8012C718(void);
extern void func_80124E78(s32);
extern void func_80124FEC(s32);
extern void func_8012D268(s32);
extern void func_801281F0(void);
extern void Ski_InitHeap_8011F5C8(void);
extern void Ski_InitCd_8011F170(void);
extern void Ski_SeedRand_8011EF70(void);
extern void Ski_InitTimeDigitTables_801017A0(void);
extern void func_8012C4F8(s32);
extern s32 func_8012C7A8(void *);
extern void Ski_VSyncCallback_8011FDFC();
extern void func_80137314(void *, void *);
extern void func_801352A0(s32, void *, s32);
extern void func_80134E54(void);
extern void func_801237D8(s32);
extern void Ski_InitStickDeadzone_8011E064(s32, s32);
extern void Ski_ClearVram_8011EB08(void);
extern void func_80127EB8(DISPENV *, s32, s32, s32, s32);
extern void func_80127DF8(DRAWENV *, s32, s32, s32, s32);
extern s32 *Ski_LoadFile_8011E4E0(void *, s32);
extern void Ski_LoadTim_8011EC00(void *, s32, s32, s32, s32);
extern void func_801251F4(s32);
extern void Ski_FreeIfSet_8011F198(void *);
extern void func_80128148(DRMODE *, s32, s32, s32, s32);
extern void func_80125858(DRAWENV *);
extern void func_8012578C(void *);
extern void func_8012515C(s32);
extern void Ski_ResetRecords_8012353C(void);
extern s32 func_80123A88(void *, void *, s32);
extern void func_80123B08(void *, void *, s32);
extern void Snd_Init_80132B98(void);
extern void Snd_SetTickRate_80133A78(s32);
extern void Snd_SetMono_80133A6C(s32);
extern void Snd_SetMasterVolume_80133BB8(s32, s32);
extern void Snd_SetReverbType_80133808(s32);
extern void Snd_SetReverbDepth_801338CC(s32, s32);
extern void Snd_SetReverbDelay_8013395C(s32);
extern void Snd_SetReverbFeedback_80133A04(s32);
extern void *Ski_Decompress_8011E748(void *, s32);
extern void Ski_Free_8011F244(void *);
extern s16 Snd_OpenBank_80133230(void *, void *, s32);
extern s16 Snd_IsDmaBusy_801333D8(void);
extern void Snd_SetSEVoiceLimit_80133764(s32);
extern void Snd_SetBankSEVolume_80133E20(s32, s32);
extern void Ski_ApplySoundMode_8011F464(void);
extern void Ski_ResetBGM_8011F4E4(void);
extern s32 Ski_Alloc_8011F054(s32);
extern void Ski_Fatal_8011F598(void);
extern s16 func_80127EF8(s32, s32, s32, s32);
extern void func_80125500(RECT *, u16 *);
extern void func_801254A0(RECT *, u16 *);
extern void Ski_LoadCourse_8011FF38(s32, s32);
extern void Ski_ClearFrameBuffers_8011EB8C(void);
extern s16 Ski_RunMode_80121244(s32);
extern void Ski_PlayBGM_8011E9FC(s32);
extern void Sound_StopAllSE_80134BE0(s32);
extern void Snd_CloseBank_801333FC(s32);
extern void Snd_Shutdown_80132EC4(void);
extern void func_801238EC(u32);
extern void func_80134E74(void);
extern void func_8012C80C(void);

extern volatile u16 D_80140502_vsyncFlags;
extern s32 D_801404E0_prevVSyncCallback;
extern s16 D_80140506;
extern s16 D_80140504;
extern s16 D_801404E4_vsyncCount;
extern u16 D_8014040C_options;
extern s16 D_80140438_frameCount;
extern s32 D_801403C0_models;
extern s32 D_80140440_courseData;
extern s32 D_801403FC_skyBuf;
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
extern s32 D_80140348_ot2Alloc;
extern s16 D_80140344_textTpage;
extern u16 D_80140366_textClut;

extern s32 D_80140354_hubMenuPack __attribute__((section(".data")));
extern s32 D_8014038C_courseSelectPack __attribute__((section(".data")));
extern s32 D_8014037C_charSelectPack __attribute__((section(".data")));

extern Pair8 D_80179C28_padAct[];
extern u8 D_80179BD0_padBufs[];
extern u8 D_80179C2A[];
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
extern XY D_80179D68_fastestLapTimes[];
// Second lap-time slot (save words 2/3), meaning not settled: see Ski_CourseSelect_8010560C.
extern XY D_80179C18_record2Times[];
// Printed under "RECORD TIME" (MINI1.EXE D_80139904_recordTimeStr): the whole-race record; save words 4/5.
extern XY D_80179C38_recordTimes[];
extern s16 D_80139BB4[];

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
    func_8012C718();
    func_80124E78(0);
    func_80124FEC(0);
    func_8012D268(1);
    func_801281F0();
    Ski_InitHeap_8011F5C8();
    Ski_InitCd_8011F170();
    Ski_SeedRand_8011EF70();
    Ski_InitTimeDigitTables_801017A0();
    func_8012C4F8(0);
    D_80140502_vsyncFlags = 0;
    D_801404E0_prevVSyncCallback = func_8012C7A8(Ski_VSyncCallback_8011FDFC);
    for (i = 0; i < 2; i++) {
        ((s32 *)D_80179C28_padAct)[i * 2] = 0x4001;
        ((s16 *)D_80179C28_padAct)[i * 4 + 2] = 0;
    }
    func_80137314(D_80179BD0_padBufs, D_80179BD0_padBufs + 0x22);
    func_801352A0(0, D_80179C2A, 2);
    func_801352A0(0x10, D_80179C2A + 8, 2);
    func_80134E54();
    func_801237D8(0);
    D_80140506 = 0;
    D_80140504 = 0;
    Ski_InitStickDeadzone_8011E064(0x30, 0x7C);
    Ski_ClearVram_8011EB08();
    func_80127EB8(&D_80179C58_dispEnvs[0], 0, 0, 0x140, 0x100);
    func_80127EB8(&D_80179C58_dispEnvs[1], 0, 0x100, 0x140, 0x100);
    func_80127DF8(&D_80179C80_drawEnvs[0], 0, 0x100, 0x140, 0x100);
    func_80127DF8(&D_80179C80_drawEnvs[1], 0, 0, 0x140, 0x100);
    D_80179C58_dispEnvs[0].screen.y = D_80179C58_dispEnvs[1].screen.y = 0x10;
    D_80179C58_dispEnvs[0].screen.h = D_80179C58_dispEnvs[1].screen.h = 0x100;
    p0 = Ski_LoadFile_8011E4E0(D_8010044C_skloadName, 0);
    Ski_LoadTim_8011EC00((u8 *)p0 + p0[0], 0x200, 0, 0x200, 0x1FE);
    Ski_LoadTim_8011EC00((u8 *)p0 + p0[1], 0x200, 0x100, 0x200, 0x1FF);
    func_801251F4(0);
    Ski_FreeIfSet_8011F198(p0);
    func_80128148(&w.dm[0], 0, 0, 0x88, 0);
    func_80128148(&w.dm[1], 0, 0, 0x8A, 0);
    func_80128148(&w.dm[2], 0, 0, 0x18, 0);
    for (i = 0; i < 2; i++) {
        func_8012C4F8(0);
        func_80125858(&D_80179C80_drawEnvs[i]);
        func_8012578C(&w.dm[0]);
        func_8012578C(&D_80139B78_loadScreenSprites[0]);
        func_8012578C(&w.dm[1]);
        func_8012578C(&D_80139B78_loadScreenSprites[1]);
        if (i != 0) {
            func_8012578C(&w.dm[2]);
            func_8012578C(&D_80139B78_loadScreenSprites[2]);
        }
    }
    func_8012C4F8(0);
    *(volatile s16 *)&D_801404E4_vsyncCount = 0;
    D_80140502_vsyncFlags = 8;
    func_8012C4F8(0);
    i = 0;
    func_8012515C(1);
    D_8014040C_options = 3;
    D_80140438_frameCount = 0;
    D_801403C0_models = 0;
    D_80140440_courseData = 0;
    D_801403FC_skyBuf = 0;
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
    if (sum == 0 && func_80123A88(s, D_801399F8_saveSignature, 0xC) == 0) {
        for (i = 0; i < 3; i++) {
            Rec *rc = &s->rec[i];
            D_801404D0_courseRanks[i] = rc->w[0] >> 12;
            D_80179D68_fastestLapTimes[i].x = rc->w[0] & 0xFFF;
            D_80179D68_fastestLapTimes[i].y = rc->w[1] & 0xFFF;
            D_801404D8_fastestLapHolders[i] = (rc->w[1] >> 12) & 7;
            D_80179C18_record2Times[i].x = rc->w[2] & 0xFFF;
            D_80179C18_record2Times[i].y = rc->w[3] & 0xFFF;
            D_801404E8_record2Holders[i] = (rc->w[3] >> 12) & 7;
            D_80179C38_recordTimes[i].x = rc->w[4] & 0xFFF;
            D_80179C38_recordTimes[i].y = rc->w[5] & 0xFFF;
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
    p = Ski_LoadFile_8011E4E0(D_8010045C_sktimName, 0);
    for (i = 0; i < (p[0] >> 2) - 1; i++) {
        void *t = Ski_Decompress_8011E748((u8 *)p + p[i], 0);
        Ski_LoadTim_8011EC00(t, -1, -1, -1, -1);
        func_801251F4(0);
        Ski_Free_8011F244(t);
    }
    Ski_FreeIfSet_8011F198(p);
    q = Ski_LoadFile_8011E4E0(D_80100468_skfixName, 0);
    D_80140510_skfix = q;
    D_801403C0_models = (s32)q + q[0];
    D_8014037C_charSelectPack = (s32)q + q[1];
    D_8014038C_courseSelectPack = (s32)q + q[2];
    D_80140354_hubMenuPack = (s32)q + q[3];
    D_8014043C_sndTables = (s32 *)((s32)q + q[4]);
    p = Ski_LoadFile_8011E4E0(D_80100474_sksndName, 0);
    size = 0x1010;
    while ((D_8014037A_bgmBank = Snd_OpenBank_80133230((u8 *)p + p[1], (u8 *)D_8014043C_sndTables + D_8014043C_sndTables[1], size)) < 0) {
    }
    while (Snd_IsDmaBusy_801333D8() != 0) {
    }
    size += p[2] - p[1];
    while ((D_80140370_seBank = Snd_OpenBank_80133230((u8 *)p + p[0], (u8 *)D_8014043C_sndTables + D_8014043C_sndTables[0], size)) < 0) {
    }
    while (Snd_IsDmaBusy_801333D8() != 0) {
    }
    Ski_FreeIfSet_8011F198(p);
    Snd_SetSEVoiceLimit_80133764(0x18);
    Snd_SetBankSEVolume_80133E20(D_80140370_seBank, 0x7F);
    Ski_ApplySoundMode_8011F464();
    Ski_ResetBGM_8011F4E4();
    if ((D_80140348_ot2Alloc = Ski_Alloc_8011F054(0xB000)) == 0) {
        Ski_Fatal_8011F598();
    }
    D_80140344_textTpage = func_80127EF8(0, 0, 0x140, 0);
    D_80140366_textClut = 0x7818;
    w.rc0.x = 0x180;
    w.rc0.y = 0x1E0;
    w.rc0.w = 0x10;
    w.rc0.h = 1;
    func_80125500(&w.rc0, w.pal0);
    func_801251F4(0);
    {
        s16 j, k;
        s16 *t0 = D_80139BB4;
        s16 *t1 = D_80139BB4 + 15;
        for (j = 1; j < 6; j++) {
            for (k = 0; k < 16; k++) {
                s16 c = *(k + w.pal0);
                if (c != 0) {
                    s32 g = c & 0x3E0, b = c & 0x7C00, r = c & 0x1F;
                    s16 l = ((r + (g >> 5) + (b >> 10)) << 5) / 94;
                    s32 rr = (t0[0] * 31 + (t1[0] - t0[0]) * l + 0xFF) >> 8;
                    s32 gg = (t0[1] * 31 + (t1[1] - t0[1]) * l + 0xFF) >> 8;
                    s32 bb = (t0[2] * 31 + (t1[2] - t0[2]) * l + 0xFF) >> 8;
                    c = rr | ((c & ~0x7FFF) | (bb << 10) | (gg << 5));
                    if (c == 0) {
                        c = 0x8000;
                    }
                }
                *(k + w.pal1) = c;
            }
            w.rc0.x += 0x10;
            func_801254A0(&w.rc0, w.pal1);
            func_801251F4(0);
            t0 += 3;
            t1 += 3;
        }
    }
    w.rc1.x = 0x240;
    w.rc1.y = 0x1E3;
    w.rc1.w = 0x10;
    w.rc1.h = 1;
    func_80125500(&w.rc1, w.pal2);
    func_801251F4(0);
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
            func_801254A0(&w.rc1, w.pal3);
            func_801251F4(0);
        }
    }
    w.rc2.x = 0x180;
    w.rc2.y = 0x1F0;
    w.rc2.w = 0x10;
    w.rc2.h = 1;
    func_80125500(&w.rc2, w.pal4);
    w.rc2.x = 0x200;
    func_80125500(&w.rc2, w.pal5);
    w.rc2.x = 0x270;
    func_80125500(&w.rc2, w.pal6);
    func_801251F4(0);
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
            func_801254A0(&w.rc2, w.pal7);
            func_801251F4(0);
            if (j == 8) {
                j++;
            }
        }
    }
    Ski_LoadCourse_8011FF38(-1, 0);
    func_8012C4F8(0);
    D_80140502_vsyncFlags &= ~8;
    func_8012515C(0);
    Ski_ClearFrameBuffers_8011EB8C();
    Snd_SetReverbDepth_801338CC(0xF, 0xF);
    for (;;) {
        if (D_80140440_courseData != 0 && D_80140508_loadedCourse >= 0) {
            D_8014043A_course = D_80140508_loadedCourse & 0xFF;
        }
        r = Ski_RunMode_80121244(0);
        func_8012C4F8(0);
        func_801251F4(0);
        func_8012515C(0);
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
        func_8012C4F8(0);
        func_801251F4(0);
        func_8012515C(0);
        Ski_ClearFrameBuffers_8011EB8C();
    }
    Ski_ClearVram_8011EB08();
    Ski_PlayBGM_8011E9FC(-1);
    func_8012C4F8(0x1E);
    Sound_StopAllSE_80134BE0(1);
    D_80140502_vsyncFlags = 0;
    s = (Save *)0x1F800002;
    Snd_CloseBank_801333FC(D_80140370_seBank);
    Snd_CloseBank_801333FC(D_8014037A_bgmBank);
    Snd_Shutdown_80132EC4();
    func_8012C4F8(0);
    func_8012C7A8((void *)D_801404E0_prevVSyncCallback);
    i = D_8014031C_optionsToSettings[D_8014040C_options & 3];
    *(u16 *)0x1F800000 = i;
    for (i = 0; i < 0x40; i++) {
        ((u16 *)s)[i] = 0;
    }
    func_80123B08(s, D_801399F8_saveSignature, 0xC);
    s->flags = D_8014040C_options & 0xC080;
    for (i = 0; i < 3; i++) {
        Rec *rc = &s->rec[i];
        rc->w[0] = D_80179D68_fastestLapTimes[i].x & 0xFFF;
        rc->w[1] = (D_80179D68_fastestLapTimes[i].y & 0xFFF) | ((D_801404D8_fastestLapHolders[i] & 7) << 12);
        rc->w[2] = D_80179C18_record2Times[i].x & 0xFFF;
        rc->w[3] = (D_80179C18_record2Times[i].y & 0xFFF) | ((D_801404E8_record2Holders[i] & 7) << 12);
        rc->w[4] = D_80179C38_recordTimes[i].x & 0xFFF;
        rc->w[5] = (D_80179C38_recordTimes[i].y & 0xFFF) | ((D_801404FC_recordTimeHolders[i] & 7) << 12);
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
    func_8012C4F8(0);
    func_801238EC(0xF2000000);
    func_801238EC(0xF2000001);
    func_801238EC(0xF2000002);
    func_801238EC(0xF2000003);
    func_80124E78(3);
    func_80134E74();
    func_8012C80C();
    return 0;
}
