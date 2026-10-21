#include "ctx.h"
#include "zako.h"

extern void Model_PoseBones_800157A0(void *, s32);
extern void Zako_CalcMatrix_800518CC(void *);
extern void Zako_UpdateAttachPoints_800516F8(void *);
extern void Zako_PlaceRoomObjAtRidePoint_80051760(void *);

void Zako_UpdateHidden_80051A48(Zako *z) {
    if (((z->flags.w >> 13) & 1) && (z->size != 0)) {
        Zako_CalcMatrix_800518CC(z);
        Model_PoseBones_800157A0(z, 3);
        Zako_UpdateAttachPoints_800516F8(z);
    }

    if (z->roomObj != 0xFFFF) {
        Zako_PlaceRoomObjAtRidePoint_80051760(z);
    }
}
