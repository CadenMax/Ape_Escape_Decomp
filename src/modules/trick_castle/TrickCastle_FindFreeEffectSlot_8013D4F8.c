#include "ctx.h"

typedef struct {
    u8 unk00[0x10];
    s8 timer;                           // frames left, 0 = free
    u8 unk11[3];
} Unk8013D4F8;

extern s32 D_80144F30_effectSlotCount;
extern Unk8013D4F8 *D_80144F34_effectSlots;

s32 TrickCastle_FindFreeEffectSlot_8013D4F8(void) {
    s32 i;
    s32 n;
    Unk8013D4F8 *p;

    i = 0;

    if (D_80144F30_effectSlotCount > 0) {
        n = D_80144F30_effectSlotCount;
        p = D_80144F34_effectSlots;
        do {
            if (p->timer == 0) {
                return i;
            }

            i++;
            p++;
        } while (i < n);
    }

    return -1;
}
