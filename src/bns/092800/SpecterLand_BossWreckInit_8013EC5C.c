#include "ctx.h"
#include "amuseb1boss.h"

extern B1BossWreck D_801421C0_wreck;
extern void SpecterLand_BindModel_8013D440(s32, void*, void*);

void SpecterLand_BossWreckInit_8013EC5C(void) {
    SpecterLand_BindModel_8013D440(3, &D_801421C0_wreck, &D_801421C0_wreck.anims);
    D_801421C0_wreck.timer = 0;
}
