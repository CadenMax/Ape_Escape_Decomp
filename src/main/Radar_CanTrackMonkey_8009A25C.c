#include "ctx.h"

typedef struct {
    u8 pad[0x7A];
    u8 unk7A;
    u8 pad2[0x1CD];
    u32 unk248;
} Obj;

// // Returns bit 18 of the monkey's flags (+0x248; Monkey_SetEdge clears it on 0x4000000 edges) when its state is 4 (active), else 0; Camera_UpdateRadar ends the radar close-up and Radar_UpdateGadget drops its target when it is 0.
s32 Radar_CanTrackMonkey_8009A25C(Obj *m) {
    s32 ok;

    ok = 0;
    if (m->unk7A == 4) {
        ok = (m->unk248 >> 18) & 1;
    }
    return ok;
}
