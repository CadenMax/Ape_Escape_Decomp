#include "ctx.h"
#include "game.h"
#include "roomobj.h"

typedef struct {
    s16 type;                           // 0x00 SpawnEntry.type
    s16 state;                          // 0x02 SpawnEntry.state
    s16 roomObj;                        // 0x04 SpawnEntry.roomObj
    s16 holdTimer;                      // frames held at full tilt (state 1)
    s16 dir;                            // direction 0-7 (RoomModel_RotateByDir / TiltPanel_UpdateBox)
    u16 entryPair;                      // two spawn entry indices, low byte and high byte (0xFF = none); half their count is the weight
    s16 model;                          // room model the tilt is applied to (RoomModel_RotateByDir idx)
    s16 angleMax;                       // largest tilt; reaching it starts the hold
    s16 unk10;
    s16 angleStep;                      // subtracted from the tilt per frame while it returns
    s16 holdFrames;                     // frames the full tilt is held
    s16 angle;                          // 0x16 SpawnEntry.count slot; here the tilt angle (RoomModel_RotateByDir_80091CE4 angle), clamped to angleMax
} StructArg;

extern Game D_800EC410_game;
extern s16 TiltPanel_UpdateBox_80092404(StructArg *, RoomObj *);

s32 TiltPanel_Init_80092090(StructArg *panel) {
    RoomObj *obj;
    SpawnEntry *slot;

    obj = &D_800EC410_game.roomObjs[panel->roomObj];
    obj->unk1C = -1;
    obj->baseX = obj->x;
    obj->baseY = obj->y;
    obj->baseZ = obj->z;
    obj->unk32 = obj->sizeX;
    obj->unk34 = obj->sizeY;
    obj->unk36 = obj->sizeZ;
    panel->state = 0;
    panel->holdTimer = 0;
    panel->angle = 0;
    if ((panel->entryPair & 0xFF) != 0xFF) {
        slot = D_800EC410_game.gimmickEntries + (panel->entryPair & 0xFF);
        slot->unk6 = panel->angleMax * 2;
    }
    if ((panel->entryPair >> 8) != 0xFF) {
        slot = D_800EC410_game.gimmickEntries + (panel->entryPair >> 8);
        slot->unk6 = panel->angleMax * 2;
    }
    obj->shape = TiltPanel_UpdateBox_80092404(panel, obj);
    return 0;
}
