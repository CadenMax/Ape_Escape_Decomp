#include "ctx.h"
#include "zako.h"

typedef struct Pos3 {
    s16 x;
    s16 y;
    s16 z;
} Pos3;

extern u16 D_800AE9D0_rand1;

#define D_800AE9D2_rand2 (*(u16 *) ((u8 *) &D_800AE9D0_rand1 + 2))

extern s32 func_8002FC40(s32 angle);
extern s32 func_8002FB70(s32 angle);
extern void Effect_SpawnSmoke_8006D5A8(Pos3 *pos);

void ZakoAI_Type3F_DamageFire_8013F240(Zako *arg0, s32 arg1) {
    Pos3 sp10;
    s32 ang;

    if (arg1 != 0) {
        D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1;
        ang = (arg0->heading + (s32) ((D_800AE9D0_rand1 >> 8) << 12) / 1020 + 0x600) % 4096;
    } else {
        D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1;
        ang = (arg0->heading + (s32) ((D_800AE9D0_rand1 >> 8) << 12) / 510 + 0xC00) % 4096;
    }
    sp10.x = arg0->posX + ((func_8002FC40(ang) << 8) >> 12);
    D_800AE9D2_rand2 = D_800AE9D2_rand2 * 5 + 1;
    sp10.y = arg0->posY - (D_800AE9D2_rand2 >> 9) - 0x12C;
    sp10.z = arg0->posZ + ((func_8002FB70(ang) << 8) >> 12);
    Effect_SpawnSmoke_8006D5A8(&sp10);
}
