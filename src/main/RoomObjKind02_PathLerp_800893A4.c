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

s32 RoomObjKind02_PathLerp_800893A4(Struct8008A9FC *arg0, s16 arg1) {
    Vec3s16 sp10;
    PathNode *node;
    s16 idx;
    s16 nx;
    s16 ny;
    s16 nz;
    s32 den;
    s32 dx;
    s32 dy;
    s32 dz;

    idx = arg0->unk22;
    if (idx < 0) {
        return 0;
    }

    node = &((PathNode *)D_800EC410_game.pathNodes)[idx];
    den = node->unkC * 2;
    dx = arg0->unkC * (node->unk0 - arg0->unk24) / den;
    dy = arg0->unkC * (node->unk2 - arg0->unk26) / den;
    dz = arg0->unkC * (node->unk4 - arg0->unk28) / den;

    nx = arg0->unk24 + dx;
    ny = arg0->unk26 + dy;
    nz = arg0->unk28 + dz;
    sp10.x = nx - arg0->unk0;
    sp10.y = ny - arg0->unk2;
    sp10.z = nz - arg0->unk4;
    RoomObj_MoveRiders_8008AB4C(arg0, &sp10, arg1);

    sp10.x = nx;
    sp10.y = ny;
    sp10.z = nz;
    RoomObj_RotateRiders_8008AC90(arg0, &sp10, arg1);

    if (arg0->unkE >= 0) {
        D_800B4E24_roomModels[arg0->unkE].posX = nx;
        D_800B4E24_roomModels[arg0->unkE].posY = ny;
        D_800B4E24_roomModels[arg0->unkE].posZ = nz;
        RoomObj_SpinModel_8008B140(arg0);
    }

    arg0->unk0 = nx;
    arg0->unk2 = ny;
    arg0->unk4 = nz;
    arg0->unk20 = RoomObj_AreaMask_80088ACC(arg0);
    RoomObj_StepSpin_8008B308(arg0);

    arg0->unkC++;
    arg0->unk32++;

    if (arg0->unkC < node->unkC * 2) {
        return 0;
    }

    arg0->unkC = 0;
    arg0->unk22 = node->unkE;
    if (((PathNode *)D_800EC410_game.pathNodes)[arg0->unk22].unkC <= 0) {
        arg0->unk24 = ((PathNode *)D_800EC410_game.pathNodes)[arg0->unk22].unk0;
        arg0->unk26 = ((PathNode *)D_800EC410_game.pathNodes)[arg0->unk22].unk2;
        arg0->unk28 = ((PathNode *)D_800EC410_game.pathNodes)[arg0->unk22].unk4;
        arg0->unk22 = ((PathNode *)D_800EC410_game.pathNodes)[arg0->unk22].unkE;
        arg0->unk32 = 0;
    } else {
        arg0->unk24 = node->unk0;
        arg0->unk26 = node->unk2;
        arg0->unk28 = node->unk4;
    }
    return 0;
}
