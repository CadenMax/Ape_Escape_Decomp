#include "ctx.h"
#include "zako.h"

extern void Player_WithinXZ_80057114(int, int, int);

// declared void, but Player_WithinXZ's v0 passes through and Hop / SnapHome test it
void ZakoAI_Type38_PlayerNearHome_8013E70C(Zako *z) {
    Player_WithinXZ_80057114(z->homeX, z->homeZ, z->areaRadius);
}
