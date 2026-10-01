#include "ctx.h"
#include "game.h"
#include "roomobj.h"

typedef struct {
    int unk0;
    short unk4;
    short unk6;
    short unk8;
    short unkA;
} Arg;

extern Game D_800EC410_game;
extern short D_801434D2_noHop;

int Gimmick_RideNoHopZone_80141C70(Arg *arg) {
    RoomObj *e;
    int val;

    e = D_800EC410_game.roomObjs + arg->unk4;
    val = e->unk32;
    D_801434D2_noHop = 0;
    if ((val >= arg->unk8) && (arg->unkA >= val)) {
        D_801434D2_noHop = 1;
    }
    return 0;
}
