#include "ctx.h"
#include "libgpu.h"

typedef struct {
    u8 pad0[0x16C];
    void (*vtable)();                   // C++ vtable pointer (D_80100000_dispVtable)
} Obj;

extern void D_80100000_dispVtable();
extern s32 ResetGraph_801084F0(s32 mode);
extern s32 ClearImage_801089F0(RECT *rect, u8 r, u8 g, u8 b);
extern void DrawSync_8010886C(s32);
extern void VSync(s32);

Obj *Banana_DispCreate_80100FA4(Obj *obj) {
    RECT rect;

    obj->vtable = D_80100000_dispVtable;
    ResetGraph_801084F0(0);
    rect.x = 0;
    rect.y = 0;
    rect.w = 0x400;
    rect.h = 0x200;
    ClearImage_801089F0(&rect, 0, 0, 0);
    DrawSync_8010886C(0);
    VSync(0);
    rect.x = 0;
    rect.y = 0;
    rect.w = 0x400;
    rect.h = 0x200;
    ClearImage_801089F0(&rect, 0, 0, 0);
    DrawSync_8010886C(0);
    VSync(0);
    return obj;
}
