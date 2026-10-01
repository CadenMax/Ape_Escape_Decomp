#include "ctx.h"
#include "zako.h"
#include "game.h"

typedef struct Vec3s16 {
    s16 x;
    s16 y;
    s16 z;
} Vec3s16;

extern Game D_800EC410_game;
extern u16 D_800AE9D0_rand1;

extern s32 func_8002FC40(s32);
extern s32 func_8002FB70(s32);
extern void Effect_Spawn_80069918(s32, Vec3s16 *);
extern void Obj_PlaySE_80055424(Zako *, s32);

void ZakoAI_Type6A_DyingBlasts_8013F264(Zako *z) {
    Vec3s16 pos;
    s32 base;
    s32 ang;

    if ((D_800EC410_game.frame % 5) == 0 || (D_800EC410_game.frame % 17) == 0) {
        D_800AE9D0_rand1 = (D_800AE9D0_rand1 * 5) + 1;
        base = z->heading + ((((s32) (D_800AE9D0_rand1 >> 8)) << 12) / 510);
        ang = (base + 0xC00) % 0x1000;
        pos.x = z->posX + ((func_8002FC40(ang) << 8) >> 12);
        D_800AE9D0_rand1 = (D_800AE9D0_rand1 * 5) + 1;
        pos.y = z->posY - ((D_800AE9D0_rand1 >> 9) + 0xFA);
        pos.z = z->posZ + ((func_8002FB70(ang) << 8) >> 12);
        Effect_Spawn_80069918(0x102, &pos);
        Obj_PlaySE_80055424(z, 0x4D);
        Obj_PlaySE_80055424(z, 0x6C);
    }
}
