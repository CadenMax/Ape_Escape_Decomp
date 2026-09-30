#include "ctx.h"
#include "zako.h"

typedef struct Point8 {
    u16 x;
    u16 y;
    u16 z;
    u16 w;
} Point8;

extern u8 ZakoAI_Type6C_PickPathPoint_8013E494(void);
extern void func_80030200(u16 *a, u16 *b);
extern void Obj_TurnToward_8005687C(Zako *a, s16 b, s16 c, s32 d, s32 e);

void ZakoAI_Type6C_SetPathTarget_8013E670(Zako *arg0, s32 arg1) {
    u8 temp_v0;
    u16 *temp_a0;
    Point8 *temp_a1;

    temp_v0 = ZakoAI_Type6C_PickPathPoint_8013E494();
    arg0->pathIdx = temp_v0;
    temp_a1 = (Point8 *)arg0->path + (temp_v0 & 0xFF);
    arg0->velX = temp_a1->x - arg0->posX;
    temp_a0 = (u16 *)&arg0->velX;
    arg0->velY = temp_a1->y - arg0->homeY;
    arg0->velZ = temp_a1->z - arg0->posZ;
    func_80030200(temp_a0, temp_a0);
    if (arg1 != 0) {
        Obj_TurnToward_8005687C(arg0, -arg0->velX, -arg0->velZ, 0, arg0->turnSpeed);
    } else {
        Obj_TurnToward_8005687C(arg0, arg0->velX, arg0->velZ, 0, arg0->turnSpeed);
    }
}
