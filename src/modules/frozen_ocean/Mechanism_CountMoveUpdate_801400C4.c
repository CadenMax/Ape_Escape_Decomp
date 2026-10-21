#include "ctx.h"
#include "roommodel.h"
#include "game.h"
#include "roomobj.h"

typedef struct Ctrl {
    s16 type;                           // 0x00 Mechanism.type
    s16 state;                          // 0x02 Mechanism.state: 0 follow the count, 1 hold at threshold, 2 level decays toward the count / 0
    s16 roomObj;                        // 0x04 Mechanism.roomObj
    s16 holdTimer;                      // frames left holding at threshold (state 1); state 2 when < 0
    s16 watchEntry;                     // spawn entry whose count the platform's level follows (-1 = none, count 0)
    s16 threshold;                      // count at which the level stops and holds; Init writes it into the watched entry's unk6
    s16 holdFrames;                     // frames the platform holds at threshold (loaded into holdTimer)
    s16 decayStep;                      // amount level drops per frame in state 2 (and on the first frame the count falls below it)
    s16 levelStepY;                     // y offset per level: y = restY + levelStepY * level (added to y, which grows down; the sign is room data: +1 in room 0x1D, where the platforms go down, seen in the running game)
    s16 level;                          // current level (follows the watched count, clamped to threshold, 0 = rest)
    s16 restY;                          // the room object's y at init; y = restY + levelStepY * level, so the y at level 0 (state 2 decays level to 0)
    s16 carryEntry;                     // spawn entry whose model moves with the platform (-1 = none): that entry's model (its unkC) gets posY = its unk8 + levelStepY * level; Mechanism_SpinBarInit stores its model's posY in unk8 and its model in unkC, the layout read here; in room 0x1D entry 6 (platform object 33, model 73) carries entry 5, the SpinBar (model 74), and entries 7 / 8 carry nothing (seen in PCSX-Redux, in-game tests round 14)
} Ctrl;

extern Game D_800EC410_game;
extern RoomModel *D_800B4E24_roomModels;
extern s16 D_80141B3C_countMoveSe;

extern s16 Sound_PlayLooped_800879B8(s32, s32);
extern void Sound_SetSEPosVolume_80087C0C(s32, s32, s32, void *);
extern void Sound_StopSE_80088144(s32, s32);

s32 Mechanism_CountMoveUpdate_801400C4(Ctrl *p) {
    RoomObj *sp;
    Mechanism *ep;
    s32 val;
    s32 idx;
    u16 t;

    val = 0;
    sp = &D_800EC410_game.roomObjs[p->roomObj];

    if (p->watchEntry >= 0) {
        ep = &D_800EC410_game.mechanisms[p->watchEntry];
        val = ep->unk16;
    }

    switch (p->state) {
    case 0:
        t = p->level;

        if (val < p->level) {
            p->state = 2;
            p->level = t - p->decayStep;
        } else {
            p->level = val;

            if (val < p->threshold) {
                break;
            }

            p->level = p->threshold;
            p->state = 1;
            p->holdTimer = p->holdFrames;
        }
        break;
    case 1:
        p->holdTimer--;
        if (p->holdTimer < 0) {
            p->state = 2;
        }
        break;
    case 2:
        p->level -= p->decayStep;
        if (p->level < val) {
            p->level = val;

            if (val < p->threshold) {
                p->state = 0;
                break;
            }

            p->level = p->threshold;
            p->state = 1;
            p->holdTimer = p->holdFrames;
        } else if (p->level < 0) {
            p->level = 0;
            p->state = 0;
        }
        break;
    }

    if (p->level > 0) {
        if (D_80141B3C_countMoveSe < 0) {
            D_80141B3C_countMoveSe = Sound_PlayLooped_800879B8(1, 0x7F);
        } else {
            Sound_SetSEPosVolume_80087C0C(0x7F, D_80141B3C_countMoveSe, 0x2000, sp);
        }
    } else if (D_80141B3C_countMoveSe >= 0) {
        Sound_StopSE_80088144(0x7F, D_80141B3C_countMoveSe);
        D_80141B3C_countMoveSe = -1;
    }

    sp->y = p->restY + p->levelStepY * p->level;
    idx = sp->model;
    sp->baseY = p->restY + p->levelStepY * p->level;
    sp->phase = 0;

    if (idx >= 0) {
        D_800B4E24_roomModels[idx].posY = p->restY + p->levelStepY * p->level;
    }

    if (p->carryEntry >= 0) {
        ep = &D_800EC410_game.mechanisms[p->carryEntry];
        idx = ep->unkC;
        if (idx >= 0) {
            D_800B4E24_roomModels[idx].posY = ep->unk8 + p->levelStepY * p->level;
        }
    }

    return 0;
}
