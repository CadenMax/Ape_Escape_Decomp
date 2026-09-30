#include "ctx.h"
#include "game.h"

extern Game D_800EC410_game;
extern void Zako_LoadModel_80052058(s32 arg0, s32 arg1);

void ZakoAI_Type1E_FlickerModel_80140554(s32 arg0) {
    switch (D_800EC410_game.frame & 3) {
    case 0:
        Zako_LoadModel_80052058(arg0, 0x1E);
        break;
    case 1:
        Zako_LoadModel_80052058(arg0, 0x89);
        break;
    case 2:
        Zako_LoadModel_80052058(arg0, 0x8B);
        break;
    case 3:
        Zako_LoadModel_80052058(arg0, 0x8C);
        break;
    }
}
