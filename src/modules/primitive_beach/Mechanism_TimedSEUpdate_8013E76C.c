#include "ctx.h"
#include "player.h"
#include "game.h"
#include "roomobj.h"

extern Player D_800EC2A0_player;
extern Game D_800EC410_game;

extern void Sound_PlaySEAt_80087AF8(s32 arg0, RoomObj *arg1);

// Room 0x15 mechanism update (init is main's empty Mechanism_EmptyInit_80090F90): plays SE 0x9C at the box when its unk32 counter (a per-kind field, include/roomobj.h) is 2, 0x3C, 0x66 or 0xA0, only while the player is at x < 0 and z >= -0x7FF.
s32 Mechanism_TimedSEUpdate_8013E76C(Mechanism *spawn) {
    RoomObj *obj;
    s16 timer;

    if (D_800EC2A0_player.posX >= 0) {
        return 0;
    }

    if (D_800EC2A0_player.posZ < -0x7FF) {
        return 0;
    }

    obj = &D_800EC410_game.roomObjs[spawn->roomObj];
    timer = obj->unk32;
    if (timer != 2 && timer != 0x3C && timer != 0x66 && timer != 0xA0) {
        return 0;
    }

    Sound_PlaySEAt_80087AF8(0x9C, obj);
    return 0;
}
