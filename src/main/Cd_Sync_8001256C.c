#include "ctx.h"

extern s32 D_800E3950_cd;
extern void Cd_Manage_800125B8(void);
extern void func_8002E540(s32);

void Cd_Sync_8001256C(void) {
    while (D_800E3950_cd != 0) {
        Cd_Manage_800125B8();
        func_8002E540(2);
    }
}
