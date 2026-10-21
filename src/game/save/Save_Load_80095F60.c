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

s32 Save_Load_80095F60(void) {
    Pair t;
    s32 i;
    u8 *dst;

    D_800E00D8_save = D_800E1940_cardFile.slot[D_800E3946_cardSlot];
    D_800EC410_game.lives = D_800E00D8_save.livesChipsPacked & 0xFF;
    D_800EC410_game.energyChips = ((s16)D_800E00D8_save.livesChipsPacked >> 8) & 0xFF;
    D_800F51E0_gadgets.owned = D_800E00D8_save.gadgetsOwned;
    *(s32 *)D_800F51E0_gadgets.buttons = D_800E00D8_save.gadgetButtons;
    D_800F51E0_gadgets.slingAmmoFlash = D_800E00D8_save.heldGadgetAmmoPacked >> 8;
    D_800F51E0_gadgets.slingAmmoGuided = D_800E00D8_save.heldGadgetAmmoPacked;
    D_800EC410_game.slingFlashMax = (D_800E00D8_save.slingMaxPacked >> 8) & 0xFF;
    D_800EC410_game.slingGuidedMax = D_800E00D8_save.slingMaxPacked & 0xFF;
    Gadget_Switch_8007ACC4((D_800E00D8_save.heldGadgetAmmoPacked >> 16) & 0xFF, -1);

    if (D_800E00D8_save.options & 1) {
        D_800EC410_game.stereo = 1;
    } else {
        D_800EC410_game.stereo = 0;
    }

    if (D_800E00D8_save.options & 2) {
        D_800EC410_game.vibration = 1;
    } else {
        D_800EC410_game.vibration = 0;
    }

    t.a = (D_800E00D8_save.options >> 16) & 0xFF;
    t.b = D_800E00D8_save.options >> 24;
    Sound_SetVolume_800863BC(t);
    D_800EC410_game.gameOvers = D_800E00D8_save.gameOvers;
    D_800EC410_game.selEra = D_800E00D8_save.stageCursor >> 16;
    D_800EC410_game.selStage = D_800E00D8_save.stageCursor;
    dst = D_800DF8E0_roomMonkeyStates;

    for (i = 0; i < 0x2F0; i++) {
        dst[i] = D_800E00D8_save.roomMonkeyStates[i];
    }

    for (i = 0; i < 0x20; i++) {
        D_800DFD30_stageStatus[i] = D_800E00D8_save.stageStatus[i];
        D_800DFD58_stageMonkeysCaught[i] = D_800E00D8_save.monkeysCaught[i];
        D_800DFE00_bestTimes[i] = D_800E00D8_save.bestTimes[i];
    }

    for (i = 0; i < 0x80; i++) {
        D_800DFC30_coinTable[i] = D_800E00D8_save.coinTable[i];
    }

    for (i = 0; i < 0x20; i++) {
        D_800DFD80_saveFlags[i] = D_800E00D8_save.flags[i];
    }

    for (i = 0; i < 8; i++) {
        D_800DFE98_progressBytes[i] = D_800E00D8_save.progressBytes[i];
    }

    D_800DFE8C_trainingDone = D_800E00D8_save.trainingDone;
    D_800DFE90_raceFlags = D_800E00D8_save.raceFlags;
    D_800DFEB8_briefedEras = D_800E00D8_save.briefedEras;
    D_800DFEBC_seenCutscenes = D_800E00D8_save.seenCutscenes;
    D_800EC410_game.coins = Save_CountCoins_80084AD4();

    if (D_800DFE90_raceFlags & 0x10) {
        D_800EC410_game.coins += 5;
    }

    if (D_800DFE90_raceFlags & 0x1000) {
        D_800EC410_game.coins += 5;
    }

    return 0;
}
