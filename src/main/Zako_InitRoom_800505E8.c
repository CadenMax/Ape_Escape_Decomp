#include "ctx.h"
#include "game.h"
#include "zako.h"

typedef struct {
    u16 unk0;
    u8 pad2[0x1E];
} Entry;

typedef struct {
    s32 *unk0;
    Entry *unk4;
    void *unk8;
    s16 unkC;
    s16 unkE;
    s16 unk10;
    u8 unk12;
    u8 unk13;
    u8 unk14;
    u8 pad15[3];
    u8 unk18;
    u8 pad19[6];
    u8 unk1F;
    u8 pad20[3];
    u8 unk23;
} Unk800E7890;

typedef struct {
    u8 unk0;
    u8 unk1;
    u8 pad2;
    u8 unk3;
    u8 unk4;
    u8 pad5;
    s16 unk6;
} Unk800E7860;

typedef struct {
    s32 magic;
    u16 unk4;
    u16 unk6;
    s32 unk8;
    s32 unkC;
} Hdr;

typedef struct {
    u8 pad0[0x28];
    s32 unk28;
} Unk800EC060;

extern Unk800EC060 D_800EC060_roomGrid;
extern Game D_800EC410_game;
extern Unk800E7890 D_800E7890_zakoCtl;
extern Unk800E7860 D_800E7860_zakoGen;
extern Zako D_800E6A20_zako[];
extern s8 D_800E7870_zakoSpawnSlots[];
extern s16 D_800B4E10_offscreenFarZ;
extern s16 D_800B4E12_offscreenFarZWide;
extern u32 D_800B8DC0_zakoRoomKills[];
extern s32 D_800A5040_strZakoSightOverflow;

extern void Zako_ClearFrameHooks_80057578(void);
extern void Zako_InitDebugMenu_8005880C(void);
extern s32 Zako_IsNotPlacedType_800505A0(s32);
extern void Zako_Spawn_800508D8(Zako *, Entry *, s32);
extern void Zako_ClearRoomKills_800509C4(void);
extern s32 Level_FirstRoom_8009772C(s32);
extern void func_800A3800(s32 *);
extern void Zako_Kill_80051EB8(Zako *, s32);

void Zako_InitRoom_800505E8(void) {
    s32 v;
    s32 w;
    s32 i;
    Hdr *hdr;
    Entry *e;
    Zako *o;
    Zako *o2;
    u32 bits;
    s32 idx;

    v = D_800EC060_roomGrid.unk28;
    if (v > 0x555) {
        v = 0x555;
    }
    D_800B4E10_offscreenFarZ = v;
    w = D_800EC060_roomGrid.unk28 + 0x177;
    if (w > 0xAAA) {
        w = 0xAAA;
    }
    D_800B4E12_offscreenFarZWide = w;
    D_800E7890_zakoCtl.unk14 = 0;
    D_800E7890_zakoCtl.unk1F = 0;
    D_800E7890_zakoCtl.unk18 = 1;
    D_800E7890_zakoCtl.unk12 = 0;
    D_800E7890_zakoCtl.unk13 = 0;
    D_800E7890_zakoCtl.unkC = 0;
    D_800E7890_zakoCtl.unkE = 0;
    D_800E7890_zakoCtl.unk10 = 0;
    D_800E7890_zakoCtl.unk23 = 0;
    D_800E7860_zakoGen.unk0 = 0;
    D_800E7860_zakoGen.unk1 = 0;
    D_800E7860_zakoGen.unk4 = 0;
    D_800E7860_zakoGen.unk3 = 0;
    D_800E7860_zakoGen.unk6 = 0;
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
    e = (Entry *)((u8 *)hdr + hdr->unk8);
    D_800E7890_zakoCtl.unkC = hdr->unk4;
    D_800E7890_zakoCtl.unkE = hdr->unk6;
    D_800E7890_zakoCtl.unk0 = (s32 *)hdr;
    D_800E7890_zakoCtl.unk4 = e;
    D_800E7890_zakoCtl.unk8 = (u8 *)hdr + hdr->unkC;
    *(u8 *)hdr = 0x78;
    o2 = D_800E6A20_zako;
    for (i = 0; i < D_800E7890_zakoCtl.unkC; i++) {
        if (e[i].unk0 < 0xB7 && Zako_IsNotPlacedType_800505A0(e[i].unk0) == 0) {
            Zako_Spawn_800508D8(o2, &e[i], i);
            o2++;
            D_800E7890_zakoCtl.unk10++;
        }
    }
    if (D_800EC410_game.exitReason.b == 0xD) {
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
    for (i = 0; i < D_800E7890_zakoCtl.unk10; i++, o++) {
        if ((bits & 1) && ((o->flags.w >> 4) & 1) && o->type != 0x4C) {
            Zako_Kill_80051EB8(o, 0);
        }
        do {
            bits >>= 1;
        } while (0);
    }
}
