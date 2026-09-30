#include "ctx.h"
#include "game.h"
#include "roomobj.h"

typedef struct Arg0 {
    s8 unk00[0x4];
    s16 unk04;
    s8 unk06[0x2];
    s16 unk08;
} Arg0;

extern Game D_800EC410_game;
extern void Sound_PlaySE_800878D0(s32);

s32 Gimmick_RideCueSE_80141CD4(Arg0 *arg0) {
    s16 idx;
    RoomObj *e;

    idx = arg0->unk04;
    e = &D_800EC410_game.roomObjs[idx];
    if (e->unk32 == arg0->unk08) {
        Sound_PlaySE_800878D0(0x78);
    }
    return 0;
}
