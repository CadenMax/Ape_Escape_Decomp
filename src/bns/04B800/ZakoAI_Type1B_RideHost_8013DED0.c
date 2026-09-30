#include "ctx.h"
#include "zako.h"

typedef struct {
    s32 x;
    s32 y;
    s32 z;
} Vec3s32;

extern Vec3s32 D_80140B80_type07BackCollider;

void ZakoAI_Type1B_RideHost_8013DED0(Zako *z) {
    z->posX = D_80140B80_type07BackCollider.x;
    z->posY = D_80140B80_type07BackCollider.y - 0x32;
    z->posZ = D_80140B80_type07BackCollider.z;
}
