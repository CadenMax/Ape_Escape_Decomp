#include "ctx.h"
#include "zako.h"

extern s8 D_800E78AB_zakoSearchLen;

extern s32 Player_WithinXZ_80057114(s16, s16, s16);
extern s32 Zako_IsPlayerOutOfRange_8005656C(Zako *, s32, s32, s32, s32);
extern void Zako_MoveTowardPlayer_800555F8(Zako *, s32);
extern void Obj_PlaySE_80055424(Zako *, s32);
extern void Zako_SetVelY_8005327C(Zako *, s32);

// ZakoAI types 0x03/0x0E/0x49 idle: player inside home area and within 'Search len' -> state 2, hop toward player (SE 0x61)
void ZakoAI_Type03_0E_49_WatchForPlayer_80053284(Zako *z) {
    if (Player_WithinXZ_80057114(z->homeX, z->homeZ, z->areaRadius) != 0) {
        if (Zako_IsPlayerOutOfRange_8005656C(z, z->posX, z->posY, z->posZ, (D_800E78AB_zakoSearchLen * 0x19) + 0x271) == 0) {
            z->state = 2;
            Zako_MoveTowardPlayer_800555F8(z, 1);
            Obj_PlaySE_80055424(z, 0x61);
            Zako_SetVelY_8005327C(z, -0x2A);
        }
    }
}
