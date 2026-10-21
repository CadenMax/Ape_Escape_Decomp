#include "ctx.h"
#include "zako.h"

typedef struct Entry {
    u8 unk00[0x10];
    u8 timer;                           // frames left, 0 = free slot
    u8 prev;                            // slot of the previous entry of the trail (the ribbon draws a quad to it)
    s8 zakoSlot;                        // D_800E6A20_zako slot that owns the entry, -1 = none
    u8 type;                            // index into D_80144950_effectHandlers: 0 ribbon, 1 drift, 2 ring
} Entry;

extern s16 D_800E78A0_zakoCount;
extern Zako D_800E6A20_zako[];
extern s32 D_80144F30_effectSlotCount;
extern Entry *D_80144F34_effectSlots;

extern void TrickCastle_UpdateEffectSlots_8013DAFC(void);
extern void Zako_AddFrameHook_800575A8(void (*arg0)(void));

void TrickCastle_InitEffectSlots_8013D13C(void) {
    s32 i;

    D_80144F30_effectSlotCount = (16 - D_800E78A0_zakoCount) * sizeof(Zako) / sizeof(Entry);
    D_80144F34_effectSlots = (Entry *)&D_800E6A20_zako[D_800E78A0_zakoCount];

    if (D_80144F30_effectSlotCount > 32) {
        D_80144F30_effectSlotCount = 32;
    }

    for (i = D_80144F30_effectSlotCount - 1; i >= 0; i--) {
        D_80144F34_effectSlots[i].timer = 0;
        D_80144F34_effectSlots[i].prev = 0;
        D_80144F34_effectSlots[i].zakoSlot = -1;
    }

    Zako_AddFrameHook_800575A8(&TrickCastle_UpdateEffectSlots_8013DAFC);
}
