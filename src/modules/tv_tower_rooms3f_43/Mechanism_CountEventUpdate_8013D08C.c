#include "ctx.h"
#include "game.h"
#include "roomobj.h"

typedef struct Slot8013D08C {
    char pad0[0x16];
    s16 count;                          // 0x16 Mechanism.unk16
} Slot8013D08C;

typedef struct Arg8013D08C {
    char pad0[2];
    s16 state;                          // 0x02 Mechanism.state: 0 waiting, 1 count reached, 2 fired
    char pad4[4];
    s16 watchEntry;                     // spawn entry whose count is compared with threshold
    s16 threshold;                      // the count must exceed this
    s16 eventCam;                       // event camera number + 1 (0 = none)
    s16 target1;                        // first spawn entry triggered
    s16 target2;                        // second spawn entry triggered
} Arg8013D08C;

extern Game D_800EC410_game;
extern void Mechanism_Trigger_8008FD10(s32, Arg8013D08C *);
extern void EventCam_Start_8004D3BC(s32);

s32 Mechanism_CountEventUpdate_8013D08C(Arg8013D08C *g) {
    Slot8013D08C *p;

    switch (g->state) {
    case 0:
        p = (Slot8013D08C *)((char *)D_800EC410_game.mechanisms + g->watchEntry * 0x18);
        if (p->count > g->threshold && D_800EC410_game.playerMode == 8) {
            g->state = 1;
        }
        break;
    case 1:
        if (D_800EC410_game.playerMode == 0) {
            Mechanism_Trigger_8008FD10(g->target1, g);
            Mechanism_Trigger_8008FD10(g->target2, g);
            g->state = 2;

            if (D_800EC410_game.gameMode != 0x13) {
                if (g->eventCam > 0) {
                    EventCam_Start_8004D3BC(g->eventCam - 1);
                    D_800EC410_game.freezeFlags = 7;
                }
            }
        }
        break;
    case 2:
        break;
    }

    return 0;
}
