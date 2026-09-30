#include "ctx.h"
#include "zako.h"

extern void Player_WithinXZ_80057114(s16 a, s16 b, s16 c);

void ZakoAI_Type38_PlayerNearHome_8013E9C8(Zako *arg0) {
    Player_WithinXZ_80057114(arg0->homeX, arg0->homeZ, arg0->areaRadius);
}
