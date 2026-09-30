#include "ctx.h"

typedef struct {
    u8 pad[0x250];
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
extern void Banana_BgCreate_80101E34(Obj *);
extern void Banana_DancerCreate_801022EC(Sub250 *);
extern void Banana_DebugTextCreate_8010709C(void *);
extern void Banana_CaptionCreate_801065F4(void *);

Obj *Banana_GameCreate_80105014(Obj *obj) {
    Sub250 *p;
    s32 i;
    obj->unk85F0 = D_80100174_gameVtable;
    Banana_BgCreate_80101E34(obj);
    p = obj->unk234;
    for (i = 1; i != -1; i--) {
        Banana_DancerCreate_801022EC(p);
        p++;
    }
    Banana_DancerCreate_801022EC(&obj->unk6D4);
    Banana_DebugTextCreate_8010709C(obj->pad924);
    Banana_CaptionCreate_801065F4(obj->unk596C);
    return obj;
}
