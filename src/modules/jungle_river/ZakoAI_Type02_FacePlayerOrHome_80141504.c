#include "ctx.h"
#include "zako.h"

extern s32 Player_WithinXZ_80057114(s16, s16, s16);
extern void Zako_TurnToPlayer_8005698C(Zako *);
extern void Obj_TurnToward_8005687C(Zako *, s16, s16, s32, s32);

void ZakoAI_Type02_FacePlayerOrHome_80141504(Zako *z) {
    if (Player_WithinXZ_80057114(z->homeX, z->homeZ, z->areaRadius) != 0) {
        Zako_TurnToPlayer_8005698C(z);
        return;
    }

    Obj_TurnToward_8005687C(z, (s16) ((u16) z->homeX - z->posX), (s16) ((u16) z->homeZ - z->posZ), 0, (s32) z->turnSpeed);
}
