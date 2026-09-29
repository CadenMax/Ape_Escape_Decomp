#include "ctx.h"

typedef struct Entity {
    u8 unk00[0x8F];
    u8 unk8F;
} Entity;

extern void func_8014017C(Entity *, s32, s32);
extern void Obj_PlaySE_80055424(Entity *, s32);

void func_801406E8(Entity *arg0) {
    arg0->unk8F++;
    if ((u8) arg0->unk8F < 2) {
        func_8014017C(arg0, 0x46, 0xA0);
        Obj_PlaySE_80055424(arg0, 0x4B);
    } else {
        Obj_PlaySE_80055424(arg0, 0x48);
    }
}
