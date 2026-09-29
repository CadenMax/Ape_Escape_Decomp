#include "ctx.h"

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    s16 unkA;
    s16 unkC;
    s16 unkE;
    s16 unk10;
    s16 unk12;
    s16 unk14;
    s16 unk16;
    s32 pad18[23];
    s32 unk74;
} Scratch;

typedef struct {
    s32 pad0[14];
    s32 unk38;
    s32 unk3C;
    s32 unk40;
} Unk8004B61C;

typedef struct {
    s32 pad0[9];
    s32 unk24;
    s32 unk28;
    s32 unk2C;
} UnkEC2A0;

typedef struct {
    s32 pad0[86];
    s32 unk158;
} Unk53E0;

extern UnkEC2A0 D_800EC2A0_player;
extern s32 D_800E5538;
extern Unk53E0 D_800E53E0;

extern s32 func_80047380(void *arg0);
extern s32 func_8002FC40(s32);
extern s32 func_8002FB70(s32);
extern void func_80047578(void *, s32, s32, s32);
extern void func_80047484(void *, s32, s32, s32);

void func_8004B61C(Unk8004B61C *arg0) {
    Scratch *sp = (Scratch *)0x1F800000;

    sp->unk10 = D_800EC2A0_player.unk24;
    sp->unk12 = D_800EC2A0_player.unk28 - 0x80;
    sp->unk14 = D_800EC2A0_player.unk2C;
    arg0->unk38 = (arg0->unk38 + 0x464) / 2;
    func_80047380(arg0);
    if ((D_800E5538 & 0xA000) == 0) {
        if (sp->unk74 < -0xB6) {
            arg0->unk40 = (arg0->unk40 + 0x1016) % 0x1000;
        } else if (sp->unk74 >= 0xB7) {
            arg0->unk40 = (arg0->unk40 + 0xFEA) % 0x1000;
        }
    } else {
        if (D_800E5538 & 0x8000) {
            arg0->unk40 = (arg0->unk40 + 0xFC8) % 0x1000;
        }
        if (D_800E5538 & 0x2000) {
            arg0->unk40 = (arg0->unk40 + 0x1038) % 0x1000;
        }
    }
    sp->unk8 = sp->unk10;
    sp->unkA = sp->unk12;
    sp->unkC = sp->unk14;
    sp->unk0 = sp->unk10 + ((func_8002FC40(arg0->unk40) * arg0->unk38) >> 12);
    sp->unk2 = sp->unk12 - 0x1E0;
    sp->unk4 = sp->unk14 + ((func_8002FB70(arg0->unk40) * arg0->unk38) >> 12);
    if (D_800E53E0.unk158 & 0x4000) {
        sp->unk2 += 0x180;
    }
    if (D_800E53E0.unk158 & 0x1000) {
        sp->unk2 -= 0x200;
        sp->unkA += 0x100;
    }
    func_80047578(arg0, 8, 8, 8);
    func_80047484(arg0, 5, 8, 5);
}
