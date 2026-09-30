#include "ctx.h"
#include "zako.h"

typedef struct Arg800508D8 {
    /* 0x00 */ u8 unk0;
    /* 0x01 */ u8 unk1;
    /* 0x02 */ s16 unk2;
    /* 0x04 */ s16 unk4;
    /* 0x06 */ s16 unk6;
    /* 0x08 */ u16 unk8;
    /* 0x0A */ u16 unkA;
    /* 0x0C */ u16 unkC;
    /* 0x0E */ u16 unkE;
    /* 0x10 */ char pad10[0x6];
    /* 0x16 */ u8 unk16;
} Arg800508D8;

extern s8 D_800E7870_zakoSpawnSlots[];

extern void Zako_SetPath_800583DC(Zako *, s32);
extern void Zako_InitSlot_80050D24(Zako *, s32);
extern void Zako_InitGenerator_80057FF0(Zako *, s32, s32);

void Zako_Spawn_800508D8(Zako *z, Arg800508D8 *spawn, s32 spawnIdx) {
    z->type = spawn->unk0;
    z->posX = spawn->unk2;
    z->posY = spawn->unk4;
    z->posZ = spawn->unk6;
    z->searchRadius = spawn->unk8;
    z->areaRadius = spawn->unkA;
    z->roomObj = spawn->unkC;
    z->pathLen = 0;
    z->flags.w &= ~8;
    if (spawn->unkE != 0xFFFF) {
        Zako_SetPath_800583DC(z, spawn->unkE);
    }
    Zako_InitSlot_80050D24(z, z->type);
    D_800E7870_zakoSpawnSlots[spawnIdx] = z->slot;
    Zako_InitGenerator_80057FF0(z, z->type, z->slot);
    spawn->unk16 = 1;
    z->spawner = spawnIdx;
}
