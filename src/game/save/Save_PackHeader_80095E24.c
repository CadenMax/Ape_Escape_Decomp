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
    u8 a; u8 pa[3];
    u8 b; u8 pb[3];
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

extern s32 Sound_GetVolume_8008658C(Pair *);

s32 Save_PackHeader_80095E24(void) {
    Pair t;
    s32 m;

    D_800E00D8_save.options = 0;
    Sound_GetVolume_8008658C(&t);
    m = 0xFF0000;
    D_800E00D8_save.options |= (t.a << 16) & m;
    D_800E00D8_save.options |= (u8)t.b << 24;

    if (D_800EC410_game.stereo != 0) {
        D_800E00D8_save.options |= 1;
    }

    if (D_800EC410_game.vibration != 0) {
        D_800E00D8_save.options |= 2;
    }

    D_800E00D8_save.livesChipsPacked = D_800EC410_game.lives | (D_800EC410_game.energyChips << 8);
    D_800E00D8_save.gadgetsOwned = D_800F51E0_gadgets.owned;
    D_800E00D8_save.gadgetButtons = *(s32 *)D_800F51E0_gadgets.buttons;
    D_800E00D8_save.heldGadgetAmmoPacked = ((D_800EC392_heldGadget << 16) & m) | (D_800F51E0_gadgets.slingAmmoFlash << 8) | D_800F51E0_gadgets.slingAmmoGuided;
    D_800E00D8_save.slingMaxPacked = ((D_800EC410_game.slingFlashMax << 8) & 0xFF00) | (u8)D_800EC410_game.slingGuidedMax;
    return 0;
}
