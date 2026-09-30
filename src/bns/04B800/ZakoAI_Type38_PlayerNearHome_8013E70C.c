#include "ctx.h"
#include "zako.h"

extern void Player_WithinXZ_80057114(int, int, int);

void ZakoAI_Type38_PlayerNearHome_8013E70C(Zako *arg0) {
    Player_WithinXZ_80057114(arg0->homeX, arg0->homeZ, arg0->areaRadius);
}
