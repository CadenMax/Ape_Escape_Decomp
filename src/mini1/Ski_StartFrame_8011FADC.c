#include "ctx.h"

typedef struct {
    u8 unk0;
    u8 unk1;
    u8 unk2;
    u8 unk3;
    u8 pad4[4];
} E8;

typedef struct {
    s16 hdr;
    u8 b2;
    u8 b3;
    u8 b4;
    u8 b5;
    u8 b6;
    u8 b7;
    u8 pad8[0x1A];
} Pad;

typedef struct {
    u8 b[0x14];
} DispEnv;

typedef struct {
    u8 b[0x5C];
} DrawEnv;

extern volatile u16 D_800BCFCA;
extern s16 D_800BCE98;
extern u8 *D_800BCE6C;
extern u8 *D_800BCE08;
extern u8 *D_800BCEE0[2];
extern u16 D_800BCEC0;
extern s16 D_800BCEB8[2];
extern s16 D_800BCEBC[2];
extern s16 D_800BCECC[2];
extern s16 D_800BCED0[2];
extern s16 D_800BCFC0[2];
extern s16 D_800BCE8C;
extern s16 D_800BCE8E;
extern u32 D_800BCE70;
extern u32 D_800BCE78;
extern u32 D_800BCF18;
extern u32 D_800BCF1C;
extern u32 D_800BCE5C;
extern u32 D_800BCEFC;
extern volatile u16 D_800BCFAC;
extern u8 D_80142C28[][0x1100];
extern Pad D_80179BD0[];
extern E8 D_80179C28[];
extern DispEnv D_80179C58[];
extern DrawEnv D_80179C80[];
extern void func_8012C4F8(s32);
extern void func_80125618(u8 *, s32);
extern void Ski_ApplyStickDeadzone_8011E304(s32, s32);
extern s32 func_801251F4(s32);
extern void func_80125A24(DispEnv *);
extern void func_80125858(DrawEnv *);
extern void func_801257E8(u8 *);
extern void Ski_StepBGMFade_8011F500(void);
extern void Snd_Tick_8012D298(void);

// Pressed-button masks: D_800BCE70/D_800BCF18 for pad 1, D_800BCE78/D_800BCF1C for pad 2, D_800BCE5C/D_800BCEFC combined (held/new). Stick-as-dpad when arg0 != 0.
void Ski_StartFrame_8011FADC(s16 arg0) {
    s16 i;
    s32 k;
    s32 v;
    u32 b;
    u32 old;

    D_800BCFCA |= 5;
    while (D_800BCFCA & 4) {
        func_8012C4F8(0);
    }
    D_800BCE98 = (D_800BCE98 ^ 1) & 1;
    D_800BCE6C = D_80142C28[D_800BCE98];
    D_800BCE08 = D_800BCEE0[D_800BCE98];
    func_80125618(D_800BCE6C, 0x440);
    if (D_800BCEC0 & 0x400) {
        func_80125618(D_800BCE08, 0x440);
    }
    D_80179C28[0].unk2 = 0;
    D_80179C28[0].unk3 = 0;
    D_80179C28[1].unk2 = 0;
    D_80179C28[1].unk3 = 0;
    D_800BCFCA &= 0xFFFA;
    for (i = 0; i < 2; i++) {
        if (D_800BCFC0[i] != 2 || (D_80179BD0[i].hdr & 0xF0FF) != 0x7000) {
            D_80179BD0[i].b2 = D_80179BD0[i].b3 = 0xFF;
            D_800BCEB8[i] = D_800BCEBC[i] = D_800BCECC[i] = D_800BCED0[i] = 0;
        } else {
            Ski_ApplyStickDeadzone_8011E304(D_80179BD0[i].b6 - 0x80, D_80179BD0[i].b7 - 0x80);
            D_800BCEB8[i] = D_800BCE8C;
            D_800BCEBC[i] = D_800BCE8E;
            Ski_ApplyStickDeadzone_8011E304(D_80179BD0[i].b4 - 0x80, D_80179BD0[i].b5 - 0x80);
            D_800BCECC[i] = D_800BCE8C;
            D_800BCED0[i] = D_800BCE8E;
        }
        k = i & 1;
        if (D_800BCFC0[k] != 2) {
            b = 0;
        } else {
            b = ~((D_80179BD0[k].b2 << 8) | D_80179BD0[k].b3);
        }
        if (arg0 != 0) {
            k = D_800BCEB8[i];
            if (k < -0x40) {
                b |= 0x8000;
            }
            if (k > 0x40) {
                b |= 0x2000;
            }
            k = D_800BCEBC[i];
            if (k < -0x40) {
                b |= 0x1000;
            }
            if (k > 0x40) {
                b |= 0x4000;
            }
        }
        if (i == 0) {
            u32 o1 = D_800BCE70;
            D_800BCE70 = b;
            D_800BCF18 = b & ~o1;
        } else {
            u32 o2 = D_800BCE78;
            D_800BCE78 = b;
            D_800BCF1C = b & ~o2;
        }
    }
    D_800BCE5C = D_800BCE70 | D_800BCE78;
    D_800BCEFC = D_800BCF18 | D_800BCF1C;
}

