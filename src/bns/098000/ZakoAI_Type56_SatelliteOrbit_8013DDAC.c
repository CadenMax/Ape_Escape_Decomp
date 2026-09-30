#include "ctx.h"
#include "zako.h"
#include "game.h"

typedef struct Obj {
    /* 0x000 */ s8 pad0[0x24];
    /* 0x024 */ s32 unk24;
    /* 0x028 */ s32 unk28;
    /* 0x02C */ s32 unk2C;
    /* 0x030 */ s8 pad30[0x70 - 0x30];
    /* 0x070 */ u8 unk70;
} Obj;

extern s32 D_80140CF4_satelliteCount;
extern Game D_800EC410_game;
extern s32 func_8002FC40(s32);
extern s32 func_8002FB70(s32);

void ZakoAI_Type56_SatelliteOrbit_8013DDAC(Obj *a, Zako *b) {
    s32 ang;
    s32 y;
    volatile s32 *p;

    p = &a->unk24;
    ang = (b->orbitAngle + ((a->unk70 << 12) / D_80140CF4_satelliteCount)) % 4096;
    a->unk24 = b->posX + ((func_8002FC40(ang) * 300) >> 12);
    p[2] = b->posZ + ((func_8002FB70(ang) * 300) >> 12);
    y = ((func_8002FB70((ang + (((D_800EC410_game.frame % 60) << 12) / 60)) & 0xFFF) * 100) >> 12) - 600;
    p[1] = b->posY + y;
}
