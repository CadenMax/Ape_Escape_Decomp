#include "ctx.h"
#include "zako.h"

typedef struct Point8 {
    u16 x;
    u16 y;
    u16 z;
    u16 w;
} Point8;

extern u8 ZakoAI_Type6C_PickPathPoint_8013E494(void);
extern void VectorNormalSS(u16 *a, u16 *b);
extern void Obj_TurnToward_8005687C(Zako *a, s16 b, s16 c, s32 d, s32 e);

void ZakoAI_Type6C_SetPathTarget_8013E670(Zako *z, s32 arg1) {
    u8 idx;
    u16 *vel;
    Point8 *pt;

    idx = ZakoAI_Type6C_PickPathPoint_8013E494();
    z->pathIdx = idx;
    pt = (Point8 *)z->path + (idx & 0xFF);
    z->velX = pt->x - z->posX;
    vel = (u16 *)&z->velX;
    z->velY = pt->y - z->homeY;
    z->velZ = pt->z - z->posZ;
    VectorNormalSS(vel, vel);

    if (arg1 != 0) {
        Obj_TurnToward_8005687C(z, -z->velX, -z->velZ, 0, z->turnSpeed);
    } else {
        Obj_TurnToward_8005687C(z, z->velX, z->velZ, 0, z->turnSpeed);
    }
}
