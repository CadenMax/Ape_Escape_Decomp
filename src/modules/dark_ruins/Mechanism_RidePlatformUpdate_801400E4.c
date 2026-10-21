#include "ctx.h"
#include "player.h"
#include "game.h"
#include "roomobj.h"

typedef struct Obj {
    s16 type;                           // 0x00 Mechanism.type
    s16 state; // 0x02
    s16 index; // 0x04
    s16 steppedOn;                      // 1 once Spike has stood on it; cleared when he stands on no room object; a run starts only from 0
    s16 unk8; // 0x08
    s16 unkA; // 0x0A
    s16 endStep;                        // the outbound run stops when RoomObj.unk32 reaches endStep * 2 + 1
    s16 unkE; // 0x0E
    s16 unk10; // 0x10
    s16 unk12; // 0x12
    s16 unk14; // 0x14
    s16 loopSE;                         // handle of loop SE 0x7C while it moves
} Obj;

extern Game D_800EC410_game;
extern Player D_800EC2A0_player;
extern s16 D_800EC2F8_playerFloorObj;

extern s32 Sound_PlayLooped_800879B8(s32, s32);
extern void Sound_StopSE_80088144(s32, s32);
extern void Sound_PlaySEAt_80087AF8(s32, RoomObj *);
extern void Mechanism_RidePlatformStepPath_80140368(RoomObj *);

// D_800EC2F8_playerFloorObj is player.floorObj (+0x58), the room object Spike stands on. In state 0, if Spike is at
// posY >= -0xBFF and posZ >= -0x1FFF, the platform is stepped straight to the end of its outbound run (state 2).
s32 Mechanism_RidePlatformUpdate_801400E4(Obj *g) {
    RoomObj *obj;
    s16 idx;

    idx = g->index;
    obj = &D_800EC410_game.roomObjs[idx];

    switch (g->state) {
    case 0:
        if (D_800EC2A0_player.posY >= -0xBFF && D_800EC2A0_player.posZ >= -0x1FFF) {
            g->state = 2;

            while (obj->unk32 < g->endStep * 2 + 1) {
                Mechanism_RidePlatformStepPath_80140368(obj);
            }
        } else if ((D_800EC2F8_playerFloorObj == g->index) && (g->steppedOn == 0)) {
            obj->flags = (obj->flags & 0xFFF0) | 2;
            g->steppedOn = 1;
            g->state = 1;
            Sound_PlaySEAt_80087AF8(0x80, obj);
            g->loopSE = Sound_PlayLooped_800879B8(0, 0x7C);
        } else if ((D_800EC2F8_playerFloorObj < 0) && (g->steppedOn != 0)) {
            g->steppedOn = 0;
        }
        break;
    case 1:
        if (obj->unk32 >= g->endStep * 2 + 1) {
            obj->flags = (obj->flags & 0xFFF0) | 1;
            g->state = 2;
            Sound_PlaySEAt_80087AF8(0x80, obj);
            Sound_StopSE_80088144(0x7C, g->loopSE);
            g->steppedOn = (D_800EC2F8_playerFloorObj == g->index);
        }
        break;
    case 2:
        if ((D_800EC2F8_playerFloorObj == idx) && (g->steppedOn == 0)) {
            obj->flags = (obj->flags & 0xFFF0) | 2;
            g->state = 3;
            g->steppedOn = 1;
            Sound_PlaySEAt_80087AF8(0x80, obj);
            g->loopSE = Sound_PlayLooped_800879B8(0, 0x7C);
        } else if ((D_800EC2F8_playerFloorObj < 0) && (g->steppedOn != 0)) {
            g->steppedOn = 0;
        }
        break;
    case 3:
        if (obj->unk32 == 1) {
            obj->flags = (obj->flags & 0xFFF0) | 1;
            g->state = 0;
            Sound_PlaySEAt_80087AF8(0x80, obj);
            Sound_StopSE_80088144(0x7C, g->loopSE);
            g->steppedOn = (D_800EC2F8_playerFloorObj == g->index);
        }
        break;
    }

    return 0;
}
