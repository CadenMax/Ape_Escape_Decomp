#include "ctx.h"
#include "roommodel.h"
#include "game.h"

typedef struct Anim {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    s16 unkA;
    s16 unkC;
    s16 unkE;
} Anim;

typedef struct Obj {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6[3];
    s16 unkC;
    s16 unkE;
    s16 unk10[8];
    s16 unk20;
    s16 unk22;
    s16 unk24;
    s16 unk26;
    s16 unk28;
    s16 unk2A[4];
    s16 unk32;
} Obj;

extern Game D_800EC410_game;
extern RoomModel *D_800B4E24_roomModels;
extern s16 RoomObj_AreaMask_80088ACC(Obj *);

s32 CrypticRelics_PathLerp_8013E54C(Obj *obj) {
    Anim *anim;
    RoomModel *node;
    s16 t;
    s16 model;
    s32 denom;
    s32 nx;
    s32 ny;
    s32 nz;

    if (obj->unk22 < 0) {
        return 0;
    }

    anim = &((Anim *)D_800EC410_game.pathNodes)[obj->unk22];
    t = obj->unkC;
    denom = anim->unkC * 2;
    nx = (u16)obj->unk24 + t * (anim->unk0 - obj->unk24) / denom;
    ny = (u16)obj->unk26 + t * (anim->unk2 - obj->unk26) / denom;
    nz = (u16)obj->unk28 + t * (anim->unk4 - obj->unk28) / denom;
    model = obj->unkE;

    if (model >= 0) {
        node = D_800B4E24_roomModels;
        node[model].posX = nx;
        node[obj->unkE].posY = ny;
        node[obj->unkE].posZ = nz;
    }

    obj->unk4 = nz;
    obj->unk0 = nx;
    obj->unk2 = ny;
    obj->unk20 = RoomObj_AreaMask_80088ACC(obj);
    obj->unkC++;
    obj->unk32++;

    if (obj->unkC >= anim->unkC * 2) {
        obj->unkC = 0;
        obj->unk22 = anim->unkE;
        if (((Anim *)D_800EC410_game.pathNodes)[obj->unk22].unkC <= 0) {
            obj->unk24 = ((Anim *)D_800EC410_game.pathNodes)[obj->unk22].unk0;
            obj->unk26 = ((Anim *)D_800EC410_game.pathNodes)[obj->unk22].unk2;
            obj->unk28 = ((Anim *)D_800EC410_game.pathNodes)[obj->unk22].unk4;
            obj->unk22 = ((Anim *)D_800EC410_game.pathNodes)[obj->unk22].unkE;
            obj->unk32 = 0;
        } else {
            obj->unk24 = anim->unk0;
            obj->unk26 = anim->unk2;
            obj->unk28 = anim->unk4;
        }
    }
    return 0;
}
