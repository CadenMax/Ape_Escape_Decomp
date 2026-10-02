#include "ctx.h"

typedef struct {
    u8 pad0[0x80];
    s32 *curOt;                         // ordering table being filled this frame
    u8 bufIndex;                        // double-buffer index 0/1 (Banana_DispGetBufIndex_80101444 returns it)
} Obj;

extern void func_8010D7F0(s32 *);

void Banana_DispAddPrim_8010141C(Obj *obj, s32 prim, s32 idx) {
    func_8010D7F0(&obj->curOt[idx]);
}

// returns the display buffer index (+0x84)
u8 Banana_DispGetBufIndex_80101444(Obj *obj) {
    return obj->bufIndex;
}
