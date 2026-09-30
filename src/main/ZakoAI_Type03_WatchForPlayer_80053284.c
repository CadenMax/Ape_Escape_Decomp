#include "ctx.h"
#include "zako.h"

extern s8 D_800E78AB;

extern s32 Player_WithinXZ_80057114(s16, s16, s16);
extern s32 Zako_IsPlayerOutOfRange_8005656C(Zako *, s32, s32, s32, s32);
extern void Zako_MoveTowardPlayer_800555F8(Zako *, s32);
extern void Obj_PlaySE_80055424(Zako *, s32);
extern void Zako_SetVelY_8005327C(Zako *, s32);

// ZakoAI type 0x03 idle: player inside home area and within 'Search len' -> state 2, hop toward player (SE 0x61)
void ZakoAI_Type03_WatchForPlayer_80053284(Zako *arg0) {
    if (Player_WithinXZ_80057114(arg0->homeX, arg0->homeZ, arg0->areaRadius) != 0) {
        if (Zako_IsPlayerOutOfRange_8005656C(arg0, arg0->posX, arg0->posY, arg0->posZ, (D_800E78AB * 0x19) + 0x271) == 0) {
            arg0->state = 2;
            Zako_MoveTowardPlayer_800555F8(arg0, 1);
            Obj_PlaySE_80055424(arg0, 0x61);
            Zako_SetVelY_8005327C(arg0, -0x2A);
        }
    }
}
