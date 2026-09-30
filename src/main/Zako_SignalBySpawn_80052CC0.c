#include "ctx.h"
#include "zako.h"

extern s8 D_800E7870_zakoSpawnSlots[];
extern Zako D_800E6A20_zako[];

// // Sets monkeySignal (0xCF) of the slot spawned from spawn entry spawnIdx (via D_800E7870_zakoSpawnSlots)
void Zako_SignalBySpawn_80052CC0(s16 spawnIdx, s8 signal) {
    s32 slot;

    slot = D_800E7870_zakoSpawnSlots[spawnIdx];
    if (slot != -1) {
        D_800E6A20_zako[slot].monkeySignal = signal;
    }
}
