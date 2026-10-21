#include "ctx.h"
#include "game.h"
#include "roomobj.h"

typedef struct Unk8013D000 {
    s16 type;                           // 0x00 Mechanism.type
    s16 state;                          // 0x02 Mechanism.state
    s16 roomObj;                        // 0x04 Mechanism.roomObj
    s16 unk6;
    s16 watchEntry;                     // spawn entry whose count is compared with threshold
    s16 threshold;                      // the count must exceed this
    s16 eventCam;                       // event camera number + 1 (0 = none); started by the Update
    s16 target1;                        // first spawn entry triggered
    s16 target2;                        // second spawn entry triggered
} Unk8013D000;

extern Game D_800EC410_game;

extern s32 Mechanism_Trigger_8008FD10(s16, Unk8013D000 *);

s32 Mechanism_CountEventInit_8013D000(Unk8013D000 *g) {
    Mechanism *e = &D_800EC410_game.mechanisms[g->watchEntry];

    if (e->unk16 > g->threshold) {
        Mechanism_Trigger_8008FD10(g->target1, g);
        Mechanism_Trigger_8008FD10(g->target2, g);
        g->state = 2;
    } else {
        g->state = 0;
    }

    return 0;
}
