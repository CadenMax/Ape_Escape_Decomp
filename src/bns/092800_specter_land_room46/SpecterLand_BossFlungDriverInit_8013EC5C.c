#include "ctx.h"
#include "amuseb1boss.h"

extern B1BossFlungDriver D_801421C0_flungDriver;
extern void SpecterLand_BindModel_8013D440(s32, void*, void*);

void SpecterLand_BossFlungDriverInit_8013EC5C(void) {
    SpecterLand_BindModel_8013D440(3, &D_801421C0_flungDriver, &D_801421C0_flungDriver.anims);
    D_801421C0_flungDriver.timer = 0;
}
