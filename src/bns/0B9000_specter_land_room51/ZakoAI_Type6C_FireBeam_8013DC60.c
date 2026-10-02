#include "ctx.h"

typedef struct {
    s16 x;
    s16 y;
    s16 z;
    s16 pad;
} Vec;

typedef struct {
    u8 pad0[0x14];
    s32 owner;                          // object that fired it (collision owner, SE source)
    u8 state;                           // beam state, 0 = free
    u8 pad19[0x7];
    s32 src;                            // point the beam starts from
    Vec vel;                            // per-frame step
    s32 se;                             // SE id played when it fires
} Entry;

extern Entry D_8013FB90_beams[];

void ZakoAI_Type6C_FireBeam_8013DC60(s32 src, Vec *vel, s32 owner, s32 se) {
    s32 i;
    Entry *entry = D_8013FB90_beams;

    for (i = 3; i >= 0; i--, entry++) {
        if (entry->state == 0) {
            entry->state = 1;
            entry->src = src;
            entry->vel = *vel;
            entry->owner = owner;
            entry->se = se;
            return;
        }
    }
}
