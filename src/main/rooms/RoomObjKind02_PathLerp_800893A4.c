#include "ctx.h"
#include "game.h"
#include "roommodel.h"

typedef struct Vec3s16 {
    s16 x;
    s16 y;
    s16 z;
} Vec3s16;

typedef struct Struct8008A9FC {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    s16 unkA;
    s16 unkC;
    s16 unkE;
    s16 unk10;
    s16 unk12;
    s16 unk14;
    s16 unk16;
    s16 unk18;
    s16 unk1A;
    s16 unk1C;
    s16 unk1E;
    s16 unk20;
    s16 unk22;
    s16 unk24;
    s16 unk26;
    s16 unk28;
    s16 unk2A;
    s16 unk2C;
    s16 unk2E;
    s16 unk30;
    s16 unk32;
} Struct8008A9FC;

typedef struct PathNode {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    s16 unkA;
    s16 unkC;
    s16 unkE;
} PathNode;

extern Game D_800EC410_game;
extern RoomModel *D_800B4E24_roomModels;

extern void RoomObj_MoveRiders_8008AB4C(Struct8008A9FC *, Vec3s16 *, s16);
extern void RoomObj_RotateRiders_8008AC90(Struct8008A9FC *, Vec3s16 *, s16);
extern void RoomObj_SpinModel_8008B140(Struct8008A9FC *);
extern s16 RoomObj_AreaMask_80088ACC(Struct8008A9FC *);
extern void RoomObj_StepSpin_8008B308(Struct8008A9FC *);

s32 RoomObjKind02_PathLerp_800893A4(Struct8008A9FC *obj, s16 id) {
    Vec3s16 v;
    PathNode *node;
    s16 idx;
    s16 nx;
    s16 ny;
    s16 nz;
    s32 den;
    s32 dx;
    s32 dy;
    s32 dz;

    idx = obj->unk22;
    if (idx < 0) {
        return 0;
    }

    node = &((PathNode *)D_800EC410_game.pathNodes)[idx];
    den = node->unkC * 2;
    dx = obj->unkC * (node->unk0 - obj->unk24) / den;
    dy = obj->unkC * (node->unk2 - obj->unk26) / den;
    dz = obj->unkC * (node->unk4 - obj->unk28) / den;

    nx = obj->unk24 + dx;
    ny = obj->unk26 + dy;
    nz = obj->unk28 + dz;
    v.x = nx - obj->unk0;
    v.y = ny - obj->unk2;
    v.z = nz - obj->unk4;
    RoomObj_MoveRiders_8008AB4C(obj, &v, id);

    v.x = nx;
    v.y = ny;
    v.z = nz;
    RoomObj_RotateRiders_8008AC90(obj, &v, id);

    if (obj->unkE >= 0) {
        D_800B4E24_roomModels[obj->unkE].posX = nx;
        D_800B4E24_roomModels[obj->unkE].posY = ny;
        D_800B4E24_roomModels[obj->unkE].posZ = nz;
        RoomObj_SpinModel_8008B140(obj);
    }

    obj->unk0 = nx;
    obj->unk2 = ny;
    obj->unk4 = nz;
    obj->unk20 = RoomObj_AreaMask_80088ACC(obj);
    RoomObj_StepSpin_8008B308(obj);

    obj->unkC++;
    obj->unk32++;

    if (obj->unkC < node->unkC * 2) {
        return 0;
    }

    obj->unkC = 0;
    obj->unk22 = node->unkE;
    if (((PathNode *)D_800EC410_game.pathNodes)[obj->unk22].unkC <= 0) {
        obj->unk24 = ((PathNode *)D_800EC410_game.pathNodes)[obj->unk22].unk0;
        obj->unk26 = ((PathNode *)D_800EC410_game.pathNodes)[obj->unk22].unk2;
        obj->unk28 = ((PathNode *)D_800EC410_game.pathNodes)[obj->unk22].unk4;
        obj->unk22 = ((PathNode *)D_800EC410_game.pathNodes)[obj->unk22].unkE;
        obj->unk32 = 0;
    } else {
        obj->unk24 = node->unk0;
        obj->unk26 = node->unk2;
        obj->unk28 = node->unk4;
    }
    return 0;
}
