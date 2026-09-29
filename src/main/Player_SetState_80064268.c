#include "ctx.h"

typedef struct {
    u16 unk0;
    u16 unk2;
    u32 unk4;
} AnimEntry;

typedef struct {
    s32 unk0;
    AnimEntry *unk4;
    s32 unk8;
    s32 unkC;
} AnimSet;

typedef struct {
    u8 pad0[0x48];
    AnimEntry *unk48;
} Scratch64268;

typedef struct {
    u8 pad0[0x18];
    s32 unk18;
    u8 pad1C[0x5C - 0x1C];
    u16 unk5C;
    u16 unk5E;
    u8 pad60[0x70 - 0x60];
    s32 unk70;
    u8 pad74[0x8A - 0x74];
    s16 unk8A;
    s16 unk8C;
    s16 unk8E;
    s32 unk90;
    u8 pad94[0xF2 - 0x94];
    s8 unkF2;
} StructEC2A0;

extern StructEC2A0 D_800EC2A0_player;
extern u16 D_800EC2FE_playerState;
extern s16 D_800EC32C;
extern s8 D_800EC392_heldGadget;
extern AnimSet D_800F4EA0[];
extern AnimEntry *D_800F4EA4;

extern s32 func_80015260(StructEC2A0 *, u16);

// Switches Spike to state `arg0` and starts blending into its animation.
// States below 0x80 come from the common table D_800F4EA4, 0x80 and above from
// the held gadget's own table (D_800F4EA0[gadget + 1]); both are loaded from
// the player data at 0x80103000 by func_8003274C.
void Player_SetState_80064268(s32 arg0) {
    Scratch64268 *sp = (Scratch64268 *)0x1F800000;
    AnimEntry *p;
    s32 state;
    u32 temp;

    D_800EC2A0_player.unk8E = 0x1000;
    D_800EC2A0_player.unk8A = 0;
    if (D_800EC2A0_player.unk5E < 0x80) {
        p = D_800F4EA4;
    } else {
        p = D_800F4EA0[D_800EC2A0_player.unkF2 + 1].unk4;
    }
    sp->unk48 = p;

    if ((arg0 == 0 && D_800EC2A0_player.unk5E != 0 &&
         D_800EC2A0_player.unk5C != p[D_800EC2A0_player.unk5E & 0x7F].unk2 + 1) ||
        (arg0 == 0x24 && (state = D_800EC2FE_playerState) != arg0 && state != 0xE && state != 0x8D) ||
        (D_800EC2FE_playerState == 0x46 && arg0 == 0x47) ||
        (D_800EC2FE_playerState == 0x47 && arg0 == 0x46)) {
        D_800EC2A0_player.unk8C = 5;
        D_800EC2A0_player.unk90 = func_80015260(&D_800EC2A0_player, D_800EC2A0_player.unk5C);
    } else if (arg0 != 0x24 || D_800EC2FE_playerState != arg0) {
        D_800EC32C = 0;
    }

    if (arg0 < 0x80) {
        sp->unk48 = D_800F4EA4;
    } else {
        sp->unk48 = D_800F4EA0[D_800EC392_heldGadget + 1].unk4;
    }

    D_800EC2A0_player.unk5E = arg0;
    D_800EC2A0_player.unk5C = sp->unk48[arg0 % 0x80].unk0;

    if (arg0 < 0x80) {
        D_800EC2A0_player.unk18 = D_800F4EA0[0].unk0;
    } else {
        D_800EC2A0_player.unk18 = D_800F4EA0[D_800EC2A0_player.unkF2 + 1].unk0;
    }

    temp = sp->unk48[D_800EC2A0_player.unk5E & 0x7F].unk4;
    D_800EC2A0_player.unk70 = ((temp >> 24) & 0xF) | ((temp >> 28) << 4);
}
