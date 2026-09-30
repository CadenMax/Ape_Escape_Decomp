#include "ctx.h"

typedef struct Unk8009824C {
    /* 0x000 */ u8 unk0[0x28];
    /* 0x028 */ u8 unk28[0x20];
    /* 0x048 */ u8 unk48[0x20];
    /* 0x068 */ u16 unk68[0x80];
    /* 0x168 */ u8 unk168[0x500];
    /* 0x668 */ s32 unk668;
    /* 0x66C */ s32 unk66C[8];
    /* 0x68C */ s32 unk68C;
    /* 0x690 */ s32 unk690[0x20];
    /* 0x710 */ u8 unk710[0x90];
} Unk8009824C;

extern u16 D_800DFC30_coinTable[];
extern u8 D_800DFD30_levelStatus[];
extern u8 D_800DFD58_levelMonkeysCaught[];
extern s32 D_800DFE00_bestTimes[];
extern s32 D_800DFE90_raceFlags;
extern s32 D_800DFE98_progressBytes[];

void Save_CompletionScore_8009824C(Unk8009824C *arg0);

void Save_CurrentScore_80098168(void) {
    Unk8009824C sp10;
    s32 i;

    sp10.unk668 = D_800DFE90_raceFlags;
    for (i = 0; i < 0x80; i++) {
        sp10.unk68[i] = D_800DFC30_coinTable[i];
    }
    for (i = 0; i < 0x20; i++) {
        sp10.unk690[i] = D_800DFE00_bestTimes[i];
        sp10.unk28[i] = D_800DFD30_levelStatus[i];
        sp10.unk48[i] = D_800DFD58_levelMonkeysCaught[i];
    }
    for (i = 0; i < 8; i++) {
        sp10.unk66C[i] = D_800DFE98_progressBytes[i];
    }
    Save_CompletionScore_8009824C(&sp10);
}
