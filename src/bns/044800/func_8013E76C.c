#include "ctx.h"
#include "player.h"
#include "game.h"
#include "roomobj.h"

extern Player D_800EC2A0_player;
extern Game D_800EC410_game;

extern void Sound_PlaySEAt_80087AF8(s32 arg0, RoomObj *arg1);

// // Room 0x15 gimmick update (init is main's empty Gimmick_EmptyInit_80090F90): plays SE 0x9C at the box when its unk32 counter is 2, 0x3C, 0x66 or 0xA0, only while the player is at x < 0 and z >= -0x7FF.
s32 func_8013E76C(SpawnEntry *arg0) {
    RoomObj *e;
    s16 v;

    if (D_800EC2A0_player.posX >= 0) {
        return 0;
    }
    if (D_800EC2A0_player.posZ < -0x7FF) {
        return 0;
    }
    e = &D_800EC410_game.roomObjs[arg0->roomObj];
    v = e->unk32;
    if (v != 2 && v != 0x3C && v != 0x66 && v != 0xA0) {
        return 0;
    }
    Sound_PlaySEAt_80087AF8(0x9C, e);
    return 0;
}
