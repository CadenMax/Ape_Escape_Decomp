#include "ctx.h"
#include "game.h"
#include "roomobj.h"

typedef struct Unk8013F1C0 {
    s16 type;                           // 0x00 SpawnEntry.type
    s16 state;                          // 0x02 SpawnEntry.state
    s16 roomObj;                        // 0x04 SpawnEntry.roomObj (index into D_800EC410_game.roomObjs)
    s16 unk6;
    s16 unk8;
    s16 carrier;                        // room object it follows (index into roomObjs)
    s16 carrierStartX;                  // the carrier's x copied at init and never updated; every frame Update adds carrier x - this to the object and its model
    s16 carrierStartY;                  // the carrier's y copied at init and never updated; every frame Update adds carrier y - this to the object and its model
    s16 carrierStartZ;                  // the carrier's z copied at init and never updated; every frame Update adds carrier z - this to the object and its model
    s16 unk12;
    s16 loopSE;                         // Sound_PlayLooped handle for SE 0xB2
} Unk8013F1C0;

extern Game D_800EC410_game;
extern s32 Sound_PlayLooped_800879B8(s32, s32);

s32 Gimmick_CarriedHazardInit_8013F1C0(Unk8013F1C0 *self) {
    RoomObj *carrier;

    carrier = D_800EC410_game.roomObjs;
    self->state = 0;
    self->unk6 = 0;
    carrier += self->carrier;
    self->carrierStartX = carrier->x;
    self->carrierStartY = carrier->y;
    self->carrierStartZ = carrier->z;
    self->loopSE = Sound_PlayLooped_800879B8(1, 0xB2);
    return 0;
}
