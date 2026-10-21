#include "ctx.h"
#include "zako.h"

typedef struct Arg800508D8 {
    u8 type; // 0x00
    u8 unk1; // 0x01
    s16 x; // 0x02
    s16 y; // 0x04
    s16 z; // 0x06
    u16 searchRadius; // 0x08
    u16 areaRadius; // 0x0A
    u16 roomObj; // 0x0C
    u16 path; // 0x0E
    char pad10[0x6]; // 0x10
    u8 spawned; // 0x16
} Arg800508D8;

extern s8 D_800E7870_zakoSpawnSlots[];

extern void Zako_SetPath_800583DC(Zako *, s32);
extern void Zako_InitSlot_80050D24(Zako *, s32);
extern void Zako_InitGenerator_80057FF0(Zako *, s32, s32);

void Zako_Spawn_800508D8(Zako *z, Arg800508D8 *spawn, s32 spawnIdx) {
    z->type = spawn->type;
    z->posX = spawn->x;
    z->posY = spawn->y;
    z->posZ = spawn->z;
    z->searchRadius = spawn->searchRadius;
    z->areaRadius = spawn->areaRadius;
    z->roomObj = spawn->roomObj;
    z->pathLen = 0;
    z->flags.w &= ~8;

    if (spawn->path != 0xFFFF) {
        Zako_SetPath_800583DC(z, spawn->path);
    }

    Zako_InitSlot_80050D24(z, z->type);
    D_800E7870_zakoSpawnSlots[spawnIdx] = z->slot;
    Zako_InitGenerator_80057FF0(z, z->type, z->slot);
    spawn->spawned = 1;
    z->spawner = spawnIdx;
}
