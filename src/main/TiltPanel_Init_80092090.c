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

s32 TiltPanel_Init_80092090(StructArg *arg0) {
    RoomObj *ptr;
    SpawnEntry *slot;

    ptr = &D_800EC410_game.roomObjs[arg0->unk4];
    ptr->unk1C = -1;
    ptr->baseX = ptr->x;
    ptr->baseY = ptr->y;
    ptr->baseZ = ptr->z;
    ptr->unk32 = ptr->sizeX;
    ptr->unk34 = ptr->sizeY;
    ptr->unk36 = ptr->sizeZ;
    arg0->unk2 = 0;
    arg0->unk6 = 0;
    arg0->unk16 = 0;
    if ((arg0->unkA & 0xFF) != 0xFF) {
        slot = D_800EC410_game.spawnEntries + (arg0->unkA & 0xFF);
        slot->unk6 = arg0->unkE * 2;
    }
    if ((arg0->unkA >> 8) != 0xFF) {
        slot = D_800EC410_game.spawnEntries + (arg0->unkA >> 8);
        slot->unk6 = arg0->unkE * 2;
    }
    ptr->shape = TiltPanel_UpdateBox_80092404(arg0, ptr);
    return 0;
}
