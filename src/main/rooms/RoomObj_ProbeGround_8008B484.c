#include "ctx.h"
#include "game.h"

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    u16 unk6;
    s16 unk8;
    u16 unkA;
} Box;

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    u16 unk8;
} HwState;

extern Game D_800EC410_game;
extern s16 Ground_GetHeight_80043420(s32 arg0, s32 arg1, s32 arg2);

s32 RoomObj_ProbeGround_8008B484(Box *box, s16 offX, s16 offZ, u16 *outY) {
    HwState *hw;
    s16 *scr;
    s16 dx;
    s16 dz;
    s16 t;
    s16 va2;
    s16 va1;
    s16 va0;
    u16 tmp;

    hw = (HwState *)0x1F8003F0;
    scr = (s16 *)0x1F80003C;

    dx = box->unk6 - 2;
    dz = box->unkA - 2;
    D_800EC410_game.queryMode = 1;

    t = Ground_GetHeight_80043420(box->unk0 + offX - dx, box->unk2, box->unk4 + offZ + dz);
    scr[0] = t;
    if (t < box->unk2) {
        *outY = box->unk2;
        return 1;
    }
    if ((s16)hw->unk8 == 1 && hw->unk0 < 0) {
        scr[0] = 0x7FFF;
    }

    D_800EC410_game.queryMode = 1;
    t = Ground_GetHeight_80043420(box->unk0 + offX + dx, box->unk2, box->unk4 + offZ + dz);
    scr[1] = t;
    if (t < box->unk2) {
        *outY = box->unk2;
        return 1;
    }
    if ((s16)hw->unk8 == 1 && hw->unk0 < 0) {
        scr[1] = 0x7FFF;
    }

    D_800EC410_game.queryMode = 1;
    t = Ground_GetHeight_80043420(box->unk0 + offX - dx, box->unk2, box->unk4 + offZ - dz);
    scr[2] = t;
    if (t < box->unk2) {
        *outY = box->unk2;
        return 1;
    }
    if ((s16)hw->unk8 == 1 && hw->unk0 < 0) {
        scr[2] = 0x7FFF;
    }

    D_800EC410_game.queryMode = 1;
    t = Ground_GetHeight_80043420(box->unk0 + offX + dx, box->unk2, box->unk4 + offZ - dz);
    scr[3] = t;
    if (t < box->unk2) {
        *outY = box->unk2;
        return 1;
    }
    if ((s16)hw->unk8 == 1 && hw->unk0 < 0) {
        scr[3] = 0x7FFF;
    }

    D_800EC410_game.queryMode = 1;
    scr[4] = Ground_GetHeight_80043420(box->unk0 + offX, box->unk2, box->unk4 + offZ);
    if (scr[3] < box->unk2) {
        *outY = box->unk2;
        return 1;
    }
    if ((s16)hw->unk8 == 1 && hw->unk0 < 0) {
        scr[4] = 0x7FFF;
    }

    va2 = scr[1];
    if (scr[0] < scr[1]) {
        va2 = scr[0];
    }
    tmp = scr[3];
    if (scr[3] > scr[2]) {
        tmp = scr[2];
    }
    va1 = tmp;
    if (va2 < va1) {
        va1 = va2;
    }
    va0 = scr[4];
    if (va1 < scr[4]) {
        va0 = va1;
    }
    *outY = va0;
    return 0;
}
