#include "ctx.h"
#include "player.h"
#include "game.h"

typedef struct {
    s16 x;
    s16 y;
    s16 z;
    s16 pad;
} Vec4s;

extern Game D_800EC410_game;
extern Player D_800EC2A0_player;

extern void func_8013F0C0(void);
extern void func_800A3820(void *arg0, s32 arg1, s32 arg2);
extern void Effect_Spawn_80069918(s32 arg0, void *arg1);

// Script callback D_800B035C_playerScriptCallbacks[3] (also Player_Update): every other frame, effect 4 behind Spike's feet (pos - move * 2, y - 0x20); in room 2 calls func_8013F0C0 instead.
void func_8006B76C(void) {
    Vec4s sp10;
    Vec4s sp18;

    if (D_800EC410_game.room == 2) {
        func_8013F0C0();
        return;
    }
    if (D_800EC410_game.frame & 1) {
        func_800A3820(&sp18, 0, 8);
        sp18.x = D_800EC2A0_player.posX - (D_800EC2A0_player.moveX * 2);
        sp18.y = D_800EC2A0_player.posY - 0x20;
        sp18.z = D_800EC2A0_player.posZ - (D_800EC2A0_player.moveZ * 2);
        sp10 = sp18;
        Effect_Spawn_80069918(4, &sp10);
    }
}
