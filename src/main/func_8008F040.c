#include "ctx.h"
#include "roommodel.h"
#include "game.h"
#include "roomobj.h"

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    s16 unkA;
    s16 unkC;
    s16 unkE;
    s16 unk10;
} Unk8F040;

extern Game D_800EC410;
extern RoomModel *D_800B4E24;

s32 func_8008F040(Unk8F040 *arg0) {
    RoomObj *p;
    s16 t;

    p = &D_800EC410.roomObjs[arg0->unk4];
    p->baseX = p->x;
    p->baseY = p->y;
    p->baseZ = p->z;
    if (arg0->unk0 == 1) {
        t = arg0->unk8;
        if (t == 0xA || t == 0xC) {
            arg0->unkE = p->sizeX * 2;
            arg0->unk10 = p->sizeZ + 0x400;
        } else {
            arg0->unkE = p->sizeX + 0x400;
            arg0->unk10 = p->sizeZ * 2;
        }
        if (arg0->unkC != 0) {
            arg0->unk2 = 0;
            arg0->unk6 = p->sizeY;
        } else {
            arg0->unk2 = 3;
            arg0->unk6 = 0;
        }
    } else if (arg0->unkC == 0) {
        arg0->unk2 = 4;
        arg0->unk6 = 0;
    } else {
        arg0->unk2 = 1;
        arg0->unk6 = p->sizeY;
        if (p->model >= 0) {
            D_800B4E24[p->model].posY -= p->sizeY;
        }
        p->y -= p->sizeY;
        if (p->model >= 0) {
            D_800B4E24[p->model].areaMask = 0;
        }
    }
    return 0;
}
