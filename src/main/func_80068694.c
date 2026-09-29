#include "ctx.h"

typedef struct {
    u8 pad0[0x48];
    s32 unk48;
    s32 unk4C;
    s32 unk50;
} Scratch;

typedef struct {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    s32 unkC;
} Level;

typedef struct {
    s32 x, y, z;
    u8 padC[0xC];
    SVECTOR rot;
    u8 pad20[4];
    u16 unk24;
} Spawn;

typedef struct {
    u8 pad0[0x24];
    s32 x, y, z;
    u8 pad30[0x20];
    u32 unk50;
    u8 pad54[8];
    u16 unk5C;
    u16 unk5E;
    SVECTOR rot;
    u8 pad68[0x8A];
    s8 unkF2;
    u8 padF3[0x2D];
    s32 unk120;
    s32 unk124;
    s32 unk128;
} Player;

typedef struct {
    u8 pad0[0x1BC];
    s16 unk1BC;
    s16 unk1BE;
} Stats;

extern Player D_800EC2A0_player;
extern Level D_800F4EA0[];
extern Stats D_800E53E0;

extern Spawn *func_800721D0(s32);
extern void Player_CheckTransitions_80064A38(s32);
extern void func_8007B3D4(s32);
extern void Player_SetState_80064268(s32);

void func_80068694(void) {
    Scratch *sc = (Scratch *)0x1F800000;
    Spawn *sp;
    u16 v;
    s32 t;

    if (D_800EC2A0_player.unk5E < 0x80)
        t = D_800F4EA0[0].unk4;
    else
        t = D_800F4EA0[D_800EC2A0_player.unkF2 + 1].unk4;
    sc->unk48 = t;
    sc->unk4C = D_800F4EA0[D_800EC2A0_player.unkF2 + 1].unk8;
    sc->unk50 = D_800F4EA0[D_800EC2A0_player.unkF2 + 1].unkC;
    D_800EC2A0_player.unk128 = 0;
    D_800EC2A0_player.unk120 = 0;
    D_800EC2A0_player.unk124 = 0;
    D_800EC2A0_player.unk5C += (D_800E53E0.unk1BC + D_800E53E0.unk1BE > 100) ? 2 : 1;
    if ((D_800EC2A0_player.unk50 >> 28) == 0xB) {
        sp = func_800721D0(*(u16 *)&D_800EC2A0_player.unk50 & 0xFFF);
        if ((sp->unk24 & 0xFF00) == 0xB00) {
            D_800EC2A0_player.x = sp->x;
            D_800EC2A0_player.y = sp->y;
            D_800EC2A0_player.z = sp->z;
            D_800EC2A0_player.rot = sp->rot;
            Player_CheckTransitions_80064A38(D_800F4EA0[0].unk8);
            Player_CheckTransitions_80064A38(sc->unk4C);
            return;
        }
    }
    func_8007B3D4(0);
    Player_SetState_80064268(0);
}
