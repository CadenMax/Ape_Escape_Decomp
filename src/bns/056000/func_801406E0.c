#include "ctx.h"
#include "game.h"
#include "roomobj.h"

typedef struct Arg0 {
    /* 0x00 */ s16 unk0;
    /* 0x02 */ s16 unk2;
    /* 0x04 */ s16 unk4;
    /* 0x06 */ s16 unk6;
} Arg0;

extern Game D_800EC410;

s32 func_801406E0(Arg0 *arg0) {
    RoomObj *temp;

    temp = &D_800EC410.roomObjs[arg0->unk4];
    temp->flags = (temp->flags & 0xFFF0) | 1;
    temp->baseY = temp->y;
    arg0->unk2 = 0;
    arg0->unk6 = 0;
    return 0;
}
