#include "ctx.h"

typedef struct Struct80140968 {
    s16 unk0; // 0x00
    s16 state;                          // 0x02 Mechanism.state
    s16 unk4; // 0x04
    s16 timer;                          // 0x06 frame counter
    s16 x;                              // 0x08 base position (Update Ent.x/y/z: effects, SE position, hit test); not read here
    s16 y;                              // 0x0A (Update Ent.y); not read here
    s16 z;                              // 0x0C (Update Ent.z); not read here
    s16 unkE; // 0x0E
    s16 unk10; // 0x10
    s16 loopSE;                         // Sound_PlayLooped handle of the SE 0xB2 loop (-1 = none)
    s16 waitFrames;                     // frames state 0 lasts (state 1 once timer passes it); random 0-7 x 30, re-rolled when state 3 ends
} Struct80140968;

extern u16 D_800AE9D0_rand1;

s32 Mechanism_GeyserInit_80140968(Struct80140968 *ent) {
    u16 rnd;

    ent->state = 0;
    ent->timer = 0;
    ent->loopSE = -1;
    rnd = (D_800AE9D0_rand1 * 5) + 1;
    D_800AE9D0_rand1 = rnd;
    ent->waitFrames = (s16) (((rnd >> 8) & 7) * 0x1E);
    return 0;
}
