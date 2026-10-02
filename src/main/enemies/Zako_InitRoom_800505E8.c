#include "ctx.h"
#include "game.h"
#include "zako.h"
#include "roomgrid.h"

typedef struct {
    s32 magic;
    u16 spawnCount;                     // .ZED header: spawn entry count
    u16 pathCount;                      // .ZED header: path table entry count
    s32 spawnsOfs;                      // .ZED header: file offset of the spawn entries
    s32 pathsOfs;                       // .ZED header: file offset of the path table
} Hdr;

extern Game D_800EC410_game;
extern ZakoCtl D_800E7890_zakoCtl;
extern ZakoGen D_800E7860_zakoGen;
extern Zako D_800E6A20_zako[];
extern s8 D_800E7870_zakoSpawnSlots[];
extern s16 D_800B4E10_offscreenFarZ;
extern s16 D_800B4E12_offscreenFarZWide;
extern u32 D_800B8DC0_zakoRoomKills[];
extern s32 D_800A5040_strZakoSightOverflow;

extern void Zako_ClearFrameHooks_80057578(void);
extern void Zako_InitDebugMenu_8005880C(void);
extern s32 Zako_IsNotPlacedType_800505A0(s32);
extern void Zako_Spawn_800508D8(Zako *, ZakoSpawn *, s32);
extern void Zako_ClearRoomKills_800509C4(void);
extern s32 Level_FirstRoom_8009772C(s32);
extern void func_800A3800(s32 *);
extern void Zako_Kill_80051EB8(Zako *, s32);

void Zako_InitRoom_800505E8(void) {
    s32 v;
    s32 w;
    s32 i;
    Hdr *hdr;
    ZakoSpawn *e;
    Zako *o;
    Zako *o2;
    u32 bits;
    s32 idx;

    v = D_800EC060_roomGrid.fogStart;
    if (v > 0x555) {
        v = 0x555;
    }
    D_800B4E10_offscreenFarZ = v;
    w = D_800EC060_roomGrid.fogStart + 0x177;
    if (w > 0xAAA) {
        w = 0xAAA;
    }
    D_800B4E12_offscreenFarZWide = w;
    D_800E7890_zakoCtl.mask = 0;
    D_800E7890_zakoCtl.weight = 0;
    D_800E7890_zakoCtl.life = 1;
    D_800E7890_zakoCtl.genTrigger = 0;
    D_800E7890_zakoCtl.unk13 = 0;
    D_800E7890_zakoCtl.spawnCount = 0;
    D_800E7890_zakoCtl.pathCount = 0;
    D_800E7890_zakoCtl.count = 0;
    D_800E7890_zakoCtl.attachCount = 0;
    D_800E7860_zakoGen.mode = 0;
    D_800E7860_zakoGen.live = 0;
    D_800E7860_zakoGen.burstLeft = 0;
    D_800E7860_zakoGen.altPlaceBurstLeft = 0;
    D_800E7860_zakoGen.timer = 0;
    Zako_ClearFrameHooks_80057578();
    for (i = 0; i < 16; i++) {
        D_800E6A20_zako[i].slot = i;
        D_800E6A20_zako[i].flags.w &= ~0x10;
        D_800E7870_zakoSpawnSlots[i] = -1;
    }
    Zako_InitDebugMenu_8005880C();
    hdr = D_800EC410_game.zakoData;
    if (hdr->magic != 0x44455A2E) {
        return;
    }
    e = (ZakoSpawn *)((u8 *)hdr + hdr->spawnsOfs);
    D_800E7890_zakoCtl.spawnCount = hdr->spawnCount;
    D_800E7890_zakoCtl.pathCount = hdr->pathCount;
    D_800E7890_zakoCtl.file = (s32 *)hdr;
    D_800E7890_zakoCtl.spawns = e;
    D_800E7890_zakoCtl.paths = (u8 *)hdr + hdr->pathsOfs;
    *(u8 *)hdr = 0x78;
    o2 = D_800E6A20_zako;
    for (i = 0; i < D_800E7890_zakoCtl.spawnCount; i++) {
        if (e[i].type < 0xB7 && Zako_IsNotPlacedType_800505A0(e[i].type) == 0) {
            Zako_Spawn_800508D8(o2, &e[i], i);
            o2++;
            D_800E7890_zakoCtl.count++;
        }
    }
    if (D_800EC410_game.transitionReq.b == 0xD) {
        Zako_ClearRoomKills_800509C4();
        return;
    }
    o = D_800E6A20_zako;
    idx = D_800EC410_game.room - Level_FirstRoom_8009772C(D_800EC410_game.level);
    if (idx >= 8) {
        func_800A3800(&D_800A5040_strZakoSightOverflow);
        idx = 0;
    }
    bits = D_800B8DC0_zakoRoomKills[idx];
    for (i = 0; i < D_800E7890_zakoCtl.count; i++, o++) {
        if ((bits & 1) && ((o->flags.w >> 4) & 1) && o->type != 0x4C) {
            Zako_Kill_80051EB8(o, 0);
        }
        do {
            bits >>= 1;
        } while (0);
    }
}
