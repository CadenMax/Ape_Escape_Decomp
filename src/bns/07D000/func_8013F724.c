#include "ctx.h"

typedef struct Entity {
    char pad0[0xA8];
    s16 unkA8;
    char padAA[0xE0 - 0xAA];
    u32 unkE0;
} Entity;

extern void Obj_PlaySE_80055424(Entity *, s32);

void func_8013F724(Entity *arg0, s32 arg1) {
    arg0->unkA8 = (s16) (arg1 * 8);
    arg0->unkE0 &= 0xFFFEFFFF;
    Obj_PlaySE_80055424(arg0, 0xA8);
}
