#include "ctx.h"

typedef struct Thing {
    /* 0x00 */ s16 unk0;
    /* 0x02 */ s16 unk2;
    /* 0x04 */ s16 unk4;
    /* 0x06 */ s16 unk6;
    /* 0x08 */ s16 unk8;
    /* 0x0A */ s16 unkA;
    /* 0x0C */ s16 unkC;
    /* 0x0E */ s16 unkE;
    /* 0x10 */ u8 pad10[0x8];
    /* 0x18 */ u16 unk18;
} Thing;

s32 SwingDoor_RotateBox_8008EDDC(Thing *box, s16 dir, s16 mode) {
    s32 x;
    s32 z;
    s32 w;
    s32 d;

    x = box->unk0;
    z = box->unk4;
    w = box->unk6;
    d = box->unkA;
    box->unk18 &= 0x7FFF;
    switch (dir) {
    case 0:
        if (mode == 2) {
            box->unk0 = x + w - d;
            box->unk4 = z - w - d;
        } else {
            box->unk0 = x - d + w;
            box->unk4 = z + d + w;
        }
        break;
    case 7:
        if (mode == 2) {
            box->unk0 = x + d + w;
            box->unk4 = z - d + w;
        } else {
            box->unk0 = x - w - d;
            box->unk4 = z + w - d;
        }
        break;
    case 1:
        if (mode == 2) {
            box->unk0 = x - w + d;
            box->unk4 = z - w - d;
        } else {
            box->unk0 = x + d - w;
            box->unk4 = z + d + w;
        }
        break;
    case 2:
        if (mode == 2) {
            box->unk0 = x - d - w;
            box->unk4 = z - d + w;
        } else {
            box->unk0 = x + w + d;
            box->unk4 = z + w - d;
        }
        break;
    case 4:
        if (mode == 2) {
            box->unk0 = x - w + d;
            box->unk4 = z + w + d;
        } else {
            box->unk0 = x + d - w;
            box->unk4 = z - d - w;
        }
        break;
    case 3:
        if (mode == 2) {
            box->unk0 = x - d - w;
            box->unk4 = z + d - w;
        } else {
            box->unk0 = x + w + d;
            box->unk4 = z - w + d;
        }
        break;
    case 5:
        if (mode == 2) {
            box->unk0 = x + w - d;
            box->unk4 = z + w + d;
        } else {
            box->unk0 = x - d + w;
            box->unk4 = z - d - w;
        }
        break;
    case 6:
        if (mode == 2) {
            box->unk0 = x + d + w;
            box->unk4 = z + d - w;
        } else {
            box->unk0 = x - w - d;
            box->unk4 = z - w + d;
        }
        break;
    }
    box->unk6 = d;
    box->unkA = w;
    return 0;
}
