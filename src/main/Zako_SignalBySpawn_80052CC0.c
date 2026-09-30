#include "ctx.h"
#include "zako.h"

extern s8 D_800E7870_zakoSpawnSlots[];
extern Zako D_800E6A20_zako[];

// // Sets monkeySignal (0xCF) of the slot spawned from spawn entry arg0 (via D_800E7870_zakoSpawnSlots)
void Zako_SignalBySpawn_80052CC0(s16 arg0, s8 arg1) {
    s32 idx;

    idx = D_800E7870_zakoSpawnSlots[arg0];
    if (idx != -1) {
        D_800E6A20_zako[idx].monkeySignal = arg1;
    }
}
