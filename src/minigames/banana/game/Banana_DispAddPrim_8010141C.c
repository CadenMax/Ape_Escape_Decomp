// These are declared below as this file's shipped code needs them, not from their headers.
#define DECLARES_AddPrim
#include "ctx.h"
#include "banana.h"

// Declared as taking 1 argument (Sony's declaration in libgpu.h: void AddPrim(void *ot, void *p)): the shipped code in
// this file needs it.
extern void AddPrim(u32 *);

void Banana_DispAddPrim_8010141C(BananaDisp *obj, void *prim, s32 idx) {
    AddPrim(&obj->curOt[idx]);
}

// returns the display buffer index (+0x84)
u8 Banana_DispGetBufIndex_80101444(BananaDisp *obj) {
    return obj->bufIndex;
}
