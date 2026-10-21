#include "ctx.h"
#include "roommodel.h"

typedef struct {
    s16 vx, vy, vz, pad;
} SVec;

typedef struct {
    u8 pad0[0xE];
    s16 model;                          // RoomObj.model (include/roomobj.h:27)
    u16 shape;                          // RoomObj.shape (include/roomobj.h:28)
    u8 pad12[0x2A - 0x12];
    s16 unk2A;
    s16 unk2C;
    s16 unk2E;
    u8 pad30[6];
    s16 unk36;
} Thing;

extern RoomModel *D_800B4E24_roomModels;
extern void RotMatrixZYX(SVec *, s32);

s32 RoomObj_SpinModel_8008B140(Thing *a) {
    SVec v;
    RoomModel *n;

    n = D_800B4E24_roomModels;
    if ((*n[a->model].model & 0xF) != 3) {
        return -1;
    }

    if ((a->shape & 0xF000) == 0x3000) {
        if (a->unk2C != 0) {
            v.vy = (a->unk36 << 12) / a->unk2C;

            if (a->unk2C > 0) {
                v.vy = -v.vy;
            }

            v.vx = 0;
            v.vz = 0;
        } else if (a->unk2A != 0) {
            v.vx = (a->unk36 << 12) / a->unk2A;

            if (a->unk2A > 0) {
                v.vx = -v.vx;
            }

            v.vy = 0;
            v.vz = 0;
        } else if (a->unk2E != 0) {
            v.vz = (a->unk36 << 12) / a->unk2E;

            if (a->unk2E < 0) {
                v.vz = -v.vz;
            }

            v.vx = 0;
            v.vy = 0;
        } else {
            return 0;
        }

        RotMatrixZYX(&v, n[a->model].rotOrMtx);
        return 1;
    }

    return 0;
}
