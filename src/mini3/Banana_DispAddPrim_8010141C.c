#include "ctx.h"

typedef struct {
    u8 pad0[0x80];
    s32 *unk80;
    u8 unk84;
} Obj;

extern void func_8010D7F0(s32 *);

void Banana_DispAddPrim_8010141C(Obj *obj, s32 arg1, s32 arg2) {
    func_8010D7F0(&obj->unk80[arg2]);
}

u8 func_80101444(Obj *obj) {
    return obj->unk84;
}
