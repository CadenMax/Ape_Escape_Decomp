#include "ctx.h"
#include "zako.h"

typedef struct {
    s32 x;
    s32 y;
    s32 z;
} Vec3s32;

extern Vec3s32 D_80140B80;

void ZakoAI_Type1B_RideHost_8013DED0(Zako *arg0) {
    arg0->posX = D_80140B80.x;
    arg0->posY = D_80140B80.y - 0x32;
    arg0->posZ = D_80140B80.z;
}
