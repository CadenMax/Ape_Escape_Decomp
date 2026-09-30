#include "ctx.h"

typedef struct {
    s16 unk0;
    u8 pad2[0x16];
    u8 unk18[0x10];
    u8 unk28[0x20];
    u8 unk48[0x20];
    u16 unk68[0x80];
    s32 unk168[0x63];
    u8 unk2F4[0x2F0];
    u8 pad5E4[0x690 - 0x5E4];
    s32 unk690[0x20];
    s32 unk710;
    s32 unk714;
    u8 pad718[0x794 - 0x718];
    s32 unk794;
} UnkE00D8;

extern UnkE00D8 D_800E00D8_save;
extern u8 D_800DF8E0_roomMonkeyStates[][8];
extern u8 D_800DFD30_levelStatus[];
extern u8 D_800DFD58_levelMonkeysCaught[];
extern s32 D_800DFE00_bestTimes[];
extern s32 D_800DFD80_saveFlags[];

typedef struct { s32 a; s32 b; s32 c; s32 arr[8]; s32 d; s32 e; } S8C;
extern s32 D_800DFE8C_trainingDone;
extern s32 D_800DFE90_raceFlags;
extern s32 D_800DFE98_progressBytes[];
extern s32 D_800DFEB8_briefedEras;
extern s32 D_800DFEBC_seenCutscenes;




extern void Save_ClearCoins_80084990(void);
extern s32 Save_PackHeader_80095E24(void);

s32 Save_NewGame_80095A40(void) {
    s32 i;
    s32 j;

    for (i = 0; i < 0x6A; i++) {
        for (j = 0; j < 8; j++) {
            D_800DF8E0_roomMonkeyStates[i][j] = 0;
        }
    }
    for (i = 0; i < 0x23; i++) {
        D_800DFD30_levelStatus[i] = 0;
        D_800DFD58_levelMonkeysCaught[i] = 0;
        D_800DFE00_bestTimes[i] = -1;
    }
    Save_ClearCoins_80084990();
    D_800E00D8_save.unk0 = 1;
    Save_PackHeader_80095E24();
    for (i = 0; i < 0x10; i++) {
        D_800E00D8_save.unk18[i] = 0;
    }
    for (i = 0; i < 0x2F0; i++) {
        D_800E00D8_save.unk2F4[i] = 0;
    }
    for (i = 0; i < 0x20; i++) {
        D_800E00D8_save.unk28[i] = 0;
        D_800E00D8_save.unk48[i] = 0;
        D_800E00D8_save.unk690[i] = -1;
    }
    for (i = 0; i < 0x80; i++) {
        D_800E00D8_save.unk68[i] = 0xFFFF;
    }
    for (i = 0; i < 0x63; i++) {
        D_800E00D8_save.unk168[i] = 0;
    }
    D_800E00D8_save.unk710 = 0;
    D_800E00D8_save.unk714 = 0;
    D_800E00D8_save.unk794 = 0;
    for (i = 0; i < 0x20; i++) {
        D_800DFD80_saveFlags[i] = 0;
    }
    for (i = 0; i < 8; i++) {
        D_800DFE98_progressBytes[i] = 0;
    }
    D_800DFE8C_trainingDone = 0;
    D_800DFE90_raceFlags = 0;
    D_800DFEB8_briefedEras = 0;
    D_800DFEBC_seenCutscenes = 0;
    return 0;
}
