#include "ctx.h"

// Angle step (0x1000 units) between spin phase `phase` and the previous phase (phase-1, or phase+1 when rate < 0) for spin rate `rate`; used by RoomObj_RotateRiderPos.
s32 RoomObj_SpinDelta_8008B078(s16 rate, s16 phase) {
    s32 prev;
    s32 cur;

    cur = (phase << 12) / rate;

    if (rate > 0) {
        prev = phase - 1;
        if (prev < 0) {
            prev += rate;
        }
    } else if (rate < 0) {
        prev = phase + 1;
        if (prev > rate) {
            prev -= rate;
        }
    }

    prev = (prev << 12) / rate;

    if (rate < 0) {
        prev = -prev;
        cur = -cur;
    }

    return cur - prev;
}
