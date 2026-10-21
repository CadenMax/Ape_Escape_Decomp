#include "ctx.h"
#include "game.h"
#include "zako.h"

extern ZakoGen D_800E7860_zakoGen;
extern Game D_800EC410_game;
extern void Zako_Kill_80051EB8(Zako *, s32);

void Zako_InitGenerator_80057FF0(Zako *z, s32 type, s32 param) {
    z->flags.w |= 0x40000;

    switch (type) {
    case 0x6F:
        if (D_800EC410_game.room == 0x4C) {
            Zako_Kill_80051EB8(z, 0);
        }
        break;
    case 0x23:
        D_800E7860_zakoGen.slot = param;
        D_800E7860_zakoGen.mode = 1;
        break;
    case 0x57:
        D_800E7860_zakoGen.slot = param;
        D_800E7860_zakoGen.mode = 4;
        break;
    case 0x2E:
    case 0x40:
    case 0x45:
        D_800E7860_zakoGen.slot = param;
        D_800E7860_zakoGen.mode = 2;
        break;
    case 0x3D:
        D_800E7860_zakoGen.slot = param;
        D_800E7860_zakoGen.mode = 3;
        break;
    case 0x1A:
        D_800E7860_zakoGen.live++;
        break;
    default:
        z->flags.w &= 0xFFFBFFFF;
        break;
    }
}
