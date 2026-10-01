#include "ctx.h"
#include "game.h"
#include "roomobj.h"

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    u16 unkA;
    s16 unkC;
    s16 unkE;
    s16 unk10;
    s16 unk12;
    s16 unk14;
    s16 unk16;
} StructArg;

extern Game D_800EC410_game;
extern s16 TiltPanel_UpdateBox_80092404(StructArg *, RoomObj *);

s32 TiltPanel_Init_80092090(StructArg *panel) {
    RoomObj *obj;
    SpawnEntry *slot;

    obj = &D_800EC410_game.roomObjs[panel->unk4];
    obj->unk1C = -1;
    obj->baseX = obj->x;
    obj->baseY = obj->y;
    obj->baseZ = obj->z;
    obj->unk32 = obj->sizeX;
    obj->unk34 = obj->sizeY;
    obj->unk36 = obj->sizeZ;
    panel->unk2 = 0;
    panel->unk6 = 0;
    panel->unk16 = 0;
    if ((panel->unkA & 0xFF) != 0xFF) {
        slot = D_800EC410_game.spawnEntries + (panel->unkA & 0xFF);
        slot->unk6 = panel->unkE * 2;
    }
    if ((panel->unkA >> 8) != 0xFF) {
        slot = D_800EC410_game.spawnEntries + (panel->unkA >> 8);
        slot->unk6 = panel->unkE * 2;
    }
    obj->shape = TiltPanel_UpdateBox_80092404(panel, obj);
    return 0;
}
