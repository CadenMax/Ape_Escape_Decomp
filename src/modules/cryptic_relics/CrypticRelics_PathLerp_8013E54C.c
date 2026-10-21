#include "ctx.h"
#include "roommodel.h"
#include "game.h"

typedef struct Anim {
    s16 x;                              // path node x
    s16 y;                              // path node y
    s16 z;                              // path node z
    s16 unk6;
    s16 unk8;
    s16 unkA;
    s16 duration;                       // segment length in units of 2 frames (lerp over duration*2 frames)
    s16 next;                           // index of the next path node
} Anim;

typedef struct Obj {
    s16 x;                              // 0x00 RoomObj.x
    s16 y;                              // 0x02 RoomObj.y
    s16 z;                              // 0x04 RoomObj.z
    s16 unk6[3];
    s16 phase;                          // 0x0C RoomObj.phase (kind 2: frame within the current segment)
    s16 model;                          // 0x0E RoomObj.model, -1 = none
    s16 unk10[8];
    s16 areaMask;                       // 0x20 RoomObj.areaMask
    s16 unk22;
    s16 baseX;                          // 0x24 RoomObj.baseX (kind 2: the current segment's start)
    s16 baseY;                          // 0x26 RoomObj.baseY
    s16 baseZ;                          // 0x28 RoomObj.baseZ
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
    t = obj->phase;
    denom = anim->duration * 2;
    nx = (u16)obj->baseX + t * (anim->x - obj->baseX) / denom;
    ny = (u16)obj->baseY + t * (anim->y - obj->baseY) / denom;
    nz = (u16)obj->baseZ + t * (anim->z - obj->baseZ) / denom;
    model = obj->model;

    if (model >= 0) {
        node = D_800B4E24_roomModels;
        node[model].posX = nx;
        node[obj->model].posY = ny;
        node[obj->model].posZ = nz;
    }

    obj->z = nz;
    obj->x = nx;
    obj->y = ny;
    obj->areaMask = RoomObj_AreaMask_80088ACC(obj);
    obj->phase++;
    obj->unk32++;

    if (obj->phase >= anim->duration * 2) {
        obj->phase = 0;
        obj->unk22 = anim->next;
        if (((Anim *)D_800EC410_game.pathNodes)[obj->unk22].duration <= 0) {
            obj->baseX = ((Anim *)D_800EC410_game.pathNodes)[obj->unk22].x;
            obj->baseY = ((Anim *)D_800EC410_game.pathNodes)[obj->unk22].y;
            obj->baseZ = ((Anim *)D_800EC410_game.pathNodes)[obj->unk22].z;
            obj->unk22 = ((Anim *)D_800EC410_game.pathNodes)[obj->unk22].next;
            obj->unk32 = 0;
        } else {
            obj->baseX = anim->x;
            obj->baseY = anim->y;
            obj->baseZ = anim->z;
        }
    }

    return 0;
}
