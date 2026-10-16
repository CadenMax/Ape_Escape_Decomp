#include "ctx.h"
#include "roommodel.h"
#include "game.h"
#include "roomobj.h"

typedef struct Actor {
    s16 type;                           // 0x00 SpawnEntry.type
    s16 state;                          // 0x02 SpawnEntry.state
    s16 roomObj;                        // 0x04 SpawnEntry.roomObj
    u16 offsetY;                        // y offset added to startY
    s16 watchEntry;                     // spawn entry whose state 1 starts the move
    u16 startY;                         // the model's posY when the move started
    s16 model;                          // room model moved and hidden (D_800B4E24_roomModels index)
    u16 stepY;                          // added to offsetY per frame
    s16 maxOffsetY;                     // once offsetY passes it the model is hidden
} Actor;

extern RoomModel *D_800B4E24_roomModels;
extern Game D_800EC410_game;

s32 Gimmick_SinkAndHideUpdate_8013D210(Actor *actor) {
    SpawnEntry *entry;
    s16 state;
    s32 next;
    s32 unused[2];

    entry = &D_800EC410_game.gimmickEntries[actor->watchEntry];
    state = actor->state;
    if (state != 1) {
        if (state < 2) {
            if (state == 0) {
                next = entry->state;
                if (next == 1) {
                    actor->state = next;
                    actor->offsetY = 0;
                    actor->startY = (u16)D_800B4E24_roomModels[actor->model].posY;
                }
            }
        }
    } else {
        actor->offsetY = actor->offsetY + actor->stepY;
        if (actor->maxOffsetY < (s16)actor->offsetY) {
            actor->state = 2;
            if (actor->model >= 0) {
                D_800B4E24_roomModels[actor->model].areaMask = 0;
            }
        }
        D_800B4E24_roomModels[actor->model].posY = actor->startY + actor->offsetY;
    }
    return 0;
}
