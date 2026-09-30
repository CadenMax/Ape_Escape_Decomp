#include "ctx.h"

typedef struct {
    s32 unk0;
    s16 unk4;
    s16 unk6;
} Struct800F5150;

extern Struct800F5150 D_800F5150_slingLockOns[3];
extern void Sound_PlaySE_800878D0(s32);

void Slingshot_AddLockOn_8007A4EC(s32 target) {
    s32 i;

    for (i = 2; i >= 0; i--) {
        if (D_800F5150_slingLockOns[i].unk0 == target) {
            return;
        }
    }
    for (i = 0; i < 3; i++) {
        if (D_800F5150_slingLockOns[i].unk0 == 0) {
            D_800F5150_slingLockOns[i].unk0 = target;
            D_800F5150_slingLockOns[i].unk4 = 8;
            Sound_PlaySE_800878D0(0x18);
            return;
        }
    }
}
