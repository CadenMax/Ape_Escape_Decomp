#include "ctx.h"
#include "game.h"

extern Game D_800EC410_game;
extern void Zako_SetTypeModel_80052058(s32 arg0, s32 arg1);

void ZakoAI_Type1E_FlickerModel_80140554(s32 z) {
    switch (D_800EC410_game.frame & 3) {
    case 0:
        Zako_SetTypeModel_80052058(z, 0x1E);
        break;
    case 1:
        Zako_SetTypeModel_80052058(z, 0x89);
        break;
    case 2:
        Zako_SetTypeModel_80052058(z, 0x8B);
        break;
    case 3:
        Zako_SetTypeModel_80052058(z, 0x8C);
        break;
    }
}
