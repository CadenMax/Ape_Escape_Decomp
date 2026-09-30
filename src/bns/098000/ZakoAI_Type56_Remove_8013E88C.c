#include "ctx.h"

extern void Zako_Kill_80051EB8(int, int);
extern void Collision_Remove_80072078(void *);
extern void Target_Remove_8007CE24(void *);
extern void ZakoAI_Type56_SatellitesExplodeAll_8013E730(void);

extern u8 D_80140D00[];
extern u8 D_80140D38[];

void ZakoAI_Type56_Remove_8013E88C(int arg0) {
    Zako_Kill_80051EB8(arg0, 0);
    Collision_Remove_80072078(D_80140D00);
    Target_Remove_8007CE24(D_80140D38);
    ZakoAI_Type56_SatellitesExplodeAll_8013E730();
}
