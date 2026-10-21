#include "ctx.h"
typedef struct { s16 x,y,z; } Vec;
typedef struct { s16 x,y,z; char pad[6]; s16 timer; char pE[4]; s16 mayDropItem; } Actor; // 0x12 nonzero: a ground hit may drop item 1 (FireShot's last argument)
extern u16 D_800AE9D0_rand1;
extern void ZakoAI_Type3F_ShotBurst_8013D850(Actor*);
extern void Sound_PlaySEAt_80087AF8(s32,Vec*);
extern void Items_Drop_80083B78(s32,SVECTOR*,s32,s32);
void ZakoAI_Type3F_EndShot_8013D890(Actor* actor,s32 enabled) {
    Vec pos = {actor->x,actor->y,actor->z};
    SVECTOR p;
    actor->timer=0;
    ZakoAI_Type3F_ShotBurst_8013D850(actor);
    Sound_PlaySEAt_80087AF8(0x4D,&pos);

    if (enabled && actor->mayDropItem) {
        D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1;
        if ((D_800AE9D0_rand1 >> 8) < 0x80) {
            p.vx=actor->x;
            p.vy=actor->y;
            p.vz=actor->z;
            Items_Drop_80083B78(1,&p,3,0);
        }
    }
}
