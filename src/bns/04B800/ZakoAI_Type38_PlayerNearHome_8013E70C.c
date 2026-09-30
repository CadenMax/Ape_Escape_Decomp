#include "ctx.h"
#include "zako.h"

extern void Player_WithinXZ_80057114(int, int, int);

void ZakoAI_Type38_PlayerNearHome_8013E70C(Zako *z) {
    Player_WithinXZ_80057114(z->homeX, z->homeZ, z->areaRadius);
}
