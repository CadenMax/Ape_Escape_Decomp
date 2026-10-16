#include "ctx.h"
#include "game.h"
#include "roomobj.h"

typedef struct {
    s16 type;                           // 0x00 SpawnEntry.type
    s16 state;                          // 0x02 SpawnEntry.state
    s16 roomObj;                        // 0x04 SpawnEntry.roomObj
    s16 timer;                          // frames into the 30-frame ease
    s16 watchEntry;                     // spawn entry whose nonzero state starts the ease
    s16 easeTarget;                     // value both room objects' unk2A are eased to over 30 frames: their spin period (roomobj.h unk2A for spin shapes; seen in the running game, the spin phase wraps at the new value after the ease)
    s16 unkC;
    s16 unkE;
    s16 unk10;
    s16 loopSE;                         // loop SE 0xB4 handle
    s16 easeStart0;                     // roomObjs[roomObj].unk2A at room start, the start of the ease
    s16 easeStart1;                     // roomObjs[roomObj + 1].unk2A at room start, the start of the ease
} StructA;

extern Game D_800EC410_game;
extern void Gimmick_SpinEaseEffects_801426B0(s32);
extern void Sound_StopSE_80088144(s32, s32);
extern void Sound_ScaleSEVolume_80087C7C(s32, s32, s32, s32);

s32 Gimmick_SpinEaseUpdate_8013E3A4(StructA *g) {
    RoomObj *obj;
    SpawnEntry *e;
    s16 slot;

    if (g->state != 1) {
        if (g->state < 2) {
            if (g->state == 0) {
                slot = g->watchEntry;
                e = D_800EC410_game.gimmickEntries + slot;
                if (e->state != 0) {
                    g->state = 1;
                    g->timer = 0;
                }
                Gimmick_SpinEaseEffects_801426B0(slot);
            }
        }
    } else {
        g->timer++;
        if (g->timer >= 30) {
            g->state = 2;
            Sound_StopSE_80088144(0xB4, g->loopSE);
            obj = D_800EC410_game.roomObjs + g->roomObj;
            obj->unk2A = g->easeTarget;
            obj = &D_800EC410_game.roomObjs[g->roomObj + 1];
            obj->unk2A = g->easeTarget;
        } else {
            Sound_ScaleSEVolume_80087C7C(0xB4, g->loopSE, 30 - g->timer, 30);
            obj = D_800EC410_game.roomObjs + g->roomObj;
            obj->unk2A = g->easeStart0 + (g->easeTarget - g->easeStart0) * g->timer / 30;
            obj = &D_800EC410_game.roomObjs[g->roomObj + 1];
            obj->unk2A = g->easeStart1 + (g->easeTarget - g->easeStart1) * g->timer / 30;
        }
    }
    return 0;
}
