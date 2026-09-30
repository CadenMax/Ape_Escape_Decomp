#include "ctx.h"
#include "player.h"
#include "game.h"
#include "pad.h"

typedef struct {
    u16 unk0;
    u16 unk2;
} AnimRange;

typedef struct {
    s32 unk0;
    AnimRange *unk4;
} UnkF4EA0;

extern Player D_800EC2A0_player;
extern UnkF4EA0 D_800F4EA0_playerAnimSets;
extern Pad D_800E53E0_pad;
extern s32 D_800EC2D4_playerMoveY;
extern Game D_800EC410_game;
extern u8 D_800E7DC0_projVerts[1];

extern void Anim_DecodeFrame_80014D90();
extern void func_800315A0();
extern void Matrix_RotateY_80014770();
extern void Model_BuildBoneMats_80015524();
extern void Model_ProjectVerts_80016A80();
extern void Model_Draw_80017CF4();

// Player update for stage sub-mode 2 (Player_Update's case 2): fixed riding pose, jump press (R1/R2, held & changed & 0xA) becomes the hop request in moveY.
void SpecterLand_RidePlayerUpdate_80142808(void) {
    SVECTOR sv;

    D_800EC2A0_player.state = 0;
    D_800EC2A0_player.blendTimer = 0;
    D_800EC2A0_player.animFrame++;
    D_800EC2A0_player.animData = D_800F4EA0_playerAnimSets.unk0;
    if ((D_800F4EA0_playerAnimSets.unk4->unk2 < D_800EC2A0_player.animFrame) ||
        (D_800EC2A0_player.animFrame < D_800F4EA0_playerAnimSets.unk4->unk0)) {
        D_800EC2A0_player.animFrame = D_800F4EA0_playerAnimSets.unk4->unk0;
    }
    if ((D_800E53E0_pad.held & D_800E53E0_pad.changed) & 0xA) {
        D_800EC2D4_playerMoveY = -1;
    } else {
        D_800EC2D4_playerMoveY = 0;
    }
    Anim_DecodeFrame_80014D90(&D_800EC2A0_player);
    if (D_800EC2A0_player.flags & 1) {
        *(MATRIX *)D_800EC2A0_player.boneMats = D_800EC2A0_player.rootMat;
        sv.vx = D_800EC2A0_player.rootMat.t[0];
        sv.vy = D_800EC2A0_player.rootMat.t[1];
        sv.vz = D_800EC2A0_player.rootMat.t[2];
        func_800315A0(D_800EC2A0_player.boneMats, &sv, &((MATRIX *)D_800EC2A0_player.boneMats)->t[0]);
    }
    Matrix_RotateY_80014770(0x400, D_800EC2A0_player.boneMats);
    Model_BuildBoneMats_80015524(&D_800EC2A0_player, 7);
    Model_ProjectVerts_80016A80(&D_800EC2A0_player);
    Model_Draw_80017CF4(D_800EC410_game.db[D_800EC410_game.bufIdx].ot, D_800E7DC0_projVerts, &D_800EC2A0_player);
    D_800EC2A0_player.flags = 0;
}
