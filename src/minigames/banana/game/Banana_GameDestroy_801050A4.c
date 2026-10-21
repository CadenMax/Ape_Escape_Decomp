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
    Sub250 dancers[2];                  // dancers 0 and 1 (Banana_DancerCreate_801022EC, 0x250 bytes each); Banana_GamePlay_8010572C drives them from the pattern
    Sub250 playerDancer;                // dancer 2 (0x250 bytes); Banana_GamePlay_8010572C drives it from the pad via Banana_DancerControl_80102C50
    u8 pad924[0x596C - 0x924];
    u8 caption[0x85F0 - 0x596C];        // caption bar object (Banana_Caption*)
    u8 *vtable;                         // C++ vtable pointer (D_80100174_gameVtable)
} Obj;

extern u8 D_80100174_gameVtable[];
extern void Banana_CaptionDestroy_80106610(void *, s32);
extern void Banana_DebugTextDestroy_801070B0(void *, s32);
extern void Banana_DancerDestroy_80102300(Sub250 *, s32);
extern void Banana_BgDestroy_80101E48(Obj *, s32);
extern void __builtin_delete(Obj *);

void Banana_GameDestroy_801050A4(Obj *obj, s32 flags) {
    Sub250 *p;
    Sub250 *base;

    obj->vtable = D_80100174_gameVtable;
    Banana_CaptionDestroy_80106610(obj->caption, 2);
    Banana_DebugTextDestroy_801070B0(obj->pad924, 2);
    Banana_DancerDestroy_80102300(&obj->playerDancer, 2);
    base = obj->dancers;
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
        __builtin_delete(obj);
    }
}
