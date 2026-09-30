#include "ctx.h"
#include "game.h"

typedef struct {
    s16 unk0;
    u8 pad2[0x26];
    u8 unk28[0x20];
    u8 unk48[0x20];
    u16 unk68[0x80];
    u8 pad168[0x2F4 - 0x168];
    u8 unk2F4[0x2F0];
    u8 pad5E4[0x664 - 0x5E4];
    s32 unk664;
    s32 unk668;
    s32 unk66C[8];
    s32 unk68C;
    s32 unk690[0x20];
    s32 unk710;
    u8 pad714[4];
    s32 unk718;
} UnkE00D8;

extern UnkE00D8 D_800E00D8_save;
extern Game D_800EC410_game;
extern u16 D_800DFC30_coinTable[];
extern s32 D_800DFE90_raceFlags;
extern s32 D_800DFE00_bestTimes[];
extern u8 D_800DF8E0_roomMonkeyStates[];
extern u8 D_800DFD30_levelStatus[];
extern u8 D_800DFD58_levelMonkeysCaught[];
extern s32 D_800DFE98_progressBytes[];
extern s32 D_800DFE8C_trainingDone;
extern s32 D_800DFEB8_briefedEras;
extern s32 D_800DFEBC_seenCutscenes;

extern s32 Stage_IsTimed_80097758(void);
extern s32 Level_FirstRoom_8009772C(s32);
extern void Save_PackHeader_80095E24(void);
extern void Save_StoreFlags_80095DCC(void);

s32 Save_Commit_80095C1C(void) {
    s32 i;
    u8 *src;

    D_800E00D8_save.unk0 = Level_FirstRoom_8009772C(D_800EC410_game.level);
    D_800E00D8_save.unk710 = D_800EC410_game.gameOvers;
    Save_PackHeader_80095E24();

    D_800E00D8_save.unk668 = D_800DFE90_raceFlags;
    for (i = 0; i < 0x80; i++) {
        D_800E00D8_save.unk68[i] = D_800DFC30_coinTable[i];
    }

    if (Stage_IsTimed_80097758() != 0) {
        for (i = 0; i < 0x20; i++) {
            D_800E00D8_save.unk690[i] = D_800DFE00_bestTimes[i];
        }
        return 0;
    }

    Save_StoreFlags_80095DCC();
    src = D_800DF8E0_roomMonkeyStates;
    for (i = 0; i < 0x2F0; i++) {
        D_800E00D8_save.unk2F4[i] = src[i];
    }
    for (i = 0; i < 0x20; i++) {
        D_800E00D8_save.unk28[i] = D_800DFD30_levelStatus[i];
        D_800E00D8_save.unk48[i] = D_800DFD58_levelMonkeysCaught[i];
    }
    for (i = 0; i < 8; i++) {
        D_800E00D8_save.unk66C[i] = D_800DFE98_progressBytes[i];
    }
    D_800E00D8_save.unk664 = D_800DFE8C_trainingDone;
    D_800E00D8_save.unk68C = D_800DFEB8_briefedEras;
    D_800E00D8_save.unk718 = D_800DFEBC_seenCutscenes;
    return 0;
}
