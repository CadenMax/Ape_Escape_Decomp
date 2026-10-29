#include "ctx.h"
#include "boxing.h"

// Data only this file uses. A definition here is placed at its original address; what is still extern
// lives in the image's disassembly.
extern u16 D_80146722_boxer1Id[];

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
