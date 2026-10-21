#include "ctx.h"
#include "zako.h"
#include "game.h"

extern Game D_800EC410_game;
extern u16 D_800AE9D2_rand2;
extern void Effect_Spawn_80069918(s32, SVECTOR *);

void ZakoAI_Type09_MouthPuff_8013D7AC(Zako *o, SVECTOR *pos) {
    SVECTOR v;
    s32 n;
    s16 t;

    if (o->anim == 2) {
        n = 15;
    } else if (o->anim == 4) {
        n = 60;
    } else {
        n = 30;
    }

    if (D_800EC410_game.frame % n < 5) {
        D_800AE9D2_rand2 = D_800AE9D2_rand2 * 5 + 1;
        t = pos->vx + ((o->dir.vx * 75) >> 11) - 10;
        v.vx = t + (((u32)(D_800AE9D2_rand2 >> 8) * 5) >> 6);
        D_800AE9D2_rand2 = D_800AE9D2_rand2 * 5 + 1;
        v.vy = (((u32)(D_800AE9D2_rand2 >> 8) * 5) >> 6) + 40 + pos->vy;
        D_800AE9D2_rand2 = D_800AE9D2_rand2 * 5 + 1;
        t = pos->vz + ((o->dir.vz * 75) >> 11) - 10;
        v.vz = t + (((u32)(D_800AE9D2_rand2 >> 8) * 5) >> 6);
        Effect_Spawn_80069918(4, &v);
    }
}
