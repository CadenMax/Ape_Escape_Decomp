#include "ctx.h"
#include "zako.h"
#include "game.h"

extern void Zako_SetTypeModel_80052058(Zako *, s32);
extern void Effect_SpawnZigzag_80070BD0(void *, s32, s32, s32);
extern s32 Player_WithinXZ_80057114(s32, s32, s32);
extern void Obj_PlaySE_80055424(Zako *, s32);
extern Game D_800EC410_game;
extern u16 D_800AE9D0_rand1;

void ZakoAI_Type12_Spark_8014173C(Zako *e, s32 mode) {
    u32 temp;

    switch (mode) {
    case 0:
        Zako_SetTypeModel_80052058(e, 0xA8);
        break;
    case 1:
        Zako_SetTypeModel_80052058(e, 0x17);
        break;
    case 2:
        Zako_SetTypeModel_80052058(e, 0xA9);
        break;
    }

    Effect_SpawnZigzag_80070BD0(&e->posX, 1, 0, 0xC8);

    if (Player_WithinXZ_80057114(e->posX, e->posZ, 0x600) != 0) {
        if (D_800EC410_game.frame % 5 != 0) {
            temp = D_800AE9D0_rand1 * 5 + 1;
            D_800AE9D0_rand1 = temp;

            if (((temp >> 8) & 3) != 0) {
                return;
            }
        }

        Obj_PlaySE_80055424(e, 0x5B);
    }
}
