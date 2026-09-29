#include "ctx.h"

typedef struct Entity {
    u8 unk00[0x24];
    u8 unk24[0xBC];
    u32 unkE0;
} Entity;

extern u16 D_800AE9D0;

extern void func_80070BD0(void *, s32, s32, s32);
extern void Obj_PlaySE_80055424(Entity *, s32);

void func_8013DBBC(Entity *arg0) {
    u32 temp;

    if (((arg0->unkE0 >> 2) & 1) == 0) {
        func_80070BD0(&arg0->unk24, 1, 0, 0x64);
    }
    temp = D_800AE9D0 * 5 + 1;
    D_800AE9D0 = temp;
    if (((temp >> 8) & 0xF) == 0) {
        Obj_PlaySE_80055424(arg0, 0x5B);
    }
}
