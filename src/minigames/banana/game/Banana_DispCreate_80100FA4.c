#include "ctx.h"

typedef struct {
    s16 x;
    s16 y;
    s16 w;
    s16 h;
} MyRect;

typedef struct {
    u8 pad0[0x16C];
    void (*vtable)();                   // C++ vtable pointer (D_80100000_dispVtable)
} Obj;

extern void D_80100000_dispVtable();
extern void ResetGraph_801084F0(s32);
extern void ClearImage_801089F0(MyRect *, s32, s32, s32);
extern void DrawSync_8010886C(s32);
extern void func_80110F90(s32);

Obj *Banana_DispCreate_80100FA4(Obj *obj) {
    MyRect rect;

    obj->vtable = D_80100000_dispVtable;
    ResetGraph_801084F0(0);
    rect.x = 0;
    rect.y = 0;
    rect.w = 0x400;
    rect.h = 0x200;
    ClearImage_801089F0(&rect, 0, 0, 0);
    DrawSync_8010886C(0);
    func_80110F90(0);
    rect.x = 0;
    rect.y = 0;
    rect.w = 0x400;
    rect.h = 0x200;
    ClearImage_801089F0(&rect, 0, 0, 0);
    DrawSync_8010886C(0);
    func_80110F90(0);
    return obj;
}
