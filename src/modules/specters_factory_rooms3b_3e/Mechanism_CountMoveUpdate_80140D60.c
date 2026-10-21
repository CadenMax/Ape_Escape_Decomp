#include "ctx.h"
#include "roommodel.h"
#include "game.h"
#include "roomobj.h"

typedef struct Ctl {
    s16 type;                           // 0x00 Mechanism.type
    s16 state;                          // 0x02 Mechanism.state: 0 follow the count, 1 hold at threshold, 2 decay by decayStep
    s16 roomObj;                        // 0x04 Mechanism.roomObj
    s16 holdTimer;                      // hold countdown at the threshold level (state 1); state 2 when < 0
    s16 watchEntry;                     // spawn entry whose count the platform's level follows (-1 = none, count 0)
    s16 threshold;                      // count at which the level stops (clamped to it) and holds for holdFrames; Init writes it into the watched entry's unk6
    s16 holdFrames;                     // hold length, loaded into holdTimer when the level reaches threshold
    s16 decayStep;                      // amount level drops per frame in state 2 (and on the frame the count falls below level in state 0, :47)
    s16 levelStepY;                     // y offset per level: y = baseY + levelStepY * level (added to y, which grows down; sign not shown)
    s16 level;                          // current level (follows the watched count, clamped to threshold, 0 = rest); y = baseY + levelStepY * level
    s16 unk14;
    s16 loopSE;                         // Sound_PlayLooped handle of the SE 0x7F loop, -1 = none
} Ctl;

extern Game D_800EC410_game;

extern s32 Sound_PlayLooped_800879B8(s32, s32);
extern s32 Sound_SetSEPosVolume_80087C0C(s32, s32, s32, RoomObj *);
extern s32 Sound_StopSE_80088144(s32, s32);
extern RoomModel *D_800B4E24_roomModels;

// A platform whose height (up or down, by the sign of levelStepY) follows another entry's count: y = baseY + levelStepY * level, level capped at threshold and held there until holdTimer (from holdFrames) runs below 0, then lowered by decayStep per frame until it meets the count again (or 0); loops SE 0x7F while level > 0.
s32 Mechanism_CountMoveUpdate_80140D60(Ctl *e) {
    RoomObj *obj;
    Mechanism *pb;
    s32 count;
    u16 level;

    count = 0;
    obj = &D_800EC410_game.roomObjs[e->roomObj];

    if (e->watchEntry >= 0) {
        pb = &D_800EC410_game.mechanisms[e->watchEntry];
        count = pb->unk16;
    }

    switch (e->state) {
    case 0:
        level = e->level;
        if (count < e->level) {
            e->state = 2;
            e->level = level - e->decayStep;
        } else {
            e->level = count;

            if (count >= e->threshold) {
                e->level = e->threshold;
                e->state = 1;
                e->holdTimer = e->holdFrames;
            }
        }
        break;
    case 1:
        e->holdTimer = e->holdTimer - 1;
        if (e->holdTimer < 0) {
            e->state = 2;
        }
        break;
    case 2:
        e->level = e->level - e->decayStep;
        if (e->level < count) {
            e->level = count;

            if (count >= e->threshold) {
                e->level = e->threshold;
                e->state = 1;
                e->holdTimer = e->holdFrames;
            } else {
                e->state = 0;
            }
        } else if (e->level < 0) {
            e->level = 0;
            e->state = 0;
        }
        break;
    }

    if (e->level > 0) {
        if (e->loopSE < 0) {
            e->loopSE = Sound_PlayLooped_800879B8(1, 0x7F);
        } else {
            Sound_SetSEPosVolume_80087C0C(0x7F, e->loopSE, 0x1800, obj);
        }
    } else {
        if (e->loopSE >= 0) {
            Sound_StopSE_80088144(0x7F, e->loopSE);
            e->loopSE = -1;
        }
    }

    obj->y = obj->baseY + (u16)e->levelStepY * (u16)e->level;

    if (obj->model >= 0) {
        D_800B4E24_roomModels[obj->model].posY = obj->baseY + (u16)e->levelStepY * (u16)e->level;
    }

    return 0;
}
