#include "ctx.h"

typedef struct Thing {
    s16 x;                              // RoomObj.x
    s16 y;                              // RoomObj.y
    s16 z;                              // RoomObj.z
    s16 sizeX;                          // RoomObj.sizeX
    s16 sizeY;                          // RoomObj.sizeY
    s16 sizeZ;                          // RoomObj.sizeZ
    s16 phase;                          // RoomObj.phase
    s16 model;                          // RoomObj.model
    u8 pad10[0x8]; // 0x10
    u16 flags;                          // RoomObj.flags (bit 15 = collision off)
} Thing;

// Also called by Mechanism_Trigger_8008FD10 for entry type 101 (0x65).
s32 SwingDoor_RotateBox_8008EDDC(Thing *box, s16 dir, s16 mode) {
    s32 x;
    s32 z;
    s32 w;
    s32 d;

    x = box->x;
    z = box->z;
    w = box->sizeX;
    d = box->sizeZ;
    box->flags &= 0x7FFF;

    switch (dir) {
    case 0:
        if (mode == 2) {
            box->x = x + w - d;
            box->z = z - w - d;
        } else {
            box->x = x - d + w;
            box->z = z + d + w;
        }
        break;
    case 7:
        if (mode == 2) {
            box->x = x + d + w;
            box->z = z - d + w;
        } else {
            box->x = x - w - d;
            box->z = z + w - d;
        }
        break;
    case 1:
        if (mode == 2) {
            box->x = x - w + d;
            box->z = z - w - d;
        } else {
            box->x = x + d - w;
            box->z = z + d + w;
        }
        break;
    case 2:
        if (mode == 2) {
            box->x = x - d - w;
            box->z = z - d + w;
        } else {
            box->x = x + w + d;
            box->z = z + w - d;
        }
        break;
    case 4:
        if (mode == 2) {
            box->x = x - w + d;
            box->z = z + w + d;
        } else {
            box->x = x + d - w;
            box->z = z - d - w;
        }
        break;
    case 3:
        if (mode == 2) {
            box->x = x - d - w;
            box->z = z + d - w;
        } else {
            box->x = x + w + d;
            box->z = z - w + d;
        }
        break;
    case 5:
        if (mode == 2) {
            box->x = x + w - d;
            box->z = z + w + d;
        } else {
            box->x = x - d + w;
            box->z = z - d - w;
        }
        break;
    case 6:
        if (mode == 2) {
            box->x = x + d + w;
            box->z = z + d - w;
        } else {
            box->x = x - w - d;
            box->z = z - w + d;
        }
        break;
    }

    box->sizeX = d;
    box->sizeZ = w;
    return 0;
}
