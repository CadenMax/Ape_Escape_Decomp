#include "ctx.h"

typedef struct Entity {
    u8 unk00[0x8F];
    u8 unk8F;
} Entity;

extern void func_8013D858(Entity *, s32, s32);
extern void Obj_PlaySE_80055424(Entity *, s32);

void func_8013DDBC(Entity *arg0) {
    u8 temp;

    temp = arg0->unk8F + 1;
    arg0->unk8F = temp;
    if (temp < 2) {
        func_8013D858(arg0, 0x46, 0xA0);
        Obj_PlaySE_80055424(arg0, 0x4B);
    } else {
        Obj_PlaySE_80055424(arg0, 0x48);
    }
}
