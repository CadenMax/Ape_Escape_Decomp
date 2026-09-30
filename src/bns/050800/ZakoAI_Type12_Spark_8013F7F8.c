#include "ctx.h"
#include "zako.h"
#include "game.h"

extern Game D_800EC410_game;
extern u16 D_800AE9D0_rand1;

extern void Zako_LoadModel_80052058(Zako *, s32);
extern void Effect_SpawnZigzag_80070BD0(s32 *, s32, s32, s32);
extern s32 Player_WithinXZ_80057114(s32, s32, s32);
extern void Obj_PlaySE_80055424(Zako *, s32);

void ZakoAI_Type12_Spark_8013F7F8(Zako *arg0, s32 arg1) {
    if (arg1 != 0) {
        Zako_LoadModel_80052058(arg0, 0x12);
    } else {
        Zako_LoadModel_80052058(arg0, 0xA7);
    }
    Effect_SpawnZigzag_80070BD0(&arg0->posX, 1, 0, 0xC8);
    if (Player_WithinXZ_80057114(arg0->posX, arg0->posZ, 0x600) != 0) {
        if (D_800EC410_game.frame == (D_800EC410_game.frame / 5) * 5) {
            Obj_PlaySE_80055424(arg0, 0x5B);
        } else {
            D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1;
            if (((D_800AE9D0_rand1 >> 8) & 3) == 0) {
                Obj_PlaySE_80055424(arg0, 0x5B);
            }
        }
    }
}
