#include "ctx.h"

typedef struct Actor {
    char pad[0x80];
    s8 unk80;
    s8 pad81[0xE];
    s8 unk8F;
} Actor;

extern s32 func_80140FA0(Actor *);
extern void Obj_Countdown_800558AC(Actor *, s32);
extern void Obj_PlaySE_80055424(Actor *, s32);

s32 func_80140FD4(Actor *arg0) {
    if (func_80140FA0(arg0) != 0) {
        arg0->unk80 = 3;
        arg0->unk8F = 0;
        Obj_Countdown_800558AC(arg0, 0x1E);
        Obj_PlaySE_80055424(arg0, 0x9E);
    } else {
        return 0;
    }
    return 1;
}
