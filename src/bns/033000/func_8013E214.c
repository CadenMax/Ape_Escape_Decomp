#include "ctx.h"

typedef struct {
    u8 pad00[0xB4];
    s32 unkB4;
    u8 padB8[0xC9 - 0xB8];
    u8 unkC9;
} Obj8013E214;

extern s32 func_8005830C(Obj8013E214 *, s32);
extern s32 func_80058240(Obj8013E214 *, s32, s32, s32, s32, s32, s32);
extern VECTOR D_80141168;

void func_8013E214(Obj8013E214 *arg0) {
    if (func_8005830C(arg0, 0) == 6) {
        arg0->unkC9 = 0;
        return;
    }
    arg0->unkB4 = func_80058240(arg0, 0x12C, (s16) D_80141168.vx, (s16) D_80141168.vy, (s16) D_80141168.vz, 1, 0x203);
}
