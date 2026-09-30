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

s32 SwingDoor_RotateBox_8008EDDC(Thing *arg0, s16 arg1, s16 arg2) {
    s32 x;
    s32 z;
    s32 w;
    s32 d;

    x = arg0->unk0;
    z = arg0->unk4;
    w = arg0->unk6;
    d = arg0->unkA;
    arg0->unk18 &= 0x7FFF;
    switch (arg1) {
    case 0:
        if (arg2 == 2) {
            arg0->unk0 = x + w - d;
            arg0->unk4 = z - w - d;
        } else {
            arg0->unk0 = x - d + w;
            arg0->unk4 = z + d + w;
        }
        break;
    case 7:
        if (arg2 == 2) {
            arg0->unk0 = x + d + w;
            arg0->unk4 = z - d + w;
        } else {
            arg0->unk0 = x - w - d;
            arg0->unk4 = z + w - d;
        }
        break;
    case 1:
        if (arg2 == 2) {
            arg0->unk0 = x - w + d;
            arg0->unk4 = z - w - d;
        } else {
            arg0->unk0 = x + d - w;
            arg0->unk4 = z + d + w;
        }
        break;
    case 2:
        if (arg2 == 2) {
            arg0->unk0 = x - d - w;
            arg0->unk4 = z - d + w;
        } else {
            arg0->unk0 = x + w + d;
            arg0->unk4 = z + w - d;
        }
        break;
    case 4:
        if (arg2 == 2) {
            arg0->unk0 = x - w + d;
            arg0->unk4 = z + w + d;
        } else {
            arg0->unk0 = x + d - w;
            arg0->unk4 = z - d - w;
        }
        break;
    case 3:
        if (arg2 == 2) {
            arg0->unk0 = x - d - w;
            arg0->unk4 = z + d - w;
        } else {
            arg0->unk0 = x + w + d;
            arg0->unk4 = z - w + d;
        }
        break;
    case 5:
        if (arg2 == 2) {
            arg0->unk0 = x + w - d;
            arg0->unk4 = z + w + d;
        } else {
            arg0->unk0 = x - d + w;
            arg0->unk4 = z - d - w;
        }
        break;
    case 6:
        if (arg2 == 2) {
            arg0->unk0 = x + d + w;
            arg0->unk4 = z + d - w;
        } else {
            arg0->unk0 = x - w - d;
            arg0->unk4 = z - w + d;
        }
        break;
    }
    arg0->unk6 = d;
    arg0->unkA = w;
    return 0;
}
