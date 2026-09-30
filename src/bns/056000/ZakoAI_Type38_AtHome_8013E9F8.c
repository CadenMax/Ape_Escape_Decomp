#include "ctx.h"
#include "zako.h"

s32 ZakoAI_Type38_AtHome_8013E9F8(Zako *arg0) {
    s32 temp_v0;
    s32 temp_v0_2;

    temp_v0 = arg0->homeX - arg0->posX;
    temp_v0_2 = arg0->homeZ - arg0->posZ;
    return ((temp_v0 * temp_v0) + (temp_v0_2 * temp_v0_2)) < 0x121;
}
