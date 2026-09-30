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

s32 Gimmick_RidePlatformStepPath_80140368(Obj *arg0) {
    Anim *anim;
    RoomModel *node;
    s16 t;
    s16 idx;
    s32 denom;
    s32 nx;
    s32 ny;
    s32 nz;

    if (arg0->unk22 < 0) {
        return 0;
    }

    anim = &((Anim *)D_800EC410_game.pathNodes)[arg0->unk22];
    t = arg0->unkC;
    denom = anim->unkC * 2;
    nx = (u16)arg0->unk24 + t * (anim->unk0 - arg0->unk24) / denom;
    ny = (u16)arg0->unk26 + t * (anim->unk2 - arg0->unk26) / denom;
    nz = (u16)arg0->unk28 + t * (anim->unk4 - arg0->unk28) / denom;
    idx = arg0->unkE;

    if (idx >= 0) {
        node = D_800B4E24_roomModels;
        node[idx].posX = nx;
        node[arg0->unkE].posY = ny;
        node[arg0->unkE].posZ = nz;
    }

    arg0->unk4 = nz;
    arg0->unk0 = nx;
    arg0->unk2 = ny;
    arg0->unk20 = RoomObj_AreaMask_80088ACC(arg0);
    arg0->unkC++;
    arg0->unk32++;

    if (arg0->unkC >= anim->unkC * 2) {
        arg0->unkC = 0;
        arg0->unk22 = anim->unkE;
        if (((Anim *)D_800EC410_game.pathNodes)[arg0->unk22].unkC <= 0) {
            arg0->unk24 = ((Anim *)D_800EC410_game.pathNodes)[arg0->unk22].unk0;
            arg0->unk26 = ((Anim *)D_800EC410_game.pathNodes)[arg0->unk22].unk2;
            arg0->unk28 = ((Anim *)D_800EC410_game.pathNodes)[arg0->unk22].unk4;
            arg0->unk22 = ((Anim *)D_800EC410_game.pathNodes)[arg0->unk22].unkE;
            arg0->unk32 = 0;
        } else {
            arg0->unk24 = anim->unk0;
            arg0->unk26 = anim->unk2;
            arg0->unk28 = anim->unk4;
        }
    }
    return 0;
}
