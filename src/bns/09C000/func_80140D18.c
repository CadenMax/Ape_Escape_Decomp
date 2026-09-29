#include "ctx.h"

typedef struct Ent {
    char pad0[2];
    s16 unk2;
    s16 unk4;
    u16 unk6;
    char pad8[2];
    s16 unkA;
    s16 unkC;
} Ent;

typedef struct Sub {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    char pad6[2];
    s16 unk8;
    char padA[0x18 - 0xA];
    u16 unk18;
    char pad1A[0x22 - 0x1A];
    s16 unk22;
    char pad24[0x36 - 0x24];
    s16 unk36;
} Sub;

typedef struct Base {
    char pad0[0x158];
    s16 unk158;
    char pad15A[0x214 - 0x15A];
    Sub *unk214;
} Base;

typedef struct Cam {
    char pad0[0x24];
    s32 unk24;
    s32 unk28;
    s32 unk2C;
    s32 unk30;
    s32 unk34;
    s32 unk38;
} Cam;

typedef struct Blk {
    char pad0[0x34];
    s32 unk34;
    s32 unk38;
} Blk;

extern u8 D_800EC410[];
extern s16 D_800EC2F8;
extern Cam D_800EC2A0_player;
extern Blk D_800E7940;
extern s16 D_800B4E70[2];
extern s16 D_801434C0[2];
extern s16 D_801434C4[2];
extern s16 D_801434C8[2];

extern s32 func_800879B8(s32, s32);
extern s32 func_80088590(s32, s32);
extern void Sound_StopSE_80088144(s32, s32);
extern void func_801402D8(Sub *);
extern void func_801402F8(void);
extern void func_8007B3D4(s32);

s32 func_80140D18(Ent *e) {
    Base *b;
    Sub *s;
    s16 idx;
    u8 *p;
    u32 off;

    p = D_800EC410;
    off = 0x8000;
    b = (Base *)(p + off);
    idx = e->unk4;
    s = &b->unk214[idx];

    switch (e->unk2) {
    case 0:
        if (D_800EC2F8 == idx) {
            b->unk158 = 2;
            s->unk36 = 0;
            s->unk18 = (s->unk18 & 0xFFF0) | 2;
            e->unk2 = 1;
            D_801434C8[0] = func_800879B8(0, 0xAC);
            D_801434C8[1] = 1;
            D_801434C0[0] = func_80088590(0, 0x50AD);
            D_801434C0[1] = 1;
            D_801434C4[0] = func_80088590(0, 0x50AE);
            D_801434C4[1] = 1;
            D_800B4E70[0] = 0x1000;
            D_800B4E70[1] = 0x1000;
            D_800E7940.unk34 = 0;
            D_800E7940.unk38 = 0;
            e->unk6 = 0;
        }
        break;
    case 1:
        e->unk6 = e->unk6 + 1;
        if ((s16)e->unk6 >= 0x21) {
            Sound_StopSE_80088144(0xAC, D_801434C8[0]);
            D_801434C8[1] = 0;
            D_801434C8[0] = -1;
            e->unk2 = 2;
        }
        break;
    case 2:
        if (s->unk22 == e->unkA + e->unkC) {
            e->unk2 = 3;
            func_801402D8(s);
            func_801402F8();
            func_8007B3D4(0);
            D_800EC2A0_player.unk24 = s->unk0;
            D_800EC2A0_player.unk28 = s->unk2 - s->unk8;
            D_800EC2A0_player.unk2C = s->unk4;
            D_800EC2A0_player.unk30 = 0;
            D_800EC2A0_player.unk34 = 0;
            D_800EC2A0_player.unk38 = 0;
        }
        break;
    case 3:
        if (D_800EC2F8 != idx) {
            e->unk2 = 0;
        }
        break;
    }
    return 0;
}
