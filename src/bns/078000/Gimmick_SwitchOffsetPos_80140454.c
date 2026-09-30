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

s32 Gimmick_SwitchOffsetPos_80140454(Input *e, Pos *pos, s32 delta) {
    switch (e->unk8) {
    case 0x28:
        if (e->unk2 == 0) {
            pos->unk4 -= delta;
        } else {
            pos->unk4 += delta;
        }
        break;
    case 0x29:
        if (e->unk2 == 0) {
            pos->unk0 -= delta;
        } else {
            pos->unk0 += delta;
        }
        break;
    case 0x33:
        pos->unk2 = (e->unk2 == 0) ? pos->unk2 - delta : pos->unk2 + delta;
        break;
    default:
        return 0;
    }
    return 0;
}
