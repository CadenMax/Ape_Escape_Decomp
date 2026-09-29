#include "ctx.h"

typedef struct Struct80051DEC {
    char unk0[0x1C];
    u8 unk1C[8];
    s32 unk24;
    char pad28[0xE0 - 0x28];
    u32 unkE0;
} Struct80051DEC;

extern void Collision_Set_80071EA4(s32, void *, void *);
extern void func_8007CDE8(void *);

void func_80051DEC(Struct80051DEC *arg0) {
    u32 temp;

    if ((arg0->unkE0 & 0x4002) == 0x4002) {
        Collision_Set_80071EA4(4, &arg0->unk24, arg0);
        temp = arg0->unkE0 & ~2;
        arg0->unkE0 = temp;
        if ((temp >> 0x1B) & 1) {
            func_8007CDE8(&arg0->unk1C);
        }
    }
}
