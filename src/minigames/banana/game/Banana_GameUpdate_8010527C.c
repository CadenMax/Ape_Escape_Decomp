#include "ctx.h"

typedef struct {
    u8 pad0[0x85D4];
    u8 state;                           // 0 demo, 1 play (Banana_GameUpdate_8010527C also has an empty case 2)
} Obj;

extern void Banana_GameDemo_80105378(Obj *);
extern void Banana_GamePlay_8010572C(Obj *);
extern s32 func_80107840(void);
extern void Banana_DancerSetMove_80104234(void *, u8);

void Banana_GameUpdate_8010527C(Obj *o) {
    switch (o->state) {
    case 0:
        Banana_GameDemo_80105378(o);
        break;
    case 1:
        Banana_GamePlay_8010572C(o);
        break;
    case 2:
        break;
    }
}

void func_801052D4(Obj *o) {
    Banana_DancerSetMove_80104234((u8 *)o + 0x234, func_80107840() % 4);
    Banana_DancerSetMove_80104234((u8 *)o + 0x484, func_80107840() % 4);
    Banana_DancerSetMove_80104234((u8 *)o + 0x6D4, func_80107840() % 4);
}
