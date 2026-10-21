#include "ctx.h"

typedef struct Obj {
    u8 pad0[0x10];
    u16 shape;                          // RoomObj.shape (include/roomobj.h:28)
    u8 pad12[0x18];
    s16 unk2A;
    s16 unk2C;
    s16 unk2E;
    u8 pad30[0x6];
    s16 unk36;
} Obj;

s32 RoomObj_StepSpin_8008B308(Obj *obj) {
    if ((obj->shape & 0xF000) != 0x3000) {
        return 0;
    }

    if (obj->unk2C != 0) {
        if (obj->unk2C > 0) {
            obj->unk36++;
            if (obj->unk36 > obj->unk2C) {
                obj->unk36 -= obj->unk2C;
            }
        } else if (obj->unk2C < 0) {
            obj->unk36--;
            if (obj->unk36 < obj->unk2C) {
                obj->unk36 -= obj->unk2C;
            }
        }
    } else if (obj->unk2A != 0) {
        if (obj->unk2A > 0) {
            obj->unk36++;
            if (obj->unk36 > obj->unk2A) {
                obj->unk36 -= obj->unk2A;
            }
        } else if (obj->unk2A < 0) {
            obj->unk36--;
            if (obj->unk36 < obj->unk2A) {
                obj->unk36 -= obj->unk2A;
            }
        }
    } else if (obj->unk2E != 0) {
        if (obj->unk2E > 0) {
            obj->unk36++;
            if (obj->unk36 > obj->unk2E) {
                obj->unk36 -= obj->unk2E;
            }
        } else if (obj->unk2E < 0) {
            obj->unk36--;
            if (obj->unk36 < obj->unk2E) {
                obj->unk36 -= obj->unk2E;
            }
        }
    }

    return 0;
}
