#include "ctx.h"

typedef struct Obj {
    u8 pad0[0x10];
    u16 unk10;
    u8 pad12[0x18];
    s16 unk2A;
    s16 unk2C;
    s16 unk2E;
    u8 pad30[0x6];
    s16 unk36;
} Obj;

s32 RoomObj_StepSpin_8008B308(Obj *arg0) {
    if ((arg0->unk10 & 0xF000) != 0x3000) {
        return 0;
    }
    if (arg0->unk2C != 0) {
        if (arg0->unk2C > 0) {
            arg0->unk36++;
            if (arg0->unk36 > arg0->unk2C) {
                arg0->unk36 -= arg0->unk2C;
            }
        } else if (arg0->unk2C < 0) {
            arg0->unk36--;
            if (arg0->unk36 < arg0->unk2C) {
                arg0->unk36 -= arg0->unk2C;
            }
        }
    } else if (arg0->unk2A != 0) {
        if (arg0->unk2A > 0) {
            arg0->unk36++;
            if (arg0->unk36 > arg0->unk2A) {
                arg0->unk36 -= arg0->unk2A;
            }
        } else if (arg0->unk2A < 0) {
            arg0->unk36--;
            if (arg0->unk36 < arg0->unk2A) {
                arg0->unk36 -= arg0->unk2A;
            }
        }
    } else if (arg0->unk2E != 0) {
        if (arg0->unk2E > 0) {
            arg0->unk36++;
            if (arg0->unk36 > arg0->unk2E) {
                arg0->unk36 -= arg0->unk2E;
            }
        } else if (arg0->unk2E < 0) {
            arg0->unk36--;
            if (arg0->unk36 < arg0->unk2E) {
                arg0->unk36 -= arg0->unk2E;
            }
        }
    }
    return 0;
}
