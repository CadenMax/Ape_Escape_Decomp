#include "ctx.h"

typedef struct Thing {
    char pad[0x9A];
    s16 unk9A;
    s16 unk9C;
    s16 unk9E;
} Thing;

extern s32 D_8014115C;
extern s32 func_80056030(Thing *, s32, s32, s32);
extern void func_80056258(Thing *, s32, s32, s32, s32);

void func_8013E284(Thing *arg0) {
    s32 tmp;
    tmp = (s16) func_80056030(arg0, 5, 2, 6);
    func_80056258(arg0, arg0->unk9A, arg0->unk9E, D_8014115C, tmp);
}
