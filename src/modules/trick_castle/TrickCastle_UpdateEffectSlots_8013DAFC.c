#include "ctx.h"
#include "zako.h"

typedef struct {
    u8 pad[0x10];
    s8 timer, pad11, object, type;
} Entry;

extern s32 D_80144F30_effectSlotCount;
extern Entry *D_80144F34_effectSlots;
extern Zako D_800E6A20_zako[];
extern s32 (*D_80144950_effectHandlers[])(Entry *);

// D_80144950_effectHandlers = {TrickCastle_EffectRibbon, TrickCastle_EffectDrift, TrickCastle_EffectRing}, indexed by the slot's kind byte (+0x13).
void TrickCastle_UpdateEffectSlots_8013DAFC(void) {
    s32 i = 0;

    if (i < D_80144F30_effectSlotCount) {
        do {
            Entry *entry = &D_80144F34_effectSlots[i];

            if (entry->timer != 0) {
                entry->timer--;
                if (entry->timer != 0 && !((D_800E6A20_zako[entry->object].flags.w >> 2) & 1)) {
                    D_80144950_effectHandlers[entry->type](entry);
                }
            }

            i++;
        } while (i < D_80144F30_effectSlotCount);
    }
}
