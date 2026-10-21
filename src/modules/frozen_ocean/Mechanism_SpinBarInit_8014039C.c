#include "ctx.h"
#include "roommodel.h"
#include "game.h"
#include "roomobj.h"

typedef struct Thing {
    s16 type;                           // 0x00 Mechanism.type
    s16 state;                          // 0x02 Mechanism.state: 0 spinning, 1 broken
    s16 roomObj;                        // 0x04 Mechanism.roomObj
    s16 angle;                          // bar angle (4096 = 360 deg), + speed per frame, wrapped to 0..0x1000
    s16 initY;                          // the model's posY at init; SpinBar never reads it (Mechanism_CountMoveUpdate_801400C4 reads an entry's unk8 as the base y of the model it carries)
    s16 speed;                          // angle step per frame; 0 = stopped (breaks into debris); wound down by the HitBreak entry
    s16 model;                          // index into D_800B4E24_roomModels (the bar's model); < 0 = no update
    s16 unkE;
    s16 unk10;
    s16 unk12;
    s16 loopSEB1;                       // Sound_PlayLooped handle of the SE 0xB1 loop (holds 0 when the bar starts stopped: Init copies speed here first)
    s16 loopSEB2;                       // Sound_PlayLooped handle of the SE 0xB2 loop
} Thing;

extern Game D_800EC410_game;
extern RoomModel *D_800B4E24_roomModels;

extern void Camera_SetAllZonesPersistent_8004BD2C(RoomObj *);
extern s16 Sound_PlayLooped_800879B8(s32, s32);

s32 Mechanism_SpinBarInit_8014039C(Thing *self) {
    s32 model;
    RoomObj *obj;

    obj = D_800EC410_game.roomObjs + self->roomObj;
    model = self->model;
    self->state = 0;
    self->angle = 0;

    if (model >= 0) {
        self->initY = D_800B4E24_roomModels[model].posY;
    }

    self->loopSEB1 = self->speed;

    if (self->speed == 0) {
        self->state = 1;
        D_800B4E24_roomModels[self->model].areaMask = 0;
        obj->flags |= 0x8000;
        Camera_SetAllZonesPersistent_8004BD2C(obj);
    } else {
        self->loopSEB1 = Sound_PlayLooped_800879B8(1, 0xB1);
        self->loopSEB2 = Sound_PlayLooped_800879B8(1, 0xB2);
    }

    return 0;
}
