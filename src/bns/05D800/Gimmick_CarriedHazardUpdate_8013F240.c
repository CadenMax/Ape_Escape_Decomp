#include "ctx.h"
#include "roommodel.h"
#include "game.h"
#include "roomobj.h"

typedef struct MyActor {
    s8 pad0[4];
    s16 unk4;
    s16 unk6;
    s16 unk8;
    s16 unkA;
    s16 unkC;
    s16 unkE;
    s16 unk10;
    s16 unk12;
    s16 unk14;
} MyActor;

typedef struct Vec6 {
    s16 x;
    s16 y;
    s16 z;
    s16 a;
    s16 b;
    s16 c;
} Vec6;

extern Game D_800EC410_game;
extern RoomModel *D_800B4E24_roomModels;
extern s32 D_800EC2CC_playerPosZ;
extern void Sound_SetSEPosVolume_80087C0C(s32, s32, s32, RoomObj *);
extern void Gimmick_HazardBox_80091E04(s32, Vec6 *, s32);

s32 Gimmick_CarriedHazardUpdate_8013F240(MyActor *arg0, s32 arg1) {
    Vec6 sp10;
    RoomObj *base;
    RoomObj *sp;
    RoomObj *ap;
    s32 var;

    base = D_800EC410_game.roomObjs;
    sp = &base[arg0->unk4];
    ap = &base[arg0->unkA];
    sp->x += ap->x - arg0->unkC;
    sp->y += ap->y - arg0->unkE;
    sp->z += ap->z - arg0->unk10;
    if (sp->model >= 0) {
        D_800B4E24_roomModels[sp->model].posX += ap->x - arg0->unkC;
        D_800B4E24_roomModels[sp->model].posY += ap->y - arg0->unkE;
        D_800B4E24_roomModels[sp->model].posZ += ap->z - arg0->unk10;
    }
    Sound_SetSEPosVolume_80087C0C(0xB2, arg0->unk14, 0x1000, sp);
    var = 3;
    if (sp->z < D_800EC2CC_playerPosZ) {
        var = 2;
    }
    sp10.x = sp->x;
    sp10.y = sp->y + sp->sizeY;
    sp10.z = sp->z;
    sp10.a = sp->sizeX + 0x60;
    sp10.b = sp->sizeY * 2;
    sp10.c = sp->sizeZ + 0x60;
    Gimmick_HazardBox_80091E04(var, &sp10, 0x80);
    return 0;
}
