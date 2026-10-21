#include "ctx.h"
#include "game.h"
#include "roomobj.h"

typedef struct {
    int unk0;
    short roomObj;                      // 0x04 Mechanism.roomObj
    short unk6;
    short start;                        // first ride node-counter value of the no-hop zone
    short end;                          // last ride node-counter value of the no-hop zone
} Arg;

extern Game D_800EC410_game;
extern short D_801434D2_noHop;

int Mechanism_RideNoHopZone_80141C70(Arg *arg) {
    RoomObj *e;
    int val;

    e = D_800EC410_game.roomObjs + arg->roomObj;
    val = e->unk32;
    D_801434D2_noHop = 0;

    if ((val >= arg->start) && (arg->end >= val)) {
        D_801434D2_noHop = 1;
    }

    return 0;
}
