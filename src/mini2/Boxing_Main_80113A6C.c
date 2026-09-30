#include "ctx.h"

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
    s16 unkE;
    s16 unk10;
    s16 unk12;
    u8 pad14[0xA];
    s16 unk1E;
    Pair t[20];
} Save;

typedef struct {
    u8 pad0[0x3A2];
    s16 unk3A2;
    u8 pad3A4[0x828 - 0x3A4];
} Ent;

typedef struct {
    u8 b0;
    u8 b1;
} Msg;

extern volatile u16 D_800BCF2C;
extern void *D_800BCF20;
extern s16 D_800BCF2A;
extern s16 D_800BCF28;
extern s16 D_800BCE94;
extern volatile u16 D_800BCF24;
extern s16 D_800BCE18;
extern s16 D_800BCE2C;
extern s32 D_800BCE00;
extern s16 D_800BCE02;
extern s16 D_800BCE14;
extern s16 D_800BCE58;
extern s16 D_800BCE50;
extern s32 *D_800BCE44;
extern s32 *D_800BCE80;
extern s32 *D_800BCE20;
extern s32 *D_800BCE10;
extern s16 D_800BCF1C[2];
extern s16 D_800BCF1E;
extern s32 *D_800BCEB8;
extern s16 D_800BCEC2;
extern s16 D_800BCEC4;
extern u16 D_800BCE60;
extern u16 D_800BCE54;
extern u16 D_800BCE62;
extern u16 D_800BCE56;
extern u16 D_800BCE78;
extern u16 D_800BCE7A;
extern u16 D_800BCE7C;
extern u16 D_800BCE7E;
extern u16 D_800BCF44;
extern s16 D_800BCF48;
extern s16 D_800BCF26;
extern s16 D_800BCE08;
extern s16 D_800BCEBE;

extern Pad8 D_8016A468[];
extern u8 D_8016A46A[];
extern u8 D_8016A3A0[];
extern DispEnv D_8016A478[];
extern DrawEnv D_8016A4D0[];
extern u32 D_801473D0[][0x10];
extern u32 D_801477A0[][2][0x400];
extern Blk14 D_8012EE7C[];
extern Blk40 D_8016A3E8[];
extern Spr D_8016A4A0[][2];
extern Spr D_8016A588[][2];
extern u8 D_8012ED2C[];
extern s16 D_80135E78[];
extern s16 D_80135E50[];
extern u16 D_8012ECA4[];
extern Tex D_80135EA0[];
extern Ent D_80146380[];
extern Msg D_8012EE60[];
extern u8 D_8014B7A0[][0x7400];
extern char D_80100060[];
extern char D_80100070[];
extern char D_8010007C[];
extern char D_8010008C[];
extern char D_80100098[];

