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
    u8 pad134[0x26];
    u16 unk815A; // 0x815A
} Extra;

extern u8 D_800EC410_game[];
extern Player D_800EC2A0_player;

extern void Player_SetMode_8007B3D4(s32);
extern void Game_Transition_8005D130(s32, s32, s32);

// Room 0x58 (SELECT1) pad, object 0x14: standing on it while game.inputLock (0x815A) is not 0xB starts exit reason 0x17 (game mode 0x15, the PocketStation / Memory Card / Monkey Book menu) and pins Spike in place during the fade. Twin of TimeStation_LevelSelectPadUpdate_8013DE28.
s32 TimeStation_MemCardPadUpdate_8013E014(Mechanism *spawn) {
    u32 base = (u32)D_800EC410_game;
    Extra *hi = (Extra *)(base + 0x8000);
    s32 idx;
    Player *player;

    idx = spawn->roomObj;

    if (spawn->unk6 == 0) {
        player = &D_800EC2A0_player;
        if (player->floorObj == idx && hi->unk815A != 0xB) {
            Player_SetMode_8007B3D4(0xB);
            hi->freezeFlags = 6;
            Game_Transition_8005D130(0x17, hi->room, hi->entrance);
            spawn->unk6 = 1;
            spawn->unkA = player->posX;
            spawn->unkC = player->posZ;
        }
    } else {
        D_800EC2A0_player.posX = spawn->unkA;
        D_800EC2A0_player.posZ = spawn->unkC;
        D_800EC2A0_player.moveZ = 0;
        D_800EC2A0_player.moveX = 0;
    }

    return 0;
}
