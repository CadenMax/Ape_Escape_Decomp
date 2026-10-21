#include "ctx.h"
#include "roommodel.h"

typedef struct Unk8008F3E8_Obj {
    s16 type;                           // 0x00 Mechanism.type
    s16 state;                          // 0x02 Mechanism.state
    s16 roomObj;                        // 0x04 Mechanism.roomObj
    u16 angle;                          // swing angle, 0 .. 0x400
    s16 unk8;
} Unk8008F3E8_Obj;

typedef struct Vec3s {
    s16 x;
    s16 y;
    s16 z;
} Vec3s;

extern RoomModel *D_800B4E24_roomModels;
extern void RotMatrixZYX(Vec3s *, s32);

// Turns the model by angle: about y for types 1/0x65, about x or z for types 3/0x14. Its only callers are SwingDoor_Init_8008E6A0 and SwingDoor_Update_8008E9EC.
s32 SwingDoor_SetModelAngle_8008F3E8(Unk8008F3E8_Obj *e, s32 modelIdx) {
    Vec3s rot;
    s32 kind;
    s32 val;

    kind = *D_800B4E24_roomModels[modelIdx].model & 0xF;
    if (kind != 3) {
        return 0;
    }

    // unk8: for types 1/0x65 the direction 0-7 (bit 0 picks the sign); for types 3/0x14 sub-types 0x3C-0x3F pick the axis and sign
    switch (e->type) {
    case 1:
    case 0x65:
        rot.z = 0;
        rot.x = 0;

        if (e->unk8 & 1) {
            val = e->angle;
        } else {
            val = -(s16) e->angle;
        }

        rot.y = val;
        break;
    case 3:
    case 0x14:
        if (((e->unk8 - 0x3C) & 1) == 0) {
            rot.z = 0;
            rot.y = 0;

            if (e->unk8 == 0x3C) {
                val = e->angle;
            } else {
                val = -(s16) e->angle;
            }

            rot.x = val;
        } else {
            rot.x = 0;
            rot.y = 0;

            if (e->unk8 == 0x3D) {
                val = -(s16) e->angle;
            } else {
                val = e->angle;
            }

            rot.z = val;
        }
        break;
    default:
        return 0;
    }

    RotMatrixZYX(&rot, D_800B4E24_roomModels[modelIdx].rotOrMtx);
    return 0;
}
