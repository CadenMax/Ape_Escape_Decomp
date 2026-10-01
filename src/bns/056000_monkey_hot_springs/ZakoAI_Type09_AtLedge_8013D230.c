#include "ctx.h"
#include "zako.h"

extern int func_8002FC40(int);
extern int func_8002FB70(int);
extern short Zako_GetGroundY_80056C78(Zako *, short, short, short);
extern int abs(int);

int ZakoAI_Type09_AtLedge_8013D230(Zako *actor)
{
    int x = (func_8002FC40(actor->orbitAngle) * 200) >> 12;
    int z = (func_8002FB70(actor->orbitAngle) * 200) >> 12;
    short height = Zako_GetGroundY_80056C78(actor, actor->velX + x, 0, actor->velZ + z);
    if (abs(actor->homeY - height) > 200) {
        actor->velX = 0;
        actor->velZ = 0;
        return 1;
    }
    return 0;
}
