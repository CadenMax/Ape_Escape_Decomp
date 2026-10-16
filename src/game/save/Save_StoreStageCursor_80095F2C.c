#include "ctx.h"
#include "card.h"
#include "game.h"
#include "gadget.h"

typedef struct {
    u16 pad;
    u16 lo : 8;
    u16 hi : 8;
} BF;

typedef struct {
    s32 a;
    s32 b;
} Pair;

extern CardSlot D_800E00D8_save;
extern CardFile D_800E1940_cardFile;
extern s16 D_800E3946_cardSlot;
extern Game D_800EC410_game;
extern Gadgets D_800F51E0_gadgets;
extern s8 D_800EC392_heldGadget;
extern s32 D_800E07EC_saveStageCursor;
extern u8 D_800DF8E0_roomMonkeyStates[];
extern u8 D_800DFD30_stageStatus[];
extern u8 D_800DFD58_stageMonkeysCaught[];
extern s32 D_800DFE00_bestTimes[];
extern u16 D_800DFC30_coinTable[];
extern s32 D_800DFD80_saveFlags[];
extern s32 D_800DFE98_progressBytes[];
extern s32 D_800DFE8C_trainingDone;
extern s32 D_800DFE90_raceFlags;
extern s32 D_800DFEB8_briefedEras;
extern s32 D_800DFEBC_seenCutscenes;

extern void Sound_GetVolume_8008658C(Pair *);
extern void Sound_SetVolume_800863BC(Pair);
extern void Gadget_Switch_8007ACC4(s32, s32);
extern u16 Save_CountCoins_80084AD4(void);

s32 Save_StoreStageCursor_80095F2C(void) {
    D_800E07EC_saveStageCursor = (D_800EC410_game.selEra << 16) | (D_800EC410_game.selStage & 0xFFFF);
    return 0;
}
