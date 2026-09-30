#include "ctx.h"
#include "game.h"

typedef struct {
    u8 pad0[2];
    u16 unk2;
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
    u8 unk714;
    u8 pad715;
    u16 unk716;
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
    u8 a; u8 pa[3];
    u8 b; u8 pb[3];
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

extern s32 Sound_GetVolume_8008658C(Pair *);

s32 Save_PackHeader_80095E24(void) {
    Pair t;
    s32 m;

    D_800E00D8_save.unk14 = 0;
    Sound_GetVolume_8008658C(&t);
    m = 0xFF0000;
    D_800E00D8_save.unk14 |= (t.a << 16) & m;
    D_800E00D8_save.unk14 |= (u8)t.b << 24;
    if (D_800EC410_game.stereo != 0) {
        D_800E00D8_save.unk14 |= 1;
    }
    if (D_800EC410_game.vibration != 0) {
        D_800E00D8_save.unk14 |= 2;
    }
    D_800E00D8_save.unk2 = D_800EC410_game.lives | (D_800EC410_game.unk8170 << 8);
    D_800E00D8_save.unk4 = D_800F51E0_gadgets.unkA4;
    D_800E00D8_save.unk8 = D_800F51E0_gadgets.unk88;
    D_800E00D8_save.unkC = ((D_800EC392_heldGadget << 16) & m) | (D_800F51E0_gadgets.unkA1 << 8) | D_800F51E0_gadgets.unkA2;
    D_800E00D8_save.unk10 = ((D_800EC410_game.unk815C << 8) & 0xFF00) | (u8)D_800EC410_game.unk815E;
    return 0;
}
