#include "ctx.h"

typedef struct {
    u8 pad0[0x1C];
    u8 unk1C[8];
    u8 unk24[0x228];
    u32 unk24C;
} Struct800B4DC8;

extern Struct800B4DC8 *D_800B4DC8_curMonkey;
extern void Collision_Set_80071EA4(s32, void *, void *);
extern void func_8007CDE8(void *);

s32 func_80033028(void) {
    Struct800B4DC8 *sp;
    u32 flags;
    s32 ret;

    sp = D_800B4DC8_curMonkey;
    flags = sp->unk24C;
    if ((flags >> 1) & 1) {
        ret = 0;
    } else {
        sp->unk24C = flags | 2;
        Collision_Set_80071EA4(3, sp->unk24, sp);
        func_8007CDE8(sp->unk1C);
        ret = 1;
    }
    return ret;
}
