#include "ctx.h"
#include "player.h"
#include "zako.h"
#include "game.h"

extern Game D_800EC410_game;
extern Player D_800EC2A0_player;
extern u16 D_800AE9D0_rand1;

extern void Obj_PlaySE_80055424(Zako *, s32);
extern void ZakoAI_Type52_SpawnBolt_8013F984(SVECTOR *, SVECTOR *);
extern void VectorNormalSS(SVECTOR *, SVECTOR *);
extern s32 Zako_PopHitResult_8005830C(Zako *, s32);
extern void Obj_Countdown_800558AC(Zako *, s32);
extern s32 Zako_AddHitSphereNear_80058240(Zako *, s32, s16, s16, s16, s32, s32);

void ZakoAI_Type52_Zap_8013FAF4(Zako *obj, SVECTOR *pos) {
    SVECTOR v;
    s32 i;
    s32 scale;
    u16 t;

    if (D_800EC410_game.frame % 5 == 0 || (t = D_800AE9D0_rand1 * 5 + 1, D_800AE9D0_rand1 = t, ((t >> 8) & 3) == 0)) {
        Obj_PlaySE_80055424(obj, 0x5B);
    }

    if (!(obj->flags.w & 1) && D_800EC410_game.frame % 3 == 0) {
        v.vx = D_800EC2A0_player.posX;
        v.vy = D_800EC2A0_player.posY;
        v.vz = D_800EC2A0_player.posZ;
        ZakoAI_Type52_SpawnBolt_8013F984(pos, &v);
    }

    for (i = 8; i > 0; i--) {
        t = D_800AE9D0_rand1 * 5 + 1;
        D_800AE9D0_rand1 = t;
        v.vx = (t >> 8) - 0x80;
        t = D_800AE9D0_rand1 * 5 + 1;
        D_800AE9D0_rand1 = t;
        v.vy = (t >> 8) - 0x80;
        t = D_800AE9D0_rand1 * 5 + 1;
        D_800AE9D0_rand1 = t;
        v.vz = (t >> 8) - 0x80;
        VectorNormalSS(&v, &v);
        t = D_800AE9D0_rand1 * 5 + 1;
        D_800AE9D0_rand1 = t;
        scale = ((t >> 8) << 10) / 255;
        v.vx = pos->vx + ((v.vx * scale) >> 12);
        v.vy = pos->vy + ((v.vy * scale) >> 12);
        v.vz = pos->vz + ((v.vz * scale) >> 12);
        ZakoAI_Type52_SpawnBolt_8013F984(pos, &v);
    }

    if (!(obj->flags.w & 1)) {
        if (Zako_PopHitResult_8005830C(obj, 0) == 6) {
            obj->flags.w |= 1;
            Obj_Countdown_800558AC(obj, 0x1E);
        } else {
            obj->hit[0] = Zako_AddHitSphereNear_80058240(obj, 0x400, pos->vx, pos->vy, pos->vz, 0x401, 0x103);
        }
    }
}
