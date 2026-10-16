#include "ctx.h"
#include "amusec1boss.h"

extern void Effect_Spawn_80069918(s32, u16 *);
extern void Sound_PlaySE_800878D0(s32);
extern void Zako_AddHitSphere_8005815C(Type56Satellite *, s32, s32, s32, s32, s32, s32);
extern void ZakoAI_Type56_SatelliteRemoveCollision_8013E27C(Type56Satellite *);
extern void ZakoAI_Type56_SatelliteStopLoopSE_8013DA84(Type56Satellite *);

void ZakoAI_Type56_SatelliteExplode_8013E3B8(Type56Satellite *sat) {
    u16 pos[3];

    pos[0] = (u16)sat->posX;
    pos[1] = (u16)sat->posY;
    pos[2] = (u16)sat->posZ;
    Effect_Spawn_80069918(0x102, pos);
    Sound_PlaySE_800878D0(0x6E);
    Zako_AddHitSphere_8005815C(sat, 0x12C, sat->rootTrans[0], (s16)(sat->rootTrans[1] - 0x64), sat->rootTrans[2], 0x201, 0x201);
    ZakoAI_Type56_SatelliteRemoveCollision_8013E27C(sat);
    ZakoAI_Type56_SatelliteStopLoopSE_8013DA84(sat);
}
