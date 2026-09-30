#include "ctx.h"
#include "player.h"

typedef struct Entity {
    s32 unk00[9];
    s32 unk24;
    s32 unk28;
    s32 unk2C;
} Entity;

extern Player D_800EC2A0_player;
extern s32 func_8005650C(Entity *, s32);
extern s32 func_80046638(s32, s32, s32);

s32 func_8013F2A4(Entity *arg0) {
    s32 temp;

    if (func_8005650C(arg0, arg0->unk28) != 0) {
        return -1;
    }
    temp = func_80046638(D_800EC2A0_player.posX - arg0->unk24, 0, D_800EC2A0_player.posZ - arg0->unk2C);
    if (temp > 0x1400) {
        return -1;
    }
    return temp;
}
