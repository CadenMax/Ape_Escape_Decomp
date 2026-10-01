#include "ctx.h"
#include "zako.h"
#include "game.h"

typedef struct Vec3s {
    s16 x;
    s16 y;
    s16 z;
} Vec3s;

extern Game D_800EC410_game;
extern u16 D_800AE9D0_rand1;

extern s32 func_8002FC40(s32);
extern s32 func_8002FB70(s32);
extern void Effect_Spawn_80069918(s32, Vec3s *);
extern void Obj_PlaySE_80055424(Zako *, s32);

void ZakoAI_Type42_DeathBursts_8013ED48(Zako *self) {
    Vec3s pos;
    s32 t;
    s32 ang;

    if ((D_800EC410_game.frame % 5 == 0) || (D_800EC410_game.frame % 17 == 0)) {
        D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1;
        t = self->heading + ((s32) ((D_800AE9D0_rand1 >> 8) << 12) / 510);
        ang = (t + 0xC00) % 0x1000;
        pos.x = self->posX + ((func_8002FC40(ang) << 8) >> 12);
        D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1;
        pos.y = self->posY - ((D_800AE9D0_rand1 >> 9) + 0xFA);
        pos.z = self->posZ + ((func_8002FB70(ang) << 8) >> 12);
        Effect_Spawn_80069918(0x102, &pos);
        Obj_PlaySE_80055424(self, 0x4D);
        Obj_PlaySE_80055424(self, 0x6C);
    }
}
