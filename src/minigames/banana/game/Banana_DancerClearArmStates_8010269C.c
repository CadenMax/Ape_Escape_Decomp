#include "ctx.h"

// arm input block, layout as in Banana_DancerArmInput_80103064
typedef struct {
    u8 prev;                            // arm input prev state
    u8 state;                           // arm input state
    u8 dir;
    u8 dir2;
    s8 cnt;
    s8 timer;
    u8 jx;
    u8 jy;
    s8 x;
    s8 y;
    u8 flag;
} Ent1;

typedef struct Thing {
    s8 unk0[0x22C];
    Ent1 ent[2];
} Thing;

void Banana_DancerClearArmStates_8010269C(Thing *p) {
    s32 i;

    for (i = 0; i < 2; i++) {
        p->ent[i].prev = 0;
        p->ent[i].state = 0;
    }
}
