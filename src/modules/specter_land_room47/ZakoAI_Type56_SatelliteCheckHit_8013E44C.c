#include "ctx.h"
#include "amusec1boss.h"

extern void Zako_SpawnHitEffect_800573C0(void *, int, int, int);
extern void Sound_PlaySE_800878D0(int);
extern void ZakoAI_Type56_SatelliteRemoveCollision_8013E27C(Type56Satellite *);
extern void ZakoAI_Type56_SatelliteLaunchNext_8013E310(int);
extern void SpecterLand_DropItems_8013D2D0(void *);
extern void ZakoAI_Type56_SatelliteStopLoopSE_8013DA84(Type56Satellite *);
extern void ZakoAI_Type56_SatelliteExplode_8013E3B8(Type56Satellite *);

void ZakoAI_Type56_SatelliteCheckHit_8013E44C(Type56Satellite *sat) {
    u32 hit;

    hit = sat->contact >> 0x1C;
    if (hit == 0xB) {
        Zako_SpawnHitEffect_800573C0(sat, 0, 0, 0);
        Sound_PlaySE_800878D0(0x5F);
        Sound_PlaySE_800878D0(0x15);
        ZakoAI_Type56_SatelliteRemoveCollision_8013E27C(sat);
        ZakoAI_Type56_SatelliteLaunchNext_8013E310(sat->id);
        SpecterLand_DropItems_8013D2D0(&sat->posX);
        ZakoAI_Type56_SatelliteStopLoopSE_8013DA84(sat);
        return;
    }

    if (hit == 1) {
        ZakoAI_Type56_SatelliteExplode_8013E3B8(sat);
    }
}
