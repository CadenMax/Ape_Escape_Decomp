#include "ctx.h"

typedef struct Entity {
    char unk00[0x80];
    s8 unk80;
    char unk81[0x5F];
    s32 unkE0;
} Entity;

extern void Obj_PlaySE_80055424(Entity *arg0, s32 arg1);
extern void Obj_Countdown_800558AC(Entity *arg0, s32 arg1);

void func_8013DD14(Entity *arg0) {
    arg0->unk80 = 2;
    Obj_PlaySE_80055424(arg0, 0x6F);
    arg0->unkE0 &= ~1;
    Obj_Countdown_800558AC(arg0, 0xA);
}
