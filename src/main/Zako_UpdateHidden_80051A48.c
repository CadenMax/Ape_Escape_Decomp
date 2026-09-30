#include "ctx.h"
#include "zako.h"

extern void Model_PoseBones_800157A0(void *, s32);
extern void Zako_CalcMatrix_800518CC(void *);
extern void Zako_UpdateAttachPoints_800516F8(void *);
extern void Zako_UpdateRoomObj_80051760(void *);

void Zako_UpdateHidden_80051A48(Zako *arg0) {
    if (((arg0->flags.w >> 13) & 1) && (arg0->size != 0)) {
        Zako_CalcMatrix_800518CC(arg0);
        Model_PoseBones_800157A0(arg0, 3);
        Zako_UpdateAttachPoints_800516F8(arg0);
    }
    if (arg0->roomObj != 0xFFFF) {
        Zako_UpdateRoomObj_80051760(arg0);
    }
}
