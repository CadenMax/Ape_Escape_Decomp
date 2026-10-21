#include "ctx.h"
#include "roommodel.h"
#include "game.h"

typedef struct Entry {
    s32 type;                           // 0x00 trigger zone type (Room_CheckTriggerZones' Zone.type); type-3 zones are disabled (set to 0) once D_800AFB00_slideZFlag is set
    u8 pad4[0x24];
} Entry;

typedef struct Actor {
    u8 pad0[0xC];
    s16 model;                          // index into D_800B4E24_roomModels hidden (areaMask 0) when the flag is set, < 0 = none
} Actor;

extern Game D_800EC410_game;
extern s16 D_800AFB00_slideZFlag;
extern RoomModel *D_800B4E24_roomModels;

s32 Mechanism_HideOnFlagInit_8014318C(Actor *self) {
    Entry *zone;
    s32 i;

    if (D_800EC410_game.entrance == 0) {
        D_800AFB00_slideZFlag = 0;
    } else if (D_800AFB00_slideZFlag != 0) {
        i = self->model;
        if (i >= 0) {
            D_800B4E24_roomModels[i].areaMask = 0;
        }

        zone = D_800EC410_game.triggerZones;
        if (zone == 0) {
            return 0;
        }

        for (i = 0; i < D_800EC410_game.triggerZoneCount; i++) {
            if (zone->type == 3) {
                zone->type = 0;
            }

            zone++;
        }
    }

    return 0;
}
