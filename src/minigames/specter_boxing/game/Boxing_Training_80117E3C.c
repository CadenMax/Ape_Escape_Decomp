#include "ctx.h"

extern s16 D_80135E22_loadedModelP2;
extern s16 D_80135E20_loadedModel;
extern s16 D_80135E48_player1Boxer;
extern u16 D_80146722_boxer1Id[];
extern void Boxing_LoadHeads_80110464(void);
extern s16 Boxing_SelectBoxer_8010CE00(s16 id, s16 player, u16 flags);
extern s16 Boxing_RunGame_80116FCC(s16 arg);
extern s16 Boxing_PlaySE_80112038(s16 idx);

void Boxing_Training_80117E3C(void) {
    s16 r;

    D_80135E22_loadedModelP2 = -1;
    D_80135E20_loadedModel = -1;
    Boxing_LoadHeads_80110464();
    r = Boxing_SelectBoxer_8010CE00(D_80135E48_player1Boxer, 0, 3);
    if (r >= 0) {
        D_80135E48_player1Boxer = r;
    }

    D_80146722_boxer1Id[0] = D_80135E48_player1Boxer;

    while (Boxing_RunGame_80116FCC(0x800) == -2) {
        Boxing_PlaySE_80112038(3);
    }
}
