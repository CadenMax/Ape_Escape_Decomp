#include "ctx.h"
#include "zako.h"

extern void Player_WithinXZ_80057114(s16 a, s16 b, s16 c);

void ZakoAI_Type38_PlayerNearHome_8013E9C8(Zako *z) {
    Player_WithinXZ_80057114(z->homeX, z->homeZ, z->areaRadius);
}
