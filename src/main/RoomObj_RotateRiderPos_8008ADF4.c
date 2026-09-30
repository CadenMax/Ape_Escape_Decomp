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

s32 RoomObj_RotateRiderPos_8008ADF4(Struct8008ADF4 *arg0, SVECTOR *arg1, SVECTOR *arg2, s32 *arg3) {
    s32 ang;
    s32 c;
    s32 s;
    s32 tmp;

    if (arg0->unk2C != 0) {
        ang = RoomObj_SpinDelta_8008B078(arg0->unk2C, arg0->unk36);
        c = func_8002FC40(ang);
        s = func_8002FB70(ang);
        arg3[0] = arg1->vx + (((arg2->vx * c) - (arg2->vz * s)) / 4096);
        arg3[2] = arg1->vz + (((arg2->vx * s) + (arg2->vz * c)) / 4096);
    } else if (arg0->unk2A != 0) {
        ang = RoomObj_SpinDelta_8008B078(arg0->unk2A, arg0->unk36);
        c = func_8002FC40(ang);
        s = func_8002FB70(ang);
        tmp = arg1->vz + (((arg2->vz * c) - (arg2->vy * s)) / 4096);
        arg3[2] = tmp;
        if (tmp == arg1->vz + arg2->vz) {
            if (arg2->vz > 0) {
                arg3[2] = tmp + 1;
            } else {
                arg3[2] = tmp - 1;
            }
        }
        arg3[1] = arg1->vy + (((arg2->vz * s) + (arg2->vy * c)) / 4096);
    } else if (arg0->unk2E != 0) {
        ang = RoomObj_SpinDelta_8008B078(arg0->unk2E, arg0->unk36);
        c = func_8002FC40(ang);
        s = func_8002FB70(ang);
        tmp = arg1->vx + (((arg2->vx * c) - (arg2->vy * s)) / 4096);
        arg3[0] = tmp;
        if (tmp == arg1->vx + arg2->vx) {
            if (arg2->vx > 0) {
                arg3[0] = tmp + 1;
            } else {
                arg3[0] = tmp - 1;
            }
        }
        arg3[1] = arg1->vy + (((arg2->vx * s) + (arg2->vy * c)) / 4096);
    }
    return 0;
}
