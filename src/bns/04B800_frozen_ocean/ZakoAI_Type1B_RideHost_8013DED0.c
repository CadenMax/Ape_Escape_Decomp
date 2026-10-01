#include "ctx.h"
#include "zakoshots.h"
#include "zako.h"

extern ZakoType07Collider D_80140B80_type07BackCollider;

void ZakoAI_Type1B_RideHost_8013DED0(Zako *z) {
    z->posX = D_80140B80_type07BackCollider.x;
    z->posY = D_80140B80_type07BackCollider.y - 0x32;
    z->posZ = D_80140B80_type07BackCollider.z;
}
