#include "ctx.h"
#include "zako.h"
#include "game.h"

extern u8 D_801418F8_type6ABeam[];
extern Game D_800EC410_game;
extern void ZakoAI_Type6A_BeamGlow_8013E310(Zako *, void *, s32, s32);
extern void ZakoAI_Type6A_UpdateBeam_8013E49C(Zako *, SVECTOR *);
extern s32 Zako_PopHitResult_8005830C(Zako *, s32);
extern s16 ZakoAI_Type6A_IsStickShaken_8013D770(void);
extern void Effect_DrawBolt_8006F2D4(SVECTOR *, u8 *, s32);
extern void ZakoAI_Type6A_StopLoopSE_8013E260(Zako *);

void ZakoAI_Type6A_Beam_8013E580(Zako *o) {
    SVECTOR v;
    SVECTOR *a;
    SVECTOR *b;

    a = ((SVECTOR *)o->attach0);
    b = ((SVECTOR *)o->attach1);
    v.vx = (a->vx + b->vx) / 2;
    v.vy = (a->vy + b->vy) / 2;
    v.vz = (a->vz + b->vz) / 2;

    switch (o->state) {
    case 6:
        ZakoAI_Type6A_BeamGlow_8013E310(o, &v, 0x78 - o->countdown * 24, 0x78 - o->countdown * 24);
        o->flags.w &= ~1;
        break;
    case 7:
        ZakoAI_Type6A_UpdateBeam_8013E49C(o, &v);
        break;
    default:
        if (o->flags.w & 1) {
            if (Zako_PopHitResult_8005830C(o, 0) == 6 && ZakoAI_Type6A_IsStickShaken_8013D770() == 0) {
                ZakoAI_Type6A_BeamGlow_8013E310(o, D_801418F8_type6ABeam, 0x78, 0x78);
                Effect_DrawBolt_8006F2D4(&v, D_801418F8_type6ABeam, (u16)D_800EC410_game.frame);
                break;
            }

            ZakoAI_Type6A_StopLoopSE_8013E260(o);
            o->flags.w &= ~1;
        }
        break;
    }
}
