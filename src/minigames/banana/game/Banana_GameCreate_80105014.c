#include "ctx.h"

typedef struct {
    u8 pad[0x250];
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
extern void Banana_BgCreate_80101E34(Obj *);
extern void Banana_DancerCreate_801022EC(Sub250 *);
extern void Banana_DebugTextCreate_8010709C(void *);
extern void Banana_CaptionCreate_801065F4(void *);

Obj *Banana_GameCreate_80105014(Obj *obj) {
    Sub250 *p;
    s32 i;
    obj->vtable = D_80100174_gameVtable;
    Banana_BgCreate_80101E34(obj);
    p = obj->dancers;

    for (i = 1; i != -1; i--) {
        Banana_DancerCreate_801022EC(p);
        p++;
    }

    Banana_DancerCreate_801022EC(&obj->playerDancer);
    Banana_DebugTextCreate_8010709C(obj->pad924);
    Banana_CaptionCreate_801065F4(obj->caption);
    return obj;
}
