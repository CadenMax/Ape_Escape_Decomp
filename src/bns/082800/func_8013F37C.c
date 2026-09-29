#include "ctx.h"

typedef struct Unk800EC2A0 {
    u8 unk00[0x24];
    u16 unk24;
    u16 unk26;
    u16 unk28;
    u16 unk2A;
    u16 unk2C;
} Unk800EC2A0;

typedef struct ScratchPad {
    u16 unk00;
    u16 unk02;
    u16 unk04;
    u16 unk06;
    u16 unk08;
    u16 unk0A;
    u16 unk0C;
    u16 unk0E;
    u16 unk10;
    u16 unk12;
    u16 unk14;
} ScratchPad;

typedef struct LocalVec {
    s16 x;
    u16 y;
    s16 z;
} LocalVec;

extern Unk800EC2A0 D_800EC2A0_player;
extern u16 D_800E698A;

extern void func_8004B914(s32, s32, LocalVec *);
extern void func_80047578(s32, s32, s32, s32);
extern void func_80047484(s32, s32, s32, s32);

void func_8013F37C(s32 arg0) {
    ScratchPad *sp;
    LocalVec vec;

    sp = (ScratchPad *)0x1F800000;
    sp->unk10 = D_800EC2A0_player.unk24;
    sp->unk12 = D_800EC2A0_player.unk28;
    sp->unk14 = D_800EC2A0_player.unk2C;
    func_8004B914(arg0, 2, &vec);
    vec.y += D_800E698A;
    sp->unk08 = (vec.x + (s16)sp->unk10) / 2;
    sp->unk0A = D_800EC2A0_player.unk28 - 0x190;
    sp->unk0C = (vec.z + (s16)sp->unk14) / 2;
    func_80047578(arg0, 6, 6, 6);
    sp->unk00 = sp->unk10 + 0x800;
    sp->unk04 = (vec.z * 3 + (s16)sp->unk14) / 4;
    sp->unk02 = sp->unk0A - 0x190;
    func_80047484(arg0, 6, 2, 6);
}
