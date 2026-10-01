#include "ctx.h"
#include "game.h"
#include "roomobj.h"

typedef struct Out {
    u16 unk0;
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
} Out;

extern Game D_800EC410_game;

s32 Room_AreaAt_80079858(s32 x, s32 y, s32 z) {
    Out *out;
    RoomObj *box;
    s16 i;
    s32 ret;
    s16 f;
    s16 d;
    s16 top;
    s16 h;
    s16 v;
    s32 fl;
    s16 fd;

    out = (Out *)0x1F8003D4;
    ret = 0;
    out->unk0 = 0;
    out->unk2 = 0;
    out->unk4 = 0;
    out->unk6 = 0;
    out->unk8 = 0;
    out->unkA = 0;
    out->unkC = 0;
    out->unkE = 0;
    out->unk10 = 0;
    out->unk12 = 0;
    out->unk14 = 0;
    out->unk16 = 0;
    out->unk18 = 0;
    D_800EC410_game.areaObj = -1;
    for (i = D_800EC410_game.roomObjCount - 1; i >= 0; i--) {
        box = &D_800EC410_game.roomObjs[i];
        fl = box->kind;
        f = fl;
        if ((f & 0xFF) != 9) continue;
        if (x < box->x - box->sizeX) continue;
        if (box->x + box->sizeX < x) continue;
        if (z < box->z - box->sizeZ) continue;
        if (box->z + box->sizeZ < z) continue;
        if (y < box->y - box->sizeY) continue;
        top = box->y;
        h = box->sizeY;
        if (box->y < y) continue;
        f = (f & 0xF00) << 4;
        out->unk10 = h;
        fd = top - h;
        d = fd;
        if (d <= y && y - 0x40 < d) {
            v = 2;
        } else {
            d = fd;
            if (y - 0x40 < d) {
                v = 0;
            } else {
                v = 0; if (d > y - 0xC0) v = 1;
            }
        }
        out->unk0 = f | v;
        out->unk2 = box->unk1C;
        out->unk4 = box->colFlags;
        out->unk6 = box->surface;
        out->unk8 = box->x;
        out->unkA = box->y;
        out->unkC = box->z;
        out->unkE = box->sizeX;
        out->unk12 = box->sizeZ;
        out->unk14 = box->unk2A * 0x1000;
        out->unk16 = box->unk2C * 0x1000;
        out->unk18 = box->unk2E * 0x1000;
        ret = out->unk0;
        D_800EC410_game.areaObj = i;
        break;
    }
    return ret;
}
