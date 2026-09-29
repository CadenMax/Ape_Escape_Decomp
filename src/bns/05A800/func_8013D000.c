#include "ctx.h"

typedef struct Unk8013D000 {
    u8 pad0[0x50];
    u32 unk50;
} Unk8013D000;

extern void func_80056E70(Unk8013D000 *, s32, s32);
extern void Obj_PlaySE_80055424(Unk8013D000 *, s32);

void func_8013D000(Unk8013D000 *arg0) {
    if ((arg0->unk50 >> 28) == 0xB) {
        func_80056E70(arg0, 2, 1);
        Obj_PlaySE_80055424(arg0, 0xAC);
    }
}
