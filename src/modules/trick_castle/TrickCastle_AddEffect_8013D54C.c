#include "ctx.h"

typedef struct Blob8 {
    s8 b[8];
} Blob8;

typedef struct Entry {
    Blob8 pos;                          // first 8 bytes: the position (ring centre, drift position, ribbon's first edge point)
    Blob8 unk08;
    s8 timer;                           // frames left (8, or 0x10 for kind 2)
    s8 prev;                            // the `prev` argument: slot the ribbon joins
    s8 zakoSlot;                        // owning zako slot
    s8 type;                            // handler index (0 ribbon, 1 drift, 2 ring)
} Entry;

extern Entry *D_80144F34_effectSlots;
extern s32 TrickCastle_FindFreeEffectSlot_8013D4F8(void);

s32 TrickCastle_AddEffect_8013D54C(s32 type, s32 zakoSlot, Blob8 *p0, Blob8 *p1, s32 prev) {
    s32 slot;
    Entry *fx;

    slot = TrickCastle_FindFreeEffectSlot_8013D4F8();
    if (slot == -1) {
        return -1;
    }

    fx = &D_80144F34_effectSlots[slot];
    fx->timer = 8;
    fx->pos = *p0;
    fx->unk08 = *p1;
    fx->prev = prev;
    fx->zakoSlot = zakoSlot;
    fx->type = type;
    if (type == 2) {
        fx->timer = 0x10;
    }

    return slot;
}
