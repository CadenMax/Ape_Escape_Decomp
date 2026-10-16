#include "ctx.h"
#include "cd.h"

extern CdManager D_800E3950_cd;
extern void Cd_Manage_800125B8(void);
extern void VSync(s32);

void Cd_Sync_8001256C(void) {
    while (D_800E3950_cd.state != 0) {
        Cd_Manage_800125B8();
        VSync(2);
    }
}
