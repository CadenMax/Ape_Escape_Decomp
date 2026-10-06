#include "ctx.h"

typedef struct Struct80104234 {
    u8 pad[0x243];
    u8 jumpMode;                        // 0 idle, 1 start, 2 running (Banana_DancerJump_80103F58)
    u8 seq0Pos;                         // Banana_DancerLiftFoot_8010415C seq[0].pos: index into D_80115DDC_footLiftTable
    u8 seq0Mode;                        // Banana_DancerLiftFoot_8010415C seq[0].mode: 1 start, 2 stepping footLiftTable, 0 done
    u8 seq1Pos;                         // Banana_DancerLiftFoot_8010415C seq[1].pos: index into D_80115DDC_footLiftTable
    u8 seq1Mode;                        // Banana_DancerLiftFoot_8010415C seq[1].mode: 1 start, 2 stepping footLiftTable, 0 done
    u8 move;                            // 0 none, 1 lift foot 0, 2 lift foot 1, 3 jump
} Struct80104234;

void Banana_DancerSetMove_80104234(Struct80104234 *d, u8 move) {
    s32 one;

    one = 1;
    // volatile: makes the switch reload move from d instead of using the u8 argument; needed for the byte match
    *(volatile u8 *)&d->move = move;
    switch (d->move) {
    case 0:
        d->seq0Mode = 0;
        d->seq1Mode = 0;
        d->jumpMode = 0;
        return;
    case 1:
        d->seq0Mode = one;
        return;
    case 2:
        d->seq1Mode = one;
        return;
    case 3:
        d->jumpMode = one;
        return;
    }
}
