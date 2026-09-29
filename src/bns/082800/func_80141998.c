#include "ctx.h"
typedef struct { u16 start, end; } Animation;
typedef struct { u8 pad0[0x5C]; u16 frame; u8 pad5E[0x21]; u8 animation; u8 state; u8 pad81[7]; Animation *animations; } Actor;
extern u16 D_800AE9D0;
extern void Obj_Countdown_800558AC(Actor *, s32);
void func_80141998(Actor *actor) {
    u16 random;
    actor->state = 1;
    actor->animation = 0;
    D_800AE9D0 = D_800AE9D0 * 5 + 1;
    random = D_800AE9D0;
    actor->frame = actor->animations[0].start;
    Obj_Countdown_800558AC(actor, (random >> 9) + 0x40);
}
