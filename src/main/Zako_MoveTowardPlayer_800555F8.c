#include "ctx.h"
#include "player.h"
#include "zako.h"

typedef struct Vec8 {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
} Vec8;

extern Player D_800EC2A0_player;

extern void *func_800A3820(void *, s32, s32);
extern void Zako_SetMoveDir_80055544(Zako *, Vec8 *, s32, s32);

void Zako_MoveTowardPlayer_800555F8(Zako *arg0, s32 arg1) {
    Vec8 sp10;
    Vec8 sp18;

    func_800A3820(&sp18, 0, 8);
    sp18.unk0 = D_800EC2A0_player.posX - arg0->posX;
    sp18.unk4 = D_800EC2A0_player.posZ - arg0->posZ;
    sp10 = sp18;
    Zako_SetMoveDir_80055544(arg0, &sp10, arg1, 0);
}
