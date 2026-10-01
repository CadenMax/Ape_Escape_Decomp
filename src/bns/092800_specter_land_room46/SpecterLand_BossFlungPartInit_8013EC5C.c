#include "ctx.h"
#include "amuseb1boss.h"

extern B1BossFlung D_801421C0_flungPart;
extern void SpecterLand_BindModel_8013D440(s32, void*, void*);

void SpecterLand_BossFlungPartInit_8013EC5C(void) {
    SpecterLand_BindModel_8013D440(3, &D_801421C0_flungPart, &D_801421C0_flungPart.anims);
    D_801421C0_flungPart.timer = 0;
}
