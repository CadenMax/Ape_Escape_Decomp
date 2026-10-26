#include "ctx.h"
#include "banana.h"

extern void AddPrim(u32 *);

void Banana_DispAddPrim_8010141C(BananaDisp *obj, void *prim, s32 idx) {
    AddPrim(&obj->curOt[idx]);
}

// returns the display buffer index (+0x84)
u8 Banana_DispGetBufIndex_80101444(BananaDisp *obj) {
    return obj->bufIndex;
}
