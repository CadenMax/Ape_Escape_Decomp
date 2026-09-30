#include "ctx.h"
#include "game.h"

typedef struct {
    s16 unk0;
    s16 unk2;
    s32 unk4;
    s32 unk8;
    u32 unkC;
    s32 unk10;
    u32 unk14;
    u8 pad18[0x10];
    u8 unk28[0x20];
    u8 unk48[0x20];
    u16 unk68[0x80];
    u8 pad168[0x2F4 - 0x168];
    u8 unk2F4[0x2F0];
    s32 unk5E4[0x20];
    s32 unk664;
    s32 unk668;
    s32 unk66C[8];
    s32 unk68C;
    s32 unk690[0x20];
    u16 unk710;
    u8 pad712[2];
    u32 unk714;
    s32 unk718;
    u8 pad71C[0x7A0 - 0x71C];
} UnkE00D8;

typedef struct {
    u8 pad0[0x180];
    UnkE00D8 slot[1];
} UnkE1940;

typedef struct {
    u8 pad0[0x88];
    s32 unk88;
    u8 pad8C[0xA1 - 0x8C];
    u8 unkA1;
    u8 unkA2;
    u8 padA3;
    s32 unkA4;
} F51E0;

typedef struct {
    u16 pad;
    u16 lo : 8;
    u16 hi : 8;
} BF;

typedef struct {
    s32 a;
    s32 b;
} Pair;

extern UnkE00D8 D_800E00D8_save;
extern UnkE1940 D_800E1940_cardFile;
extern s16 D_800E3946_cardSlot;
extern Game D_800EC410_game;
extern F51E0 D_800F51E0_gadgets;
extern s8 D_800EC392_heldGadget;
extern s32 D_800E07EC_saveLevelCursor;
extern u8 D_800DF8E0_roomMonkeyStates[];
extern u8 D_800DFD30_levelStatus[];
extern u8 D_800DFD58_levelMonkeysCaught[];
extern s32 D_800DFE00_bestTimes[];
extern u16 D_800DFC30_coinTable[];
extern s32 D_800DFD80_saveFlags[];
extern s32 D_800DFE98_progressBytes[];
extern s32 D_800DFE8C_trainingDone;
extern s32 D_800DFE90_raceFlags;
extern s32 D_800DFEB8_briefedEras;
extern s32 D_800DFEBC;

extern void Sound_GetVolume_8008658C(Pair *);
extern void Sound_SetVolume_800863BC(Pair);
extern void Gadget_Switch_8007ACC4(s32, s32);
extern u16 Save_CountCoins_80084AD4(void);

s32 Save_Load_80095F60(void) {
    Pair t;
    s32 i;
    u8 *dst;

    D_800E00D8_save = D_800E1940_cardFile.slot[D_800E3946_cardSlot];
    D_800EC410_game.lives = D_800E00D8_save.unk2 & 0xFF;
    D_800EC410_game.unk8170 = (D_800E00D8_save.unk2 >> 8) & 0xFF;
    D_800F51E0_gadgets.unkA4 = D_800E00D8_save.unk4;
    D_800F51E0_gadgets.unk88 = D_800E00D8_save.unk8;
    D_800F51E0_gadgets.unkA1 = D_800E00D8_save.unkC >> 8;
    D_800F51E0_gadgets.unkA2 = D_800E00D8_save.unkC;
    D_800EC410_game.unk815C = (D_800E00D8_save.unk10 >> 8) & 0xFF;
    D_800EC410_game.unk815E = D_800E00D8_save.unk10 & 0xFF;
    Gadget_Switch_8007ACC4((D_800E00D8_save.unkC >> 16) & 0xFF, -1);
    if (D_800E00D8_save.unk14 & 1) {
        D_800EC410_game.stereo = 1;
    } else {
        D_800EC410_game.stereo = 0;
    }
    if (D_800E00D8_save.unk14 & 2) {
        D_800EC410_game.vibration = 1;
    } else {
        D_800EC410_game.vibration = 0;
    }
    t.a = (D_800E00D8_save.unk14 >> 16) & 0xFF;
    t.b = D_800E00D8_save.unk14 >> 24;
    Sound_SetVolume_800863BC(t);
    D_800EC410_game.gameOvers = D_800E00D8_save.unk710;
    D_800EC410_game.selEra = D_800E00D8_save.unk714 >> 16;
    D_800EC410_game.selLevel = D_800E00D8_save.unk714;
    dst = D_800DF8E0_roomMonkeyStates;
    for (i = 0; i < 0x2F0; i++) {
        dst[i] = D_800E00D8_save.unk2F4[i];
    }
    for (i = 0; i < 0x20; i++) {
        D_800DFD30_levelStatus[i] = D_800E00D8_save.unk28[i];
        D_800DFD58_levelMonkeysCaught[i] = D_800E00D8_save.unk48[i];
        D_800DFE00_bestTimes[i] = D_800E00D8_save.unk690[i];
    }
    for (i = 0; i < 0x80; i++) {
        D_800DFC30_coinTable[i] = D_800E00D8_save.unk68[i];
    }
    for (i = 0; i < 0x20; i++) {
        D_800DFD80_saveFlags[i] = D_800E00D8_save.unk5E4[i];
    }
    for (i = 0; i < 8; i++) {
        D_800DFE98_progressBytes[i] = D_800E00D8_save.unk66C[i];
    }
    D_800DFE8C_trainingDone = D_800E00D8_save.unk664;
    D_800DFE90_raceFlags = D_800E00D8_save.unk668;
    D_800DFEB8_briefedEras = D_800E00D8_save.unk68C;
    D_800DFEBC = D_800E00D8_save.unk718;
    D_800EC410_game.coins = Save_CountCoins_80084AD4();
    if (D_800DFE90_raceFlags & 0x10) {
        D_800EC410_game.coins += 5;
    }
    if (D_800DFE90_raceFlags & 0x1000) {
        D_800EC410_game.coins += 5;
    }
    return 0;
}
