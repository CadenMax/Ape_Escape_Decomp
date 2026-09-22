#include "ctx.h"

typedef struct {
    u8 pad0[0x85D4];
    u8 unk85D4;
} Obj;

extern void func_80105378(Obj *);
extern void func_8010572C(Obj *);
extern s32 func_80107840(void);
extern void func_80104234(void *, u8);

void func_8010527C(Obj *o) {
    switch (o->unk85D4) {
    case 0:
        func_80105378(o);
        break;
    case 1:
        func_8010572C(o);
        break;
    case 2:
        break;
    }
}

void func_801052D4(Obj *o) {
    func_80104234((u8 *)o + 0x234, func_80107840() % 4);
    func_80104234((u8 *)o + 0x484, func_80107840() % 4);
    func_80104234((u8 *)o + 0x6D4, func_80107840() % 4);
}
