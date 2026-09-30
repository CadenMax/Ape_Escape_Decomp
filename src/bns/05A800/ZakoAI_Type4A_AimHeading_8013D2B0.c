#include "ctx.h"
#include "player.h"
#include "zako.h"

extern Player D_800EC2A0_player;
extern s32 Player_WithinXZ_80057114(s32 x, s32 z, s32 y);
extern s32 Math_AngleXZ_80046360(s32 x, s32 z);

void ZakoAI_Type4A_AimHeading_8013D2B0(Zako *e) {
    if (Player_WithinXZ_80057114(e->homeX, e->homeZ, e->areaRadius - 0x32) != 0) {
        e->heading = (Math_AngleXZ_80046360(D_800EC2A0_player.posX - e->posX, D_800EC2A0_player.posZ - e->posZ) + 0x1000) % 0x1000;
    } else {
        e->heading = (Math_AngleXZ_80046360(e->homeX - e->posX, e->homeZ - e->posZ) + 0x1100) % 0x1000;
    }
}
