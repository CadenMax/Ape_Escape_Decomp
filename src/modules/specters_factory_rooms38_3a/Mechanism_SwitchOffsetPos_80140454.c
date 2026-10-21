#include "ctx.h"

typedef struct {
    u8 pad0[0x2];
    s16 state;                          // 0x02 Mechanism.state: 0 moves -delta, else +delta
    u8 pad4[0x4];
    s16 subType;                        // 0x08 Mechanism sub-type: 0x28 moves z, 0x29 x, 0x33 y
} Input;

typedef struct {
    u16 x;                              // 0x00 RoomObj.x
    u16 y;                              // 0x02 RoomObj.y
    u16 z;                              // 0x04 RoomObj.z
} Pos;

s32 Mechanism_SwitchOffsetPos_80140454(Input *e, Pos *pos, s32 delta) {
    switch (e->subType) {
    case 0x28:
        if (e->state == 0) {
            pos->z -= delta;
        } else {
            pos->z += delta;
        }
        break;
    case 0x29:
        if (e->state == 0) {
            pos->x -= delta;
        } else {
            pos->x += delta;
        }
        break;
    case 0x33:
        pos->y = (e->state == 0) ? pos->y - delta : pos->y + delta;
        break;
    default:
        return 0;
    }

    return 0;
}
