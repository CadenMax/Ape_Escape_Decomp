#include "ctx.h"
#include "game.h"
#include "roomobj.h"

typedef struct Anim {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    s16 unkA;
    s16 unkC;
} Anim;

extern Game D_800EC410_game;
extern s16 D_800AFB00_slideZFlag;

// D_800AFB00_slideZFlag (cleared by Gimmicks_ClearSavedStates) carries this across rooms: Gimmick_HideOnFlagInit (room 0x2D) and Gimmick_SpinOnFlagInit (room 0x2E) read it.
s32 Gimmick_SlideZUpdate_80143068(Anim *arg0) {
    RoomObj *ent;
    SpawnEntry *sub;
    s32 max;
    s16 t;
    s32 v;
    s32 st;

    ent = &D_800EC410_game.roomObjs[arg0->unk4];
    st = arg0->unk2;
    if (st != 1) {
        if (st < 2) {
            if (st == 0) {
                sub = &D_800EC410_game.spawnEntries[arg0->unk8];
                v = sub->state;
                if (v == 1) {
                    arg0->unk2 = v;
                    arg0->unk6 = 0;
                    D_800AFB00_slideZFlag = v;
                }
            }
        }
    } else {
        max = arg0->unkA;
        arg0->unk6 = arg0->unk6 + 1;
        t = arg0->unk6;
        if (max < t) {
            arg0->unk2 = 2;
            arg0->unk6 = 0;
            ent->z = ent->baseZ + arg0->unkC;
        } else {
            ent->z = ent->baseZ + (t * arg0->unkC) / max;
        }
    }
    return 0;
}
