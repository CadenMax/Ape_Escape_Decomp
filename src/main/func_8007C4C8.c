#include "ctx.h"

typedef struct Vec8 {
    s8 unk0[8];
} Vec8;

typedef struct Unk8005815CSub {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    s32 unkC;
    s32 unk10;
    s32 unk14;
    Vec8 unk18;
    s16 unk20;
    s16 unk22;
    s16 unk24;
    s16 unk26;
} Unk8005815CSub;

typedef struct UnkEC2A0 {
    s8 pad0[0x60];
    Vec8 unk60;
} UnkEC2A0;

typedef struct UnkF51E0 {
    s8 pad0[0x34];
    s16 unk34;
    s16 unk36;
    s16 unk38;
    s16 unk3A;
    s16 unk3C;
    s16 unk3E;
    s16 unk40;
    s16 unk42;
    s8 pad44[8];
    Unk8005815CSub *unk4C;
    Unk8005815CSub *unk50;
} UnkF51E0;

extern UnkEC2A0 D_800EC2A0_player;
extern UnkF51E0 D_800F51E0_gadgets;

extern Unk8005815CSub *func_80072280(void);
extern void Collision_Set_80071EA4(s32, void *, void *);

void func_8007C4C8(s32 arg0, s16 arg1, s16 arg2, s16 arg3) {
    Unk8005815CSub *p;

    p = func_80072280();
    if (p != 0) {
        p->unk0 = (D_800F51E0_gadgets.unk34 + D_800F51E0_gadgets.unk3C * 7) >> 3;
        p->unk4 = (D_800F51E0_gadgets.unk36 + D_800F51E0_gadgets.unk3E * 7) >> 3;
        p->unk8 = (D_800F51E0_gadgets.unk38 + D_800F51E0_gadgets.unk40 * 7) >> 3;
        p->unk20 = arg1 + 0x20;
        p->unk18 = D_800EC2A0_player.unk60;
        p->unk24 = arg2;
        p->unk26 = arg3;
        D_800F51E0_gadgets.unk4C = p;
        Collision_Set_80071EA4(6, p, &D_800EC2A0_player);
    }
    p = func_80072280();
    if (p != 0) {
        p->unk0 = (D_800F51E0_gadgets.unk34 * 5 + D_800F51E0_gadgets.unk3C * 3) >> 3;
        p->unk4 = (D_800F51E0_gadgets.unk36 * 5 + D_800F51E0_gadgets.unk3E * 3) >> 3;
        p->unk8 = (D_800F51E0_gadgets.unk38 * 5 + D_800F51E0_gadgets.unk40 * 3) >> 3;
        p->unk20 = arg1;
        p->unk18 = D_800EC2A0_player.unk60;
        p->unk24 = arg2;
        p->unk26 = arg3;
        D_800F51E0_gadgets.unk50 = p;
        Collision_Set_80071EA4(6, p, &D_800EC2A0_player);
    }
}
