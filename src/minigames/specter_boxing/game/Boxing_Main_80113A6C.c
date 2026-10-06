#include "ctx.h"
#include "boxer.h"

typedef struct {
    u8 a, b, c, d, e, f, g, h;
} Pad8;

typedef struct {
    s16 x, y, w, h;
} Rect;

typedef struct {
    s16 x, y;
} DVec;

typedef struct {
    Rect disp;
    Rect screen;
    u8 isinter, isrgb24, pad0, pad1;
} DispEnv;

typedef struct {
    Rect clip;
    s16 ofs[2];
    Rect tw;
    u16 tpage;
    u8 dtd, dfe, isbg, r0, g0, b0;
    u8 pad[0x40];
} DrawEnv;

typedef struct {
    u32 a, b, c;
} Spr;

typedef struct {
    u8 pad[0x14];
} Blk14;

typedef struct {
    u8 pad[0x40];
} Blk40;

typedef struct {
    u16 a;
    u16 b;
} Pair;

typedef struct {
    u16 h[8];
} Tex;

typedef struct {
    u8 magic[0xC];
    s16 sum;
    s16 optionsHigh;                    // high half of D_80135D04_options (bit 0x40000 = champion); scratchpad 0x1F800010
    s16 bestPunchPower;                 // D_80135D5C_bestPunchPower; scratchpad 0x1F800012
    s16 bestTrainingHits;               // D_80135D54_bestTrainingHits; scratchpad 0x1F800014
    u8 pad14[0xA];
    s16 rosterCount;                    // D_80135D18_rosterCount; scratchpad 0x1F800020
    Pair t[20];
} Save;

typedef struct {
    u8 b0;
    u8 b1;
} Msg;

extern volatile u16 D_80135E30_vsyncFlags;
extern void *D_80135E24_prevVSyncCallback;
extern s16 D_80135E2E_padStateP2;
extern s16 D_80135E2C_padState;
extern s16 D_80135D98_bufIdx;
extern volatile u16 D_80135E28_vsyncCount;
extern s16 D_80135D1C_textTpage;
extern s16 D_80135D30_textClut;
extern s32 D_80135D04_options;
extern s16 D_80135D06;
extern s16 D_80135D18_rosterCount;
extern s16 D_80135D5C_bestPunchPower;
extern s16 D_80135D54_bestTrainingHits;
extern s32 *D_80135D48_models;
extern s32 *D_80135D84_anims;
extern s32 *D_80135D24_boneData;
extern s32 *D_80135D14_bxfix;
extern s16 D_80135E20_loadedModel[2];
extern s16 D_80135E22_loadedModelP2;
extern s32 *D_80135DBC_sndHeaders;
extern s16 D_80135DC6_seBank;
extern s16 D_80135DC8_bgmBank;
extern u16 D_80135D64_timTpage;
extern u16 D_80135D58_timClut;
extern u16 D_80135D66_timImageW;
extern u16 D_80135D5A_timImageH;
extern u16 D_80135D7C_timUv0;
extern u16 D_80135D7E_timUv1;
extern u16 D_80135D80_timUv2;
extern u16 D_80135D82_timUv3;
extern u16 D_80135E48_player1Boxer;
extern s16 D_80135E4C_player2Boxer;
extern s16 D_80135E2A_cpuStrength;
extern s16 D_80135D0C_menuPadPort;
extern s16 D_80135DC2_bgmIndex;

