#include "ctx.h"
#include "player.h"
#include "game.h"
#include "roomobj.h"

// D_800EC410_game from 0x8000 on: the handler addresses these fields off one base+0x8000 register
typedef struct {
    u8 pad0[0x100];
    s32 freezeFlags; // 0x8100
    u8 pad104[0x2A];
    u16 room; // 0x812E
    u16 pad130;
    u16 entrance; // 0x8132
} Extra;

extern u8 D_800EC410_game[];
extern Player D_800EC2A0_player;
extern s16 D_800EC2F8_playerFloorObj;

extern s32 TimeStation_CoinCount_8013E2DC(void);
extern void Player_SetMode_8007B3D4(s32);
extern void Game_Transition_8005D130(s32, s32, s32);

// Room 0x5B arcade pad: once TimeStation_CoinCount_8013E2DC's count reaches unk8, standing on it stores unkA as
// game.arcadeGame and starts exit reason 0x15 (0x1E for game 2), pinning Spike during the fade.
s32 TimeStation_ArcadePadUpdate_8013DEFC(Mechanism *spawn) {
    u32 base = (u32)D_800EC410_game;
    Extra *hi = (Extra *)(base + 0x8000);
    s32 idx;

    idx = spawn->roomObj;

    if (spawn->unk6 == 0) {
        if (D_800EC2F8_playerFloorObj == idx && TimeStation_CoinCount_8013E2DC() >= spawn->unk8) {
            Player_SetMode_8007B3D4(0xB);
            hi->freezeFlags = 6;

            if (spawn->unkA == 2) {
                Game_Transition_8005D130(0x1E, hi->room, hi->entrance);
            } else {
                Game_Transition_8005D130(0x15, hi->room, hi->entrance);
            }

            ((Game *)D_800EC410_game)->arcadeGame = spawn->unkA;
            spawn->unk6 = 1;
            spawn->unkC = D_800EC2A0_player.posX;
            spawn->unkE = D_800EC2A0_player.posZ;
        }
    } else {
        D_800EC2A0_player.posX = spawn->unkC;
        D_800EC2A0_player.posZ = spawn->unkE;
        D_800EC2A0_player.moveZ = 0;
        D_800EC2A0_player.moveX = 0;
    }

    return 0;
}
