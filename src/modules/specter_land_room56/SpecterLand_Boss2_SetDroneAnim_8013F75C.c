#include "ctx.h"
#include "specterboss2.h"

void SpecterLand_Boss2_SetDroneAnim_8013F75C(Boss2Drone *obj, s32 idx) {
    if (obj->animIdx != idx) {
        obj->animIdx = idx;
        obj->animFrame = obj->anims[idx].start;
    }
}
