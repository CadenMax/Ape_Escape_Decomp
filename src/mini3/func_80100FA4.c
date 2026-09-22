#include "ctx.h"

typedef struct {
    s16 x;
    s16 y;
    s16 w;
    s16 h;
} MyRect;

typedef struct {
    u8 pad0[0x16C];
    void (*unk16C)();
} Obj;

extern void func_80100000();
extern void func_801084F0(s32);
extern void func_801089F0(MyRect *, s32, s32, s32);
extern void func_8010886C(s32);
extern void func_80110F90(s32);

Obj *func_80100FA4(Obj *obj) {
    MyRect rect;

    obj->unk16C = func_80100000;
    func_801084F0(0);
    rect.x = 0;
    rect.y = 0;
    rect.w = 0x400;
    rect.h = 0x200;
    func_801089F0(&rect, 0, 0, 0);
    func_8010886C(0);
    func_80110F90(0);
    rect.x = 0;
    rect.y = 0;
    rect.w = 0x400;
    rect.h = 0x200;
    func_801089F0(&rect, 0, 0, 0);
    func_8010886C(0);
    func_80110F90(0);
    return obj;
}
