#include "ctx.h"

typedef struct {
    u16 unk0;
    u16 unk2;
} AnimRange;

typedef struct {
    s32 unk0;
    AnimRange *unk4;
} UnkF4EA0;

typedef struct {
    u8 pad0[0x14];
    MATRIX *unk14;
    s32 unk18;
    u8 pad1C[0x40];
    u16 unk5C;
    u16 unk5E;
    u8 pad60[0x2C];
    u16 unk8C;
    u8 pad8E[0x6];
    MATRIX unk94;
    u8 padB4[0x2C];
    s32 unkE0;
} Actor;

typedef struct {
    u8 pad0[0x158];
    s32 unk158;
    u8 pad15C[4];
    s32 unk160;
} UnkE53E0;

typedef struct {
    u8 unk0[0x4078];
} UnkElem;

typedef struct {
    u8 pad0[0xC];
    s32 unkC;
    u8 pad10[0x70];
    UnkElem unk80[1];
} UnkEC410;

extern Actor D_800EC2A0_player;
extern UnkF4EA0 D_800F4EA0;
extern UnkE53E0 D_800E53E0;
extern s32 D_800EC2D4;
extern UnkEC410 D_800EC410;
extern u8 D_800E7DC0[1];

extern void func_80014D90();
extern void func_800315A0();
extern void func_80014770();
extern void func_80015524();
extern void Model_ProjectVerts_80016A80();
extern void Model_Draw_80017CF4();

void func_80142808(void) {
    SVECTOR sv;

    D_800EC2A0_player.unk5E = 0;
    D_800EC2A0_player.unk8C = 0;
    D_800EC2A0_player.unk5C++;
    D_800EC2A0_player.unk18 = D_800F4EA0.unk0;
    if ((D_800F4EA0.unk4->unk2 < D_800EC2A0_player.unk5C) ||
        (D_800EC2A0_player.unk5C < D_800F4EA0.unk4->unk0)) {
        D_800EC2A0_player.unk5C = D_800F4EA0.unk4->unk0;
    }
    if ((D_800E53E0.unk158 & D_800E53E0.unk160) & 0xA) {
        D_800EC2D4 = -1;
    } else {
        D_800EC2D4 = 0;
    }
    func_80014D90(&D_800EC2A0_player);
    if (D_800EC2A0_player.unkE0 & 1) {
        *D_800EC2A0_player.unk14 = D_800EC2A0_player.unk94;
        sv.vx = D_800EC2A0_player.unk94.t[0];
        sv.vy = D_800EC2A0_player.unk94.t[1];
        sv.vz = D_800EC2A0_player.unk94.t[2];
        func_800315A0(D_800EC2A0_player.unk14, &sv, &D_800EC2A0_player.unk14->t[0]);
    }
    func_80014770(0x400, D_800EC2A0_player.unk14);
    func_80015524(&D_800EC2A0_player, 7);
    Model_ProjectVerts_80016A80(&D_800EC2A0_player);
    Model_Draw_80017CF4(&D_800EC410.unk80[D_800EC410.unkC], D_800E7DC0, &D_800EC2A0_player);
    D_800EC2A0_player.unkE0 = 0;
}
