#include "ctx.h"
#include "game.h"
#include "roomobj.h"

typedef struct Entity {
    s16 unk0;
    s16 state;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    s16 unkA;
    s16 unkC;
    s16 unkE;
    s16 unk10;
} Entity;

extern Game D_800EC410_game;
extern void Gimmick_Trigger_8008FD10(s32, Entity *);
extern void EventCam_Start_8004D3BC(s32);

s32 Gimmick_TriggerOnCountUpdate_8013EE2C(Entity *arg0) {
    s16 t;

    t = arg0->state;
    if (t != 1) {
        if (t < 2) {
            if (t == 0) {
                SpawnEntry *e;

                e = (SpawnEntry *)((u8 *)D_800EC410_game.spawnEntries + arg0->unk8 * sizeof(SpawnEntry));
                if (e->count > arg0->unkA) {
                    if (D_800EC410_game.playerMode == 8) {
                        arg0->state = 1;
                    }
                }
            }
        }
    } else {
        if (D_800EC410_game.playerMode == 0) {
            Gimmick_Trigger_8008FD10(arg0->unkE, arg0);
            Gimmick_Trigger_8008FD10(arg0->unk10, arg0);
            if (arg0->unkC > 0) {
                EventCam_Start_8004D3BC(arg0->unkC - 1);
                D_800EC410_game.freezeFlags = 7;
            }
            arg0->state = 2;
        }
    }
    return 0;
}
