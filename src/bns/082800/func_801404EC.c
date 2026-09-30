#include "ctx.h"
#include "player.h"

typedef struct Entity {
    u8 unk00[0x24];
    s32 unk24;
    s32 unk28;
    s32 unk2C;
} Entity;

extern Player D_800EC2A0_player;
extern s32 func_80046638(s32 x, s32 y, s32 z);

s32 func_801404EC(Entity *arg0) {
    s32 dist;
    s32 ret;

    dist = func_80046638(D_800EC2A0_player.posX - arg0->unk24, 0, D_800EC2A0_player.posZ - arg0->unk2C);
    if (dist >= 0x400) {
        ret = (dist * 50) / 3584;
    } else {
        ret = 30;
    }
    return ret;
}
