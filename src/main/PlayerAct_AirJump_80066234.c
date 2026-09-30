#include "ctx.h"
#include "player.h"

typedef struct {
    u8 unk0[0x178];
    u16 unk178;
    u8 unk17A[0x194 - 0x17A];
    s16 unk194;
    s16 unk196;
    s16 unk198;
} Unk53E0;

typedef struct {
    u8 unk0[0x24];
    s32 runsp;
    u8 unk28[0x30 - 0x28];
    s32 jusp3;
} UnkEC0D0;

typedef struct {
    u8 unk0[0x64];
    u16 unk64;
} Scratch;

extern Unk53E0 D_800E53E0;
extern Player D_800EC2A0_player;
extern UnkEC0D0 D_800EC0D0_kakeruParams;
extern s32 D_800EC0E0_jump3;

// Player action 19, the mid-air second jump: vertical velocity = jump3, and a
// horizontal velocity steered by the stick (x runsp x jusp3), or the current
// facing when the stick is neutral.
void PlayerAct_AirJump_80066234(void) {
    Scratch *p;
    s16 x;
    s16 z;

    p = (Scratch *)0x1F800000;
    if (D_800E53E0.unk178 != 0) {
        x = D_800E53E0.unk194;
        z = D_800E53E0.unk198;
        D_800EC2A0_player.unk74.vy = 0;
        D_800EC2A0_player.unk74.vx = x;
        D_800EC2A0_player.unk74.vz = z;
        D_800EC2A0_player.velX = ((x * p->unk64 >> 7) * D_800EC0D0_kakeruParams.runsp * D_800EC0D0_kakeruParams.jusp3) >> 12;
        D_800EC2A0_player.velZ = ((z * p->unk64 >> 7) * D_800EC0D0_kakeruParams.runsp * D_800EC0D0_kakeruParams.jusp3) >> 12;
    } else {
        D_800EC2A0_player.unk74 = D_800EC2A0_player.dir;
    }
    D_800EC2A0_player.velY = D_800EC0E0_jump3 << 7;
    D_800EC2A0_player.unk120 = D_800EC2A0_player.velX;
    D_800EC2A0_player.unk128 = D_800EC2A0_player.velZ;
}
