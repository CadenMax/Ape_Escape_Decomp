#include "ctx.h"
#include "game.h"
#include "zako.h"

typedef struct Struct800E7860 {
    u8 unk0;
    u8 unk1;
    u8 unk2;
} Struct800E7860;

extern Struct800E7860 D_800E7860_zakoGen;
extern Game D_800EC410_game;
extern void Zako_Kill_80051EB8(Zako *, s32);

void Zako_InitGenerator_80057FF0(Zako *arg0, s32 arg1, s32 arg2) {
    arg0->flags.w |= 0x40000;
    switch (arg1) {
    case 0x6F:
        if (D_800EC410_game.room == 0x4C) {
            Zako_Kill_80051EB8(arg0, 0);
        }
        break;
    case 0x23:
        D_800E7860_zakoGen.unk2 = arg2;
        D_800E7860_zakoGen.unk0 = 1;
        break;
    case 0x57:
        D_800E7860_zakoGen.unk2 = arg2;
        D_800E7860_zakoGen.unk0 = 4;
        break;
    case 0x2E:
    case 0x40:
    case 0x45:
        D_800E7860_zakoGen.unk2 = arg2;
        D_800E7860_zakoGen.unk0 = 2;
        break;
    case 0x3D:
        D_800E7860_zakoGen.unk2 = arg2;
        D_800E7860_zakoGen.unk0 = 3;
        break;
    case 0x1A:
        D_800E7860_zakoGen.unk1++;
        break;
    default:
        arg0->flags.w &= 0xFFFBFFFF;
        break;
    }
}
