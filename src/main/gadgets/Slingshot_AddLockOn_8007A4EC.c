#include "ctx.h"
#include "gadget.h"

extern SlingLockOn D_800F5150_slingLockOns[3];
extern void Sound_PlaySE_800878D0(s32);

void Slingshot_AddLockOn_8007A4EC(s32 target) {
    s32 i;

    for (i = 2; i >= 0; i--) {
        if (D_800F5150_slingLockOns[i].target == target) {
            return;
        }
    }
    for (i = 0; i < 3; i++) {
        if (D_800F5150_slingLockOns[i].target == 0) {
            D_800F5150_slingLockOns[i].target = target;
            D_800F5150_slingLockOns[i].ring = 8;
            Sound_PlaySE_800878D0(0x18);
            return;
        }
    }
}
