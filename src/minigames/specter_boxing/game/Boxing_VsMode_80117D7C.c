#include "ctx.h"
#include "boxer.h"

extern s16 D_80135E22_loadedModelP2;
extern s16 D_80135E20_loadedModel;
extern s16 D_80135E48_player1Boxer;
extern s16 D_80135E4C_player2Boxer;
extern Boxer D_80146380_boxers[2];
extern void Boxing_LoadHeads_80110464(void);
extern s16 Boxing_SelectBoxer_8010CE00(s16 id, s16 player, u16 flags);
extern s16 Boxing_RunGame_80116FCC(s16 arg);
extern s16 Boxing_PlaySE_80112038(s16 idx);

void Boxing_VsMode_80117D7C(void) {
    s16 r;

    D_80135E22_loadedModelP2 = -1;
    D_80135E20_loadedModel = -1;
    Boxing_LoadHeads_80110464();
    r = Boxing_SelectBoxer_8010CE00(D_80135E48_player1Boxer, 0, 9);
    if (r >= 0) {
        D_80135E48_player1Boxer = r;
    }

    D_80146380_boxers[0].id = D_80135E48_player1Boxer;
    r = Boxing_SelectBoxer_8010CE00(D_80135E4C_player2Boxer, 1, 0xA);
    if (r >= 0) {
        D_80135E4C_player2Boxer = r;
    }

    D_80146380_boxers[1].id = D_80135E4C_player2Boxer;

    while (Boxing_RunGame_80116FCC(0x1000) == -2) {
        Boxing_PlaySE_80112038(3);
    }
}
