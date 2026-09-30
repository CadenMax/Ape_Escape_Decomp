#include "ctx.h"
#include "zako.h"
#include "game.h"

typedef struct Vec3s {
    s16 x, y, z;
} Vec3s;

extern Game D_800EC410_game;
extern u16 D_800AE9D0_rand1;
extern s32 func_8002FC40(s32);
extern s32 func_8002FB70(s32);
extern void Effect_Spawn_80069918(s32, Vec3s *);
extern void Obj_PlaySE_80055424(Zako *, s32);

void ZakoAI_Type3F_DeathBursts_8013F860(Zako *arg0) {
    Vec3s sp10;
    s32 angle;
    s32 t;

    if ((D_800EC410_game.frame == (D_800EC410_game.frame / 5) * 5) || (D_800EC410_game.frame == (D_800EC410_game.frame / 17) * 17)) {
        t = (s32) ((u32) ((u16) (D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1) >> 8) << 12) / 510;
        angle = (arg0->heading + t + 0xC00) % 0x1000;
        sp10.x = arg0->posX + ((func_8002FC40(angle) << 8) >> 12);
        sp10.y = arg0->posY - (((u16) (D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1) >> 9) + 0xFA);
        sp10.z = arg0->posZ + ((func_8002FB70(angle) << 8) >> 12);
        Effect_Spawn_80069918(0x102, &sp10);
        Obj_PlaySE_80055424(arg0, 0x4D);
    }
}