extern Pad8 D_8016A468_padAct[];
extern u8 D_8016A46A[];
extern u8 D_8016A3A0_padBufs[];
extern DispEnv D_8016A478_dispEnvs[];
extern DrawEnv D_8016A4D0_drawEnvs[];
extern u32 D_801473D0_hudOts[][0x10];
extern u32 D_801477A0_ots[][2][0x400];
extern Blk14 D_8012EE7C_loadScreenSprites[];
extern Blk40 D_8016A3E8_drawEnvPrims[];
extern Spr D_8016A4A0_splitDrawAreas[][2];
extern Spr D_8016A588_splitDrawOffsets[][2];
extern u8 D_8012ED2C_saveMagic[];
extern s16 D_80135E78_roster[];
extern s16 D_80135E50_bestKoTimes[];
extern u16 D_8012ECA4_texTpageBits[];
extern Tex D_80135EA0_textures[];
extern Boxer D_80146380_boxers[];
extern Msg D_8012EE60_bxsaruRecord[];
extern u8 D_8014B7A0_boxerModelBufs[][0x7400];
extern char D_80100060_bxloadName[];
extern char D_80100070_bxtimName[];
extern char D_8010007C_bxsndfName[];
extern char D_8010008C_bxsndName[];
extern char D_80100098_bxfixName[];

extern void Boxing_VSyncCallback_80113888(void);
extern void Gcc_main_80100CB8(void);
extern void func_80120BF8(void);
extern void func_80119368(s32);
extern void func_801194DC(s32);
extern void func_80121748(s32);
extern void func_8011C510(void);
extern void Boxing_InitHeap_80111D90(void);
extern void Boxing_InitCd_80111EC4(void);
extern void *func_80120C88(void *);
extern void func_8012B7F4(void *, void *);
extern void func_80129780(s32, void *, s32);
extern void func_80129334(void);
extern void func_801184B8(s32);
extern void func_8011C368(DispEnv *, s32, s32, s32, s32);
extern void func_8011C2A8(DrawEnv *, s32, s32, s32, s32);
extern void func_80119B08(void *, s32);
extern void Boxing_ClearVram_80111970(void);
extern u8 *Boxing_LoadFile_801112FC(void *, void *);
extern void Boxing_LoadTim_801107AC(void *, s32, s32, s32, s32);
extern void func_801196E4(s32);
extern void Boxing_Free_80111EF0(void *);
extern void func_8011C468(void *, s32, s32, s32, s32);
extern void func_801209D8(s32);
extern void func_80119D48(DrawEnv *);
extern void func_80119C7C(void *);
extern void func_8011964C(s32);
extern void func_8011A530(void *, DrawEnv *);
extern void func_8011A470(void *, Rect *);
extern void func_8011A4F0(void *, DVec *);
extern void Boxing_ResetRecords_801139A4(void);
extern s32 func_80118868(void *, void *, s32);
extern void func_801188E8(void *, void *, s32);
extern void Boxing_ApplySoundMode_8011218C(void);
extern void Snd_Init_80127078(void);
extern void Snd_SetTickRate_80127F58(s32);
extern void Snd_SetMono_80127F4C(s32);
extern void Snd_SetMasterVolume_80128098(s32, s32);
extern void Snd_SetBankSEVolume_80128300(s32, s32);
extern void Snd_SetReverbType_80127CE8(s32);
extern void Snd_SetReverbDepth_80127DAC(s32, s32);
extern void Snd_SetReverbDelay_80127E3C(s32);
extern void Snd_SetReverbFeedback_80127EE4(s32);
extern s16 Snd_OpenBank_80127710(void *, void *, s32);
extern s16 Snd_IsDmaBusy_801278B8(void);
extern void Snd_SetSEVoiceLimit_80127C44(s32);
extern void Boxing_ResetBgm_80112208(void);
extern void Boxing_InitStickTables_80110E80(s32, s32);
extern void Boxing_PlayBgm_8011187C(s32);
extern s16 Boxing_RunGame_80116FCC(s32);
extern void Boxing_ClearScreen_801119F4(void);
extern s32 Boxing_Rand_80111D38(void);
extern void Boxing_PlaySE_80112038(s32);
extern void Boxing_StopCrowdNoise_801104EC(void);
extern void Boxing_ResetModeSelect_801107A0(void);
extern s16 Boxing_ModeSelect_8010F348(s32);
extern s16 Boxing_Championship_801179EC(void);
extern void Boxing_VsMode_80117D7C(void);
extern void Boxing_Training_80117E3C(void);
extern void Boxing_AdviceScreen_8010FAD8(void);
extern void Sound_StopAllSE_801290C0(s32);
extern void Snd_CloseBank_801278DC(s32);
extern void Snd_Shutdown_801273A4(void);
extern void func_801185CC(s32);
extern void func_80129354(void);
extern void func_80120CEC(void);

