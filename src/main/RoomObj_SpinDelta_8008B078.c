#include "ctx.h"

// Per-frame angle step (0x1000 units) between spin phase n and n-1 for spin rate r; used by RoomObj_RotateRiderPos.
s32 RoomObj_SpinDelta_8008B078(s16 arg0, s16 arg1) {
    s32 x;
    s32 q;

    q = (arg1 << 12) / arg0;
    if (arg0 > 0) {
        x = arg1 - 1;
        if (x < 0) {
            x += arg0;
        }
    } else if (arg0 < 0) {
        x = arg1 + 1;
        if (x > arg0) {
            x -= arg0;
        }
    }
    x = (x << 12) / arg0;
    if (arg0 < 0) {
        x = -x;
        q = -q;
    }
    return q - x;
}
