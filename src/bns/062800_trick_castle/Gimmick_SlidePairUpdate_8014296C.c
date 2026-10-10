#include "ctx.h"
#include "roommodel.h"
#include "game.h"
#include "roomobj.h"

typedef struct Actor {
    s16 unk0;
    s16 state;                          // 0x02 SpawnEntry.state: 0 waiting, 1 sliding, 2 ramping RoomObj.unk2E, 3 done
    s16 roomObj;                        // 0x04 SpawnEntry.roomObj (first of the two objects; the second is roomObj + 1)
    s16 timer;                          // frame counter of the slide and then of the unk2E ramp
    s16 watchEntry;                     // spawn entry whose state 1 starts the slide
    s16 duration;                       // slide length in frames
    s16 offsetZ;                        // z distance both objects slide from baseZ
    s16 rampEnd;                        // end value of the RoomObj.unk2E ramp on both objects (runs from 360 down to it); the Init writes it straight in when already triggered; unk2E is a spin period in frames for kinds 2-5 with shape 0x3000 (include/roomobj.h)
    s16 rampDuration;                   // length in frames of the unk2E ramp (state 2; state 3 when the timer passes it)
    s16 unk12;
    s16 loopSE;                         // handle of loop SE 0x7F while sliding
} Actor;

extern Game D_800EC410_game;
extern RoomModel *D_800B4E24_roomModels;

extern s16 Sound_PlayLooped_800879B8(s32, s32);
extern void Sound_StopSE_80088144(s32, s32);
extern void Sound_PlaySE_800878D0(s32);

s32 Gimmick_SlidePairUpdate_8014296C(Actor *p) {
    RoomObj *ent;
    SpawnEntry *sb;
    s32 state;
    s32 lim;
    s32 idx;
    s32 idx2;
    s16 pos;
    s16 pos2;

    ent = &D_800EC410_game.roomObjs[p->roomObj];

    switch (p->state) {
    case 0:
        sb = &D_800EC410_game.gimmickEntries[p->watchEntry];
        state = sb->state;
        if (state == 1) {
            p->state = state;
            p->timer = 0;
            p->loopSE = Sound_PlayLooped_800879B8(0, 0x7F);
        }
        break;
    case 1:
        lim = p->duration;
        p->timer = p->timer + 1;
        if (lim < p->timer) {
            p->state = 2;
            p->timer = 0;
            Sound_StopSE_80088144(0x7F, p->loopSE);
            Sound_PlaySE_800878D0(0x6B);
            ent->z = ent->baseZ + p->offsetZ;
            ent->baseZ = ent->z;
            ent = &D_800EC410_game.roomObjs[p->roomObj + 1];
            pos = ent->baseZ + p->offsetZ;
            idx = ent->model;
            ent->z = pos;
            if (idx >= 0) {
                D_800B4E24_roomModels[idx].posZ = pos;
            }
            ent->baseZ = ent->z;
        } else {
            ent->z = ent->baseZ + p->timer * p->offsetZ / lim;
            ent = &D_800EC410_game.roomObjs[p->roomObj + 1];
            pos2 = ent->baseZ + p->timer * p->offsetZ / p->duration;
            idx2 = ent->model;
            ent->z = pos2;
            if (idx2 >= 0) {
                D_800B4E24_roomModels[idx2].posZ = pos2;
            }
        }
        break;
    case 2:
        p->timer = p->timer + 1;
        if (p->rampDuration < p->timer) {
            p->state = 3;
            p->timer = p->rampDuration;
        }
        ent->unk2E = 0x168 - p->timer * (0x168 - p->rampEnd) / p->rampDuration;
        ent = &D_800EC410_game.roomObjs[p->roomObj + 1];
        ent->unk2E = 0x168 - p->timer * (0x168 - p->rampEnd) / p->rampDuration;
        break;
    }
    return 0;
}
