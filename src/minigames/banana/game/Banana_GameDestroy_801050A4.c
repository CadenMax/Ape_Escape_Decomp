#include "ctx.h"

typedef struct {
    u8 pad0[8];
    s16 delta;
    s16 pad;
    void (*fn)(void *, s32);
} VT;

typedef struct {
    u8 pad[0x24C];
    VT *vt;
} Sub250;

typedef struct {
    u8 pad0[0x234];
    Sub250 unk234[2];
    Sub250 unk6D4;
    u8 pad924[0x596C - 0x924];
    u8 unk596C[0x85F0 - 0x596C];
    u8 *unk85F0;
} Obj;

extern u8 D_80100174_gameVtable[];
extern void Banana_CaptionDestroy_80106610(void *, s32);
extern void Banana_DebugTextDestroy_801070B0(void *, s32);
extern void Banana_DancerDestroy_80102300(Sub250 *, s32);
extern void Banana_BgDestroy_80101E48(Obj *, s32);
extern void func_80111D40(Obj *);

void Banana_GameDestroy_801050A4(Obj *obj, s32 flags) {
    Sub250 *p;
    Sub250 *base;

    obj->unk85F0 = D_80100174_gameVtable;
    Banana_CaptionDestroy_80106610(obj->unk596C, 2);
    Banana_DebugTextDestroy_801070B0(obj->pad924, 2);
    Banana_DancerDestroy_80102300(&obj->unk6D4, 2);
    base = obj->unk234;
    if (base != 0) {
        p = base + 2;
        if (base != p) {
            Sub250 *b = base;
            do {
                p--;
                p->vt->fn((u8 *)p + p->vt->delta, 2);
            } while (b != p);
        }
    }
    Banana_BgDestroy_80101E48(obj, 2);
    if (flags & 1) {
        func_80111D40(obj);
    }
}
