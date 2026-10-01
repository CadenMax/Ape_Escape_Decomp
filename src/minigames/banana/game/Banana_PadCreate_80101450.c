#include "ctx.h"

typedef struct {
    s32 unk0;
    s32 unk4;
    u8 unk8[0x44];
    s32 unk4C;
    u8 unk50[4];
    s32 unk54;
    s32 unk58;
    s32 unk5C;
    s32 unk60;
    u8 unk64[0xC];
    u8 *unk70;
} Obj;

extern u8 D_80100010_padVtable[];
extern void func_801077E0(void *, s32);
//  C++ constructor: vtable, three bzero'd members, zeroed fields; returns this.
//    The identical if/else arms (merged by cross-jumping) split the cse block so the
//    stores go through the returned copy in v0, as in the original.
Obj *Banana_PadCreate_80101450(Obj *obj) {
    Obj *r;

    obj->unk70 = D_80100010_padVtable;
    func_801077E0(obj->unk64, 4);
    func_801077E0(obj->unk8, 0x44);
    func_801077E0(obj->unk50, 4);
    r = obj;
    r->unk60 = 0;
    r->unk5C = 0;
    r->unk58 = 0;
    r->unk54 = 0;
    r->unk0 = 0;
    if (r) {
        r->unk4 = 0;
    } else {
        r->unk4 = 0;
    }
    return r;
}
