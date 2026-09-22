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

extern u8 D_80100174[];
extern void func_80101E34(Obj *);
extern void func_801022EC(Sub250 *);
extern void func_8010709C(void *);
extern void func_801065F4(void *);

Obj *func_80105014(Obj *obj) {
    Sub250 *p;
    s32 i;
    obj->unk85F0 = D_80100174;
    func_80101E34(obj);
    p = obj->unk234;
    for (i = 1; i != -1; i--) {
        func_801022EC(p);
        p++;
    }
    func_801022EC(&obj->unk6D4);
    func_8010709C(obj->pad924);
    func_801065F4(obj->unk596C);
    return obj;
}
