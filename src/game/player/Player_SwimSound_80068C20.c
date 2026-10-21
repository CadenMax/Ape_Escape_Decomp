#include "ctx.h"
#include "player.h"
#include "game.h"

extern Player D_800EC2A0_player;
extern Game D_800EC410_game;
extern s32 D_800E5538_padHeld;
extern SwimState D_800F5290_swim;

extern int abs(int);
extern void Sound_StopSE_80088144(s32, s32);
extern s16 Sound_PlayLooped_800879B8(s32, s32);

void Player_SwimSound_80068C20(void) {
    s32 id = 0;

    if (D_800EC2A0_player.state == 0x47) {
        if (D_800EC410_game.inputLock != 0xB) {
            id = 0x73;

            if (D_800E5538_padHeld & 0xA)
                id = 0x3F;
        }
    } else {
        if (abs(D_800EC2A0_player.moveX) + abs(D_800EC2A0_player.moveY) + abs(D_800EC2A0_player.moveZ) >= 9)
            id = 0x73;
    }

    if (id == 0) {
        id = -1;

        if (D_800F5290_swim.voice != -1) {
            Sound_StopSE_80088144(D_800F5290_swim.voiceSe, D_800F5290_swim.voice);
            D_800F5290_swim.voice = id;
            D_800F5290_swim.voiceSe = id;
        }
    } else if (D_800F5290_swim.voiceSe != id) {
        if (D_800F5290_swim.voice != -1)
            Sound_StopSE_80088144(D_800F5290_swim.voiceSe, D_800F5290_swim.voice);
        D_800F5290_swim.voice = Sound_PlayLooped_800879B8(0, id);
        if (D_800F5290_swim.voice != -1)
            D_800F5290_swim.voiceSe = id;
    }
}
