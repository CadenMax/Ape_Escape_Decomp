#include "ctx.h"

typedef struct {
    u8 pad0[0x2];
    s16 unk2;
    u8 pad4[0x4];
    s16 unk8;
} Input;

typedef struct {
    u16 unk0;
    u16 unk2;
    u16 unk4;
} Pos;

s32 Gimmick_SwitchOffsetPos_80140454(Input *arg0, Pos *arg1, s32 arg2) {
    switch (arg0->unk8) {
    case 0x28:
        if (arg0->unk2 == 0) {
            arg1->unk4 -= arg2;
        } else {
            arg1->unk4 += arg2;
        }
        break;
    case 0x29:
        if (arg0->unk2 == 0) {
            arg1->unk0 -= arg2;
        } else {
            arg1->unk0 += arg2;
        }
        break;
    case 0x33:
        arg1->unk2 = (arg0->unk2 == 0) ? arg1->unk2 - arg2 : arg1->unk2 + arg2;
        break;
    default:
        return 0;
    }
    return 0;
}
