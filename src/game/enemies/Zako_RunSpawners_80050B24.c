#include "ctx.h"
#include "zako.h"
#include "player.h"

extern ZakoCtl D_800E7890_zakoCtl;
extern Player D_800EC2A0_player;

extern s32 Zako_FindFreeSlot_80050CD0();
extern void Zako_Spawn_800508D8(s32, ZakoSpawn *, s32);

// Enemy spawn points (list in D_800E7890_zakoCtl+4): each has a remaining count
// (+0x10) and radius (+0x12); when it has no live zako (+0x16), the player is beyond that radius in x/z and a slot is free it spawns
// (Zako_Spawn_800508D8) and uses one up.
void Zako_RunSpawners_80050B24(void) {
    ZakoSpawn *e;
    s32 i;
    s16 x;
    s16 z;
    s32 dx;
    s32 dz;
    s32 r;

    e = D_800E7890_zakoCtl.spawns;
    x = D_800EC2A0_player.posX;
    z = D_800EC2A0_player.posZ;

    for (i = 0; i < D_800E7890_zakoCtl.spawnCount; i++) {
        if (e[i].spawned == 0 && e[i].spawnCount != 0) {
            dx = e[i].x - x;
            dz = e[i].z - z;
            if (e[i].spawnRadius * e[i].spawnRadius < dx * dx + dz * dz) {
                r = Zako_FindFreeSlot_80050CD0();
                if (r != 0) {
                    e[i].spawned = 1;
                    e[i].spawnCount--;
                    Zako_Spawn_800508D8(r, &e[i], i);
                }
            }
        }
    }
}