static inline void setbank(s16 i, s16 v) {
    if (D_80135E20_loadedModel[i] != v) {
        D_80135E20_loadedModel[i] = v;
        D_8012EE60_bxsaruRecord[0].b0 = 0;
        D_8012EE60_bxsaruRecord[0].b1 = v;
        Boxing_LoadFile_801112FC(D_8012EE60_bxsaruRecord, D_8014B7A0_boxerModelBufs[i]);
    }
}

s32 Boxing_Main_80113A6C(void) {
    Spr s[3];
    Rect r;
    DVec v;
    s16 i;
    s32 *p;
    s32 *p1;
    Save *sv;
    s16 sum;
    u32 flags;
    s16 ret;
    s16 st;
    s16 r2;
    s16 prev;
    s16 a;
    s16 b;
    s32 x;
    u16 c;
    s32 *q;
    s32 a0v, a1v, a2v;
    DrawEnv *d;
    Boxer *e;
    s16 t;
    s16 m;
    u32 m32;

    Gcc_main_80100CB8();
    func_80120BF8();
    func_80119368(0);
    func_801194DC(0);
    func_80121748(1);
    func_8011C510();
    Boxing_InitHeap_80111D90();
    Boxing_InitCd_80111EC4();
    D_80135E30_vsyncFlags = 0;
    D_80135E24_prevVSyncCallback = func_80120C88(Boxing_VSyncCallback_80113888);
    for (i = 0; i < 2; i++) {
        D_8016A468_padAct[i].a = 1;
        D_8016A468_padAct[i].b = 0x40;
        D_8016A468_padAct[i].c = 0;
        D_8016A468_padAct[i].d = 0;
        D_8016A468_padAct[i].e = 0;
        D_8016A468_padAct[i].f = 0;
    }
    func_8012B7F4(D_8016A3A0_padBufs, D_8016A3A0_padBufs + 0x22);
    func_80129780(0, D_8016A46A, 2);
    func_80129780(0x10, D_8016A46A + 8, 2);
    func_80129334();
    func_801184B8(0);
    D_80135E2E_padStateP2 = 0;
    D_80135E2C_padState = 0;
    func_8011C368(&D_8016A478_dispEnvs[0], 0, 0, 0x140, 0x100);
    func_8011C368(&D_8016A478_dispEnvs[1], 0, 0x100, 0x140, 0x100);
    func_8011C2A8(&D_8016A4D0_drawEnvs[0], 0, 0x100, 0x140, 0x100);
    func_8011C2A8(&D_8016A4D0_drawEnvs[1], 0, 0, 0x140, 0x100);
    D_8016A478_dispEnvs[1].screen.y = 0x10;
    D_8016A478_dispEnvs[0].screen.y = 0x10;
    D_8016A478_dispEnvs[1].screen.h = 0x100;
    D_8016A478_dispEnvs[0].screen.h = 0x100;
    D_8016A4D0_drawEnvs[1].isbg = 0;
    D_8016A4D0_drawEnvs[0].isbg = 0;
    D_80135D98_bufIdx = 0;
    for (i = 0; i < 2; i++) {
        func_80119B08(D_801473D0_hudOts[i], 0x10);
        func_80119B08(D_801477A0_ots[i][0], 0x400);
        func_80119B08(D_801477A0_ots[i][1], 0x400);
    }
    Boxing_ClearVram_80111970();
    p1 = (s32 *)Boxing_LoadFile_801112FC(D_80100060_bxloadName, 0);
    Boxing_LoadTim_801107AC((u8 *)p1 + p1[0], 0x200, 0, 0x200, 0x1FE);
    Boxing_LoadTim_801107AC((u8 *)p1 + p1[1], 0x200, 0x100, 0x200, 0x1FF);
    func_801196E4(0);
    Boxing_Free_80111EF0(p1);
    func_8011C468(&s[0], 0, 0, 0x108, 0);
    func_8011C468(&s[1], 0, 0, 0x10C, 0);
    func_8011C468(&s[2], 0, 0, 0x18, 0);
    for (i = 0; i < 2; i++) {
        func_801209D8(0);
        func_80119D48(&D_8016A4D0_drawEnvs[i]);
        func_80119C7C(&s[0]);
        func_80119C7C(&D_8012EE7C_loadScreenSprites[0]);
        func_80119C7C(&s[1]);
        func_80119C7C(&D_8012EE7C_loadScreenSprites[1]);
        if (i != 0) {
            func_80119C7C(&s[2]);
            func_80119C7C(&D_8012EE7C_loadScreenSprites[2]);
        }
    }
    func_801209D8(0);
    D_80135E28_vsyncCount = 0;
    D_80135E30_vsyncFlags = 8;
    func_801209D8(0);
    i = 0;
    func_8011964C(1);
    D_80135D1C_textTpage = 5;
    D_80135D30_textClut = 0x783C;
    for (; i < 2; i++) {
        d = &D_8016A4D0_drawEnvs[i];
        func_8011A530(&D_8016A3E8_drawEnvPrims[i], d);
        r.y = d->clip.y;
        r.h = d->clip.h;
        r.x = d->clip.x;
        r.w = d->clip.w / 2;
        func_8011A470(&D_8016A4A0_splitDrawAreas[i][0], &r);
        r.x += d->clip.w / 2;
        func_8011A470(&D_8016A4A0_splitDrawAreas[i][1], &r);
        v.x = d->ofs[0] - 0x50;
        v.y = d->ofs[1];
        func_8011A4F0(&D_8016A588_splitDrawOffsets[i][0], &v);
        v.x = d->ofs[0] + 0x50;
        func_8011A4F0(&D_8016A588_splitDrawOffsets[i][1], &v);
    }
    D_80135D04_options = 0x10003;
    Boxing_ResetRecords_801139A4();
    sv = (Save *)0x1F800002;
    i = m = 0;
    flags = *(u16 *)0x1F800000;
    while (i < 0x40) {
        m += ((u16 *)sv)[i++];
    }
    if (m == 0 && func_80118868(sv, D_8012ED2C_saveMagic, 0xC) == 0) {
        D_80135D18_rosterCount = sv->rosterCount;
        for (i = 0; i < 20; i++) {
            D_80135E78_roster[i] = ((Pair *)sv)[i + 8].a;
            D_80135E50_bestKoTimes[i] = ((Pair *)sv)[i + 8].b;
        }
        D_80135D5C_bestPunchPower = sv->bestPunchPower;
        D_80135D54_bestTrainingHits = sv->bestTrainingHits;
        flags = (flags & 0xFFFF) | (sv->optionsHigh << 16);
    } else {
        m32 = flags & 0xFFFF;
        if (flags & 2) {
            m32 |= 0x10000;
        }
        flags = m32;
    }
    D_80135D04_options = flags;
    Boxing_ApplySoundMode_8011218C();
    Snd_Init_80127078();
    Snd_SetTickRate_80127F58(1);
    Snd_SetMono_80127F4C(0);
    Snd_SetMasterVolume_80128098(0x7F, 0x7F);
    Snd_SetBankSEVolume_80128300(0x7F, 0x7F);
    Snd_SetReverbType_80127CE8(4);
    Snd_SetReverbDepth_80127DAC(0, 0);
    Snd_SetReverbDelay_80127E3C(0);
    Snd_SetReverbFeedback_80127EE4(0);
    p = (s32 *)Boxing_LoadFile_801112FC(D_80100070_bxtimName, 0);
    for (i = 0; i < p[0] / 4; i++) {
        if (p[i] != p[i + 1]) {
            Boxing_LoadTim_801107AC((u8 *)p + p[i], -1, -1, -1, -1);
            if (i < 0x24) {
                D_80135EA0_textures[i].h[0] = D_80135D64_timTpage | D_8012ECA4_texTpageBits[i];
                D_80135EA0_textures[i].h[1] = D_80135D58_timClut;
                D_80135EA0_textures[i].h[2] = D_80135D66_timImageW;
                D_80135EA0_textures[i].h[3] = D_80135D5A_timImageH;
                D_80135EA0_textures[i].h[4] = D_80135D7C_timUv0;
                D_80135EA0_textures[i].h[5] = D_80135D7E_timUv1;
                D_80135EA0_textures[i].h[6] = D_80135D80_timUv2;
                D_80135EA0_textures[i].h[7] = D_80135D82_timUv3;
            }
        }
    }
    Boxing_Free_80111EF0(p);
    D_80135DBC_sndHeaders = (s32 *)Boxing_LoadFile_801112FC(D_8010007C_bxsndfName, 0);
    x = 0x1010;
    p = (s32 *)Boxing_LoadFile_801112FC(D_8010008C_bxsndName, 0);
    do {
        D_80135DC6_seBank = Snd_OpenBank_80127710((u8 *)p + p[0], (u8 *)D_80135DBC_sndHeaders + D_80135DBC_sndHeaders[0], x);
    } while (D_80135DC6_seBank < 0);
    while (Snd_IsDmaBusy_801278B8() != 0);
    x += p[1] - p[0];
    do {
        D_80135DC8_bgmBank = Snd_OpenBank_80127710((u8 *)p + p[1], (u8 *)D_80135DBC_sndHeaders + D_80135DBC_sndHeaders[1], x);
    } while (D_80135DC8_bgmBank < 0);
    while (Snd_IsDmaBusy_801278B8() != 0);
    Boxing_Free_80111EF0(p);
    Snd_SetSEVoiceLimit_80127C44(0x10);
    Snd_SetBankSEVolume_80128300(D_80135DC6_seBank, 0x7F);
    Boxing_ApplySoundMode_8011218C();
    D_80135E30_vsyncFlags |= 2;
    Boxing_ResetBgm_80112208();
    q = (s32 *)Boxing_LoadFile_801112FC(D_80100098_bxfixName, 0);
    D_80135D14_bxfix = (s32 *)q;
    D_80135D48_models = (s32 *)((u8 *)q + q[0]);
    D_80135D84_anims = (s32 *)((u8 *)q + q[1]);
    D_80135D24_boneData = (s32 *)((u8 *)q + q[2]);
    D_80135E22_loadedModelP2 = -1;
    D_80135E20_loadedModel[0] = -1;
    Boxing_InitStickTables_80110E80(0x30, 0x40);
    Snd_SetReverbDepth_80127DAC(0x14, 0x14);
    D_80146380_boxers[0].id = 0;
    setbank(0, 0);
    D_80146380_boxers[1].id = 1;
    setbank(1, 1);
    D_80135E48_player1Boxer = 0;
    D_80135E4C_player2Boxer = 1;
    D_80135E2A_cpuStrength = 0;
    D_80135D0C_menuPadPort = 0;
    func_801209D8(0);
    D_80135E30_vsyncFlags &= ~8;
    func_8011964C(0);
    for (;;) {
        if (D_80135DC2_bgmIndex != 1) {
            Boxing_PlayBgm_8011187C(1);
        }
        ret = Boxing_RunGame_80116FCC(0x6000);
        if (ret == 0) {
            func_801209D8(0);
            Boxing_ClearScreen_801119F4();
            prev = -1;
            a = D_80146380_boxers[0].id;
            b = D_80146380_boxers[1].id;
            for (i = 0; i < 2; i++) {
                do {
                    m = D_80135E78_roster[(Boxing_Rand_80111D38() & 0xFFF) % D_80135D18_rosterCount];
                } while (m == prev || m == a || m == b);
                prev = m;
                D_80146380_boxers[i].id = prev;
            }
            continue;
        }
        if (ret < 0) {
            break;
        }
        Boxing_PlaySE_80112038(3);
        Boxing_StopCrowdNoise_801104EC();
        func_8011964C(0);
        Boxing_ClearScreen_801119F4();
        // do/while (0): the extra loop level shifts register allocation (s6/s7); needed for the byte match
        do {
        switch (ret) {
        case 0x100:
            Boxing_ResetModeSelect_801107A0();
            st = 0;
            for (;;) {
                r2 = Boxing_ModeSelect_8010F348(st);
                func_8011964C(0);
                st = -1;
                Boxing_ClearScreen_801119F4();
                switch (r2) {
                case 0:
                    if (Boxing_Championship_801179EC() != 0) {
                        st = 0;
                    }
                    break;
                case 1:
                    if (D_80135E2E_padStateP2 == 2) {
                        Boxing_VsMode_80117D7C();
                        st = 0;
                    }
                    break;
                case 2:
                    Boxing_Training_80117E3C();
                    st = 0;
                    break;
                case 3:
                    t = D_80135E20_loadedModel[0];
                    m = t;
                    if ((u16)m >= 40) {
                        m = D_80135E48_player1Boxer;
                    }
                    if (t != m) {
                        D_80135E20_loadedModel[0] = m;
                        D_8012EE60_bxsaruRecord[0].b0 = 0;
                        D_8012EE60_bxsaruRecord[0].b1 = m;
                        Boxing_LoadFile_801112FC(D_8012EE60_bxsaruRecord, D_8014B7A0_boxerModelBufs[0]);
                    }
                    Boxing_AdviceScreen_8010FAD8();
                    st = 1;
                    break;
                }
                if (st < 0) {
                    break;
                }
                func_8011964C(0);
                Boxing_ClearScreen_801119F4();
            }
            break;
        case 0x400:
            Boxing_ResetRecords_801139A4();
            break;
        }
        } while (0);
    }
    Boxing_ClearVram_80111970();
    Boxing_PlayBgm_8011187C(-1);
    func_801209D8(0x1E);
    Sound_StopAllSE_801290C0(1);
    D_80135E30_vsyncFlags = 0;
    Snd_CloseBank_801278DC(D_80135DC6_seBank);
    Snd_CloseBank_801278DC(D_80135DC8_bgmBank);
    sv = (Save *)0x1F800002;
    Snd_Shutdown_801273A4();
    Boxing_Free_80111EF0(D_80135DBC_sndHeaders);
    func_801209D8(10);
    func_80120C88(D_80135E24_prevVSyncCallback);
    *(u16 *)0x1F800000 = D_80135D04_options;
    for (i = 0; i < 0x40; i++) {
        ((u16 *)sv)[i] = 0;
    }
    func_801188E8(sv, D_8012ED2C_saveMagic, 0xC);
    sv->optionsHigh = D_80135D04_options >> 16;
    sv->rosterCount = D_80135D18_rosterCount;
    sv->bestPunchPower = D_80135D5C_bestPunchPower;
    sv->bestTrainingHits = D_80135D54_bestTrainingHits;
    for (i = 0; i < 20; i++) {
        ((Pair *)sv)[i + 8].a = D_80135E78_roster[i];
        ((Pair *)sv)[i + 8].b = D_80135E50_bestKoTimes[i];
    }
    sv->sum = 0;
    i = m = 0;
    while (i < 0x40) {
        m += ((u16 *)sv)[i++];
    }
    sv->sum = -m;
    func_801209D8(0);
    func_801185CC(0xF2000000);
    func_801185CC(0xF2000001);
    func_801185CC(0xF2000002);
    func_801185CC(0xF2000003);
    func_80119368(3);
    func_80129354();
    func_80120CEC();
    return 0;
}