extern void Boxing_VSyncCallback_80113888(void);
extern void func_80100CB8(void);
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
    if (D_800BCF1C[i] != v) {
        D_800BCF1C[i] = v;
        D_8012EE60[0].b0 = 0;
        D_8012EE60[0].b1 = v;
        Boxing_LoadFile_801112FC(D_8012EE60, D_8014B7A0[i]);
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
    Ent *e;
    s16 t;
    s16 m;
    u32 m32;

    func_80100CB8();
    func_80120BF8();
    func_80119368(0);
    func_801194DC(0);
    func_80121748(1);
    func_8011C510();
    Boxing_InitHeap_80111D90();
    Boxing_InitCd_80111EC4();
    D_800BCF2C = 0;
    D_800BCF20 = func_80120C88(Boxing_VSyncCallback_80113888);
    for (i = 0; i < 2; i++) {
        D_8016A468[i].a = 1;
        D_8016A468[i].b = 0x40;
        D_8016A468[i].c = 0;
        D_8016A468[i].d = 0;
        D_8016A468[i].e = 0;
        D_8016A468[i].f = 0;
    }
    func_8012B7F4(D_8016A3A0, D_8016A3A0 + 0x22);
    func_80129780(0, D_8016A46A, 2);
    func_80129780(0x10, D_8016A46A + 8, 2);
    func_80129334();
    func_801184B8(0);
    D_800BCF2A = 0;
    D_800BCF28 = 0;
    func_8011C368(&D_8016A478[0], 0, 0, 0x140, 0x100);
    func_8011C368(&D_8016A478[1], 0, 0x100, 0x140, 0x100);
    func_8011C2A8(&D_8016A4D0[0], 0, 0x100, 0x140, 0x100);
    func_8011C2A8(&D_8016A4D0[1], 0, 0, 0x140, 0x100);
    D_8016A478[1].screen.y = 0x10;
    D_8016A478[0].screen.y = 0x10;
    D_8016A478[1].screen.h = 0x100;
    D_8016A478[0].screen.h = 0x100;
    D_8016A4D0[1].isbg = 0;
    D_8016A4D0[0].isbg = 0;
    D_800BCE94 = 0;
    for (i = 0; i < 2; i++) {
        func_80119B08(D_801473D0[i], 0x10);
        func_80119B08(D_801477A0[i][0], 0x400);
        func_80119B08(D_801477A0[i][1], 0x400);
    }
    Boxing_ClearVram_80111970();
    p1 = (s32 *)Boxing_LoadFile_801112FC(D_80100060, 0);
    Boxing_LoadTim_801107AC((u8 *)p1 + p1[0], 0x200, 0, 0x200, 0x1FE);
    Boxing_LoadTim_801107AC((u8 *)p1 + p1[1], 0x200, 0x100, 0x200, 0x1FF);
    func_801196E4(0);
    Boxing_Free_80111EF0(p1);
    func_8011C468(&s[0], 0, 0, 0x108, 0);
    func_8011C468(&s[1], 0, 0, 0x10C, 0);
    func_8011C468(&s[2], 0, 0, 0x18, 0);
    for (i = 0; i < 2; i++) {
        func_801209D8(0);
        func_80119D48(&D_8016A4D0[i]);
        func_80119C7C(&s[0]);
        func_80119C7C(&D_8012EE7C[0]);
        func_80119C7C(&s[1]);
        func_80119C7C(&D_8012EE7C[1]);
        if (i != 0) {
            func_80119C7C(&s[2]);
            func_80119C7C(&D_8012EE7C[2]);
        }
    }
    func_801209D8(0);
    D_800BCF24 = 0;
    D_800BCF2C = 8;
    func_801209D8(0);
    i = 0;
    func_8011964C(1);
    D_800BCE18 = 5;
    D_800BCE2C = 0x783C;
    for (; i < 2; i++) {
        d = &D_8016A4D0[i];
        func_8011A530(&D_8016A3E8[i], d);
        r.y = d->clip.y;
        r.h = d->clip.h;
        r.x = d->clip.x;
        r.w = d->clip.w / 2;
        func_8011A470(&D_8016A4A0[i][0], &r);
        r.x += d->clip.w / 2;
        func_8011A470(&D_8016A4A0[i][1], &r);
        v.x = d->ofs[0] - 0x50;
        v.y = d->ofs[1];
        func_8011A4F0(&D_8016A588[i][0], &v);
        v.x = d->ofs[0] + 0x50;
        func_8011A4F0(&D_8016A588[i][1], &v);
    }
    D_800BCE00 = 0x10003;
    Boxing_ResetRecords_801139A4();
    sv = (Save *)0x1F800002;
    i = m = 0;
    flags = *(u16 *)0x1F800000;
    while (i < 0x40) {
        m += ((u16 *)sv)[i++];
    }
    if (m == 0 && func_80118868(sv, D_8012ED2C, 0xC) == 0) {
        D_800BCE14 = sv->unk1E;
        for (i = 0; i < 20; i++) {
            D_80135E78[i] = ((Pair *)sv)[i + 8].a;
            D_80135E50[i] = ((Pair *)sv)[i + 8].b;
        }
        D_800BCE58 = sv->unk10;
        D_800BCE50 = sv->unk12;
        flags = (flags & 0xFFFF) | (sv->unkE << 16);
    } else {
        m32 = flags & 0xFFFF;
        if (flags & 2) {
            m32 |= 0x10000;
        }
        flags = m32;
    }
    D_800BCE00 = flags;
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
    p = (s32 *)Boxing_LoadFile_801112FC(D_80100070, 0);
    for (i = 0; i < p[0] / 4; i++) {
        if (p[i] != p[i + 1]) {
            Boxing_LoadTim_801107AC((u8 *)p + p[i], -1, -1, -1, -1);
            if (i < 0x24) {
                D_80135EA0[i].h[0] = D_800BCE60 | D_8012ECA4[i];
                D_80135EA0[i].h[1] = D_800BCE54;
                D_80135EA0[i].h[2] = D_800BCE62;
                D_80135EA0[i].h[3] = D_800BCE56;
                D_80135EA0[i].h[4] = D_800BCE78;
                D_80135EA0[i].h[5] = D_800BCE7A;
                D_80135EA0[i].h[6] = D_800BCE7C;
                D_80135EA0[i].h[7] = D_800BCE7E;
            }
        }
    }
    Boxing_Free_80111EF0(p);
    D_800BCEB8 = (s32 *)Boxing_LoadFile_801112FC(D_8010007C, 0);
    x = 0x1010;
    p = (s32 *)Boxing_LoadFile_801112FC(D_8010008C, 0);
    do {
        D_800BCEC2 = Snd_OpenBank_80127710((u8 *)p + p[0], (u8 *)D_800BCEB8 + D_800BCEB8[0], x);
    } while (D_800BCEC2 < 0);
    while (Snd_IsDmaBusy_801278B8() != 0);
    x += p[1] - p[0];
    do {
        D_800BCEC4 = Snd_OpenBank_80127710((u8 *)p + p[1], (u8 *)D_800BCEB8 + D_800BCEB8[1], x);
    } while (D_800BCEC4 < 0);
    while (Snd_IsDmaBusy_801278B8() != 0);
    Boxing_Free_80111EF0(p);
    Snd_SetSEVoiceLimit_80127C44(0x10);
    Snd_SetBankSEVolume_80128300(D_800BCEC2, 0x7F);
    Boxing_ApplySoundMode_8011218C();
    D_800BCF2C |= 2;
    Boxing_ResetBgm_80112208();
    q = (s32 *)Boxing_LoadFile_801112FC(D_80100098, 0);
    D_800BCE10 = (s32 *)q;
    D_800BCE44 = (s32 *)((u8 *)q + q[0]);
    D_800BCE80 = (s32 *)((u8 *)q + q[1]);
    D_800BCE20 = (s32 *)((u8 *)q + q[2]);
    D_800BCF1E = -1;
    D_800BCF1C[0] = -1;
    Boxing_InitStickTables_80110E80(0x30, 0x40);
    Snd_SetReverbDepth_80127DAC(0x14, 0x14);
    D_80146380[0].unk3A2 = 0;
    setbank(0, 0);
    D_80146380[1].unk3A2 = 1;
    setbank(1, 1);
    D_800BCF44 = 0;
    D_800BCF48 = 1;
    D_800BCF26 = 0;
    D_800BCE08 = 0;
    func_801209D8(0);
    D_800BCF2C &= ~8;
    func_8011964C(0);
    for (;;) {
        if (D_800BCEBE != 1) {
            Boxing_PlayBgm_8011187C(1);
        }
        ret = Boxing_RunGame_80116FCC(0x6000);
        if (ret == 0) {
            func_801209D8(0);
            Boxing_ClearScreen_801119F4();
            prev = -1;
            a = D_80146380[0].unk3A2;
            b = D_80146380[1].unk3A2;
            for (i = 0; i < 2; i++) {
                do {
                    m = D_80135E78[(Boxing_Rand_80111D38() & 0xFFF) % D_800BCE14];
                } while (m == prev || m == a || m == b);
                prev = m;
                D_80146380[i].unk3A2 = prev;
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
                    if (D_800BCF2A == 2) {
                        Boxing_VsMode_80117D7C();
                        st = 0;
                    }
                    break;
                case 2:
                    Boxing_Training_80117E3C();
                    st = 0;
                    break;
                case 3:
                    t = D_800BCF1C[0];
                    m = t;
                    if ((u16)m >= 40) {
                        m = D_800BCF44;
                    }
                    if (t != m) {
                        D_800BCF1C[0] = m;
                        D_8012EE60[0].b0 = 0;
                        D_8012EE60[0].b1 = m;
                        Boxing_LoadFile_801112FC(D_8012EE60, D_8014B7A0[0]);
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
    D_800BCF2C = 0;
    Snd_CloseBank_801278DC(D_800BCEC2);
    Snd_CloseBank_801278DC(D_800BCEC4);
    sv = (Save *)0x1F800002;
    Snd_Shutdown_801273A4();
    Boxing_Free_80111EF0(D_800BCEB8);
    func_801209D8(10);
    func_80120C88(D_800BCF20);
    *(u16 *)0x1F800000 = D_800BCE00;
    for (i = 0; i < 0x40; i++) {
        ((u16 *)sv)[i] = 0;
    }
    func_801188E8(sv, D_8012ED2C, 0xC);
    sv->unkE = D_800BCE00 >> 16;
    sv->unk1E = D_800BCE14;
    sv->unk10 = D_800BCE58;
    sv->unk12 = D_800BCE50;
    for (i = 0; i < 20; i++) {
        ((Pair *)sv)[i + 8].a = D_80135E78[i];
        ((Pair *)sv)[i + 8].b = D_80135E50[i];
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
