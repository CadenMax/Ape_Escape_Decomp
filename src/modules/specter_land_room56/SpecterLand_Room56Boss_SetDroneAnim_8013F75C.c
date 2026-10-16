#include "ctx.h"
#include "room56boss.h"

void SpecterLand_Room56Boss_SetDroneAnim_8013F75C(Room56BossDrone *obj, s32 idx) {
    if (obj->animIdx != idx) {
        obj->animIdx = idx;
        obj->animFrame = obj->anims[idx].start;
    }
}
