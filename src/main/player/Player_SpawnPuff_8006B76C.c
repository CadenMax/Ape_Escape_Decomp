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

// Script callback D_800B035C_playerScriptCallbacks[3] (also Player_Update): every other frame, effect 4 (the generic puff BNS modules also use for shot trails and debris) behind the body centre (pos - move * 2, y - 0x20); in room 2 calls func_8013F0C0 instead. Player_Update calls it only while velSettled is 0, i.e. while Spike's speed is changing: in PCSX-Redux (run --watch exec:0x8006B76C) a run from standing in `fossil-field-idle` calls it at ticks 5 and 9 and never after, so it is a kick-up puff on acceleration, not footstep dust.
void Player_SpawnPuff_8006B76C(void) {
    Vec4s effectPos;
    Vec4s pos;

    if (D_800EC410_game.room == 2) {
        func_8013F0C0();
        return;
    }
    if (D_800EC410_game.frame & 1) {
        func_800A3820(&pos, 0, 8);
        pos.x = D_800EC2A0_player.posX - (D_800EC2A0_player.moveX * 2);
        pos.y = D_800EC2A0_player.posY - 0x20;
        pos.z = D_800EC2A0_player.posZ - (D_800EC2A0_player.moveZ * 2);
        effectPos = pos;
        Effect_Spawn_80069918(4, &effectPos);
    }
}
