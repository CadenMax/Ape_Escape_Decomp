#include "ctx.h"

typedef struct {
    u8 pad0[0x2A];
    s16 unk2A;
    s16 unk2C;
    s16 unk2E;
    s16 pad30[3];
    s16 unk36;
} Struct8008ADF4;

extern s32 RoomObj_SpinDelta_8008B078(s32, s32);
extern s32 func_8002FC40(s32);
extern s32 func_8002FB70(s32);

s32 RoomObj_RotateRiderPos_8008ADF4(Struct8008ADF4 *obj, SVECTOR *center, SVECTOR *rel, s32 *out) {
    s32 ang;
    s32 c;
    s32 s;
    s32 tmp;

    if (obj->unk2C != 0) {
        ang = RoomObj_SpinDelta_8008B078(obj->unk2C, obj->unk36);
        c = func_8002FC40(ang);
        s = func_8002FB70(ang);
        out[0] = center->vx + (((rel->vx * c) - (rel->vz * s)) / 4096);
        out[2] = center->vz + (((rel->vx * s) + (rel->vz * c)) / 4096);
    } else if (obj->unk2A != 0) {
        ang = RoomObj_SpinDelta_8008B078(obj->unk2A, obj->unk36);
        c = func_8002FC40(ang);
        s = func_8002FB70(ang);
        tmp = center->vz + (((rel->vz * c) - (rel->vy * s)) / 4096);
        out[2] = tmp;
        if (tmp == center->vz + rel->vz) {
            if (rel->vz > 0) {
                out[2] = tmp + 1;
            } else {
                out[2] = tmp - 1;
            }
        }
        out[1] = center->vy + (((rel->vz * s) + (rel->vy * c)) / 4096);
    } else if (obj->unk2E != 0) {
        ang = RoomObj_SpinDelta_8008B078(obj->unk2E, obj->unk36);
        c = func_8002FC40(ang);
        s = func_8002FB70(ang);
        tmp = center->vx + (((rel->vx * c) - (rel->vy * s)) / 4096);
        out[0] = tmp;
        if (tmp == center->vx + rel->vx) {
            if (rel->vx > 0) {
                out[0] = tmp + 1;
            } else {
                out[0] = tmp - 1;
            }
        }
        out[1] = center->vy + (((rel->vx * s) + (rel->vy * c)) / 4096);
    }
    return 0;
}
