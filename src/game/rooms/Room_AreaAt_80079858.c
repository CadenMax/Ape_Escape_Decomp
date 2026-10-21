#include "ctx.h"
#include "game.h"
#include "roomobj.h"

typedef struct Out {
    u16 unk0;
    s16 unk2;                           // the box unk1C, which kind 9 multiplies its push direction by (RoomObjKind09_AreaPush_8008A590; roomobj.h:34-41)
    s16 colFlags;                       // box colFlags of the area box found
    s16 surface;                        // box surface of the area box found
    s16 x;                              // box x of the area box found
    s16 y;                              // box y (its base: y grows down, the box spans y - sizeY .. y) of the area box found
    s16 z;                              // box z of the area box found
    s16 sizeX;                          // box sizeX of the area box found
    s16 sizeY;                          // box sizeY of the area box found
    s16 sizeZ;                          // box sizeZ of the area box found
    s16 unk14;                          // box unk2A * 0x1000 (unk16/unk18: unk2C/unk2E * 0x1000), the kind-9 push direction (RoomObjKind09_AreaPush_8008A590; roomobj.h:52-58)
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
    s16 baseY;
    s16 h;
    s16 v;
    s32 fl;
    s16 fd;

    out = (Out *)0x1F8003D4;
    ret = 0;
    out->unk0 = 0;
    out->unk2 = 0;
    out->colFlags = 0;
    out->surface = 0;
    out->x = 0;
    out->y = 0;
    out->z = 0;
    out->sizeX = 0;
    out->sizeY = 0;
    out->sizeZ = 0;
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
        baseY = box->y;
        h = box->sizeY;

        if (box->y < y) continue;
        f = (f & 0xF00) << 4;
        out->sizeY = h;
        fd = baseY - h;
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
        out->colFlags = box->colFlags;
        out->surface = box->surface;
        out->x = box->x;
        out->y = box->y;
        out->z = box->z;
        out->sizeX = box->sizeX;
        out->sizeZ = box->sizeZ;
        out->unk14 = box->unk2A * 0x1000;
        out->unk16 = box->unk2C * 0x1000;
        out->unk18 = box->unk2E * 0x1000;
        ret = out->unk0;
        D_800EC410_game.areaObj = i;
        break;
    }

    return ret;
}
