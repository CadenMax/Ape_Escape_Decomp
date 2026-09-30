#include "ctx.h"

typedef struct {
    u8 unk0;
    u8 unk1;
    u8 unk2;
    u8 unk3;
    u8 pad4[4];
} E8;

extern volatile u16 D_800BCF2C;
extern s16 D_800BCE94;
extern u8 *D_800BCE4C;
extern u8 *D_800BCE8C;
extern u8 *D_800BCE90;
extern s16 D_800BCF28[2];
extern u32 D_800BCE30;
extern u32 D_800BCE34;
extern u32 D_800BCEA0;
extern u32 D_800BCEA4;
extern u32 D_800BCE1C;
extern u32 D_800BCE88;
extern u8 D_801473D0[];
extern u8 D_801477A0[];
extern u8 D_8016A3A0[];
extern E8 D_8016A468[];
extern void func_801209D8(s32);
extern void Boxing_PollPads_80113448(void);
extern void func_80119B08(u8 *, s32);
extern void Boxing_ResetPrimBuffer_80104CD8(void);

void Boxing_BeginFrame_801135E8(s16 arg0) {
    u32 b;
    u32 old;
    s32 v;

    D_800BCF2C |= 5;
    while (D_800BCF2C & 4) {
        func_801209D8(0);
    }
    Boxing_PollPads_80113448();
    v = (D_800BCE94 ^ 1) & 1;
    D_800BCE94 = v;
    D_800BCE8C = D_801477A0 + (v << 13);
    D_800BCE4C = D_801473D0 + (v << 6);
    D_800BCE90 = D_801477A0 + 0x1000 + (v << 13);
    func_80119B08(D_800BCE4C, 0x10);
    Boxing_ResetPrimBuffer_80104CD8();
    D_800BCF2C &= 0xFFFA;

    if (D_800BCF28[0] == 2) {
        b = ~((D_8016A3A0[2] << 8) | D_8016A3A0[3]);
    } else {
        b = 0;
    }
    if (D_800BCF28[0] == 2 && (*(s16 *)D_8016A3A0 & 0xF0FF) == 0x7000) {
        if (arg0 != 0) {
            if (D_8016A3A0[6] < 0x20) {
                b |= 0x8000;
            }
            if (D_8016A3A0[6] > 0xE0) {
                b |= 0x2000;
            }
            if (D_8016A3A0[7] < 0x20) {
                b |= 0x1000;
            }
            if (D_8016A3A0[7] > 0xE0) {
                b |= 0x4000;
            }
        }
    } else {
        b = 0;
        D_8016A3A0[7] = 0x80;
        D_8016A3A0[6] = 0x80;
        D_8016A3A0[5] = 0x80;
        D_8016A3A0[4] = 0x80;
    }
    {
        u32 o1 = D_800BCE30;
        D_800BCE30 = b;
        D_800BCEA0 = b & ~o1;
    }

    if (D_800BCF28[1] == 2) {
        { u8 *q = D_8016A3A0; q += 0x22; b = ~((q[2] << 8) | q[3]); }
    } else {
        b = 0;
    }
    if (D_800BCF28[1] == 2 && (*(s16 *)&D_8016A3A0[0x22] & 0xF0FF) == 0x7000) {
        if (arg0 != 0) {
            if (D_8016A3A0[0x28] < 0x20) {
                b |= 0x8000;
            }
            if (D_8016A3A0[0x28] > 0xE0) {
                b |= 0x2000;
            }
            if (D_8016A3A0[0x29] < 0x20) {
                b |= 0x1000;
            }
            if (D_8016A3A0[0x29] > 0xE0) {
                b |= 0x4000;
            }
        }
    } else {
        b = 0;
        D_8016A3A0[0x29] = 0x80;
        D_8016A3A0[0x28] = 0x80;
        D_8016A3A0[0x27] = 0x80;
        D_8016A3A0[0x26] = 0x80;
    }
    old = D_800BCE34;
    D_800BCE34 = b;
    D_8016A468[0].unk2 = 0;
    D_8016A468[0].unk3 = 0;
    D_8016A468[1].unk2 = 0;
    D_8016A468[1].unk3 = 0;
    D_800BCEA4 = b & ~old;
    D_800BCE1C = D_800BCE30 | b;
    D_800BCE88 = D_800BCEA0 | D_800BCEA4;
}
