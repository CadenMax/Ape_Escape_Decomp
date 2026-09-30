#include "ctx.h"
#include "zako.h"

extern s32 Player_WithinXZ_80057114(s16, s16, s16);
extern void Zako_TurnToPlayer_8005698C(Zako *);
extern void Obj_TurnToward_8005687C(Zako *, s16, s16, s32, s32);

void ZakoAI_Type02_FacePlayerOrHome_80141504(Zako *arg0) {
    if (Player_WithinXZ_80057114(arg0->homeX, arg0->homeZ, arg0->areaRadius) != 0) {
        Zako_TurnToPlayer_8005698C(arg0);
        return;
    }
    Obj_TurnToward_8005687C(arg0, (s16) ((u16) arg0->homeX - arg0->posX), (s16) ((u16) arg0->homeZ - arg0->posZ), 0, (s32) arg0->turnSpeed);
}
