#include "ctx.h"

typedef struct {
    s32 state[19];
    u8 pad4C[2];
    u8 unk4E[2];
    s16 unk50[2];
} Obj;

extern s32 D_80118CA8[2];
extern u8 D_80118CB0[8];
extern s32 func_80111E40(s32);
extern void func_8010180C(Obj *, s32, s32);
extern s32 func_80112174(s32, u8 *);
extern void func_80101768(Obj *, s32, s32, s32);
extern void func_801121F4(s32, s16 *, s32);

void func_801015A4(Obj *o, s32 i) {
    switch (func_80111E40(*(D_80118CA8 + i))) {
    case 0:
        if (((s32 *)o)[i] != 0) {
            func_8010180C(o, i, 0);
        }
        ((s32 *)o)[i] = 0;
        o->unk4E[i] = 1;
        break;
    case 2:
        if (((s32 *)o)[i] == 0) {
            ((s32 *)o)[i] = 1;
            func_8010180C(o, i, 1);
        }
        break;
    case 6:
        if (((s32 *)o)[i] == 0) {
            ((s32 *)o)[i] = 2;
        }
        if (o->unk4E[i] != 0 && func_80112174(D_80118CA8[i], D_80118CB0) != 0) {
            o->unk4E[i] = 0;
        }
        break;
    case 1:
    case 3:
    case 4:
    case 5:
        break;
    }
    if (((s32 *)o)[i] == 2) {
        func_80101768(o, D_80118CA8[i], 1, 2);
        ((s32 *)o)[i] = 3;
        func_8010180C(o, i, 1);
        func_801121F4(D_80118CA8[i], &o->unk50[i], 2);
        o->unk4E[i] = 1;
    }
}
