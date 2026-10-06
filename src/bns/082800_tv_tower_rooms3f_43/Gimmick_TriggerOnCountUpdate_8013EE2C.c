#include "ctx.h"
#include "game.h"
#include "roomobj.h"

typedef struct Entity {
    s16 type;                           // 0x00 SpawnEntry.type
    s16 state;
    s16 roomObj;                        // 0x04 SpawnEntry.roomObj
    s16 unk6;
    s16 watchEntry;                     // spawn entry whose count is compared with threshold
    s16 threshold;                      // the count must exceed this
    s16 eventCam;                       // event camera number + 1 (0 = none)
    s16 target1;                        // first spawn entry triggered
    s16 target2;                        // second spawn entry triggered
} Entity;

extern Game D_800EC410_game;
extern void Gimmick_Trigger_8008FD10(s32, Entity *);
extern void EventCam_Start_8004D3BC(s32);

s32 Gimmick_TriggerOnCountUpdate_8013EE2C(Entity *g) {
    s16 t;

    t = g->state;
    if (t != 1) {
        if (t < 2) {
            if (t == 0) {
                SpawnEntry *e;

                e = (SpawnEntry *)((u8 *)D_800EC410_game.gimmickEntries + g->watchEntry * sizeof(SpawnEntry));
                if (e->unk16 > g->threshold) {
                    if (D_800EC410_game.playerMode == 8) {
                        g->state = 1;
                    }
                }
            }
        }
    } else {
        if (D_800EC410_game.playerMode == 0) {
            Gimmick_Trigger_8008FD10(g->target1, g);
            Gimmick_Trigger_8008FD10(g->target2, g);
            if (g->eventCam > 0) {
                EventCam_Start_8004D3BC(g->eventCam - 1);
                D_800EC410_game.freezeFlags = 7;
            }
            g->state = 2;
        }
    }
    return 0;
}
