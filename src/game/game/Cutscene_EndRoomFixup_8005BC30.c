#include "ctx.h"
#include "player.h"
#include "game.h"
#include "roomobj.h"

extern Game D_800EC410_game;
extern Player D_800EC2A0_player;
extern VECTOR D_800EC2C4_playerPosX;

extern void Player_WarpToEntrance_80032D58(s32, s32, s32);
extern void func_8013FE04(void);
extern void func_8013D000(void);
extern void Camera_MoveCurrent_800476B0(s32, s32, s32);

// Called by the cutscene module (bns.000000 Cutscene_EndInGame_80137950) when it ends: in rooms 0x30, 0x47, 0x4B and 0x56 it re-places Spike with Player_WarpToEntrance_80032D58 (room 0x47 picks the warp's first argument from gimmickEntries[0].state), and in those rooms and 0x45 it shifts the camera by how far he moved. Room 0x30, and room 0x47 when that state is not 1, also call a stage-module function.
s32 Cutscene_EndRoomFixup_8005BC30(void) {
    VECTOR old = D_800EC2C4_playerPosX;

    switch (D_800EC410_game.room) {
    case 0x47:
        if (D_800EC410_game.gimmickEntries->state == 1) {
            Player_WarpToEntrance_80032D58(1, D_800EC410_game.room, 2);
        } else {
            Player_WarpToEntrance_80032D58(-1, D_800EC410_game.room, 2);
            func_8013FE04();
        }
        Camera_MoveCurrent_800476B0(D_800EC2A0_player.posX - old.vx, D_800EC2A0_player.posY - old.vy, D_800EC2A0_player.posZ - old.vz);
        break;
    case 0x4B:
        Player_WarpToEntrance_80032D58(1, D_800EC410_game.room, 2);
        Camera_MoveCurrent_800476B0(D_800EC2A0_player.posX - old.vx, D_800EC2A0_player.posY - old.vy, D_800EC2A0_player.posZ - old.vz);
        break;
    case 0x56:
        Player_WarpToEntrance_80032D58(1, D_800EC410_game.room, 1);
        Camera_MoveCurrent_800476B0(D_800EC2A0_player.posX - old.vx, D_800EC2A0_player.posY - old.vy, D_800EC2A0_player.posZ - old.vz);
        break;
    case 0x45:
        Camera_MoveCurrent_800476B0(D_800EC2A0_player.posX - old.vx, D_800EC2A0_player.posY - old.vy, D_800EC2A0_player.posZ - old.vz);
        break;
    case 0x30:
        Player_WarpToEntrance_80032D58(1, D_800EC410_game.room, 2);
        Camera_MoveCurrent_800476B0(D_800EC2A0_player.posX - old.vx, D_800EC2A0_player.posY - old.vy, D_800EC2A0_player.posZ - old.vz);
        func_8013D000();
        break;
    }
    return 0;
}
