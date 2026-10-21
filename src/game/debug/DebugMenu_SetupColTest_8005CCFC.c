#include "ctx.h"

typedef struct UnkStruct8005CCFC {
    u8 unk0[0x24];
} UnkStruct8005CCFC;

extern void DebugMenu_BindValue_8007D240(void *, void *, s32);
extern UnkStruct8005CCFC D_800AFFF0_colTestMenuItems[6];
extern void *D_800B01CC_debugMenuColTestValue;
extern u8 D_800F46DC_colTest[];

void DebugMenu_SetupColTest_8005CCFC(void) {
    s32 i;

    D_800B01CC_debugMenuColTestValue = &D_800AFFF0_colTestMenuItems[0];

    for (i = 0; i < 6; i++) {
        DebugMenu_BindValue_8007D240(&D_800AFFF0_colTestMenuItems[i], &D_800F46DC_colTest[i], 3);
    }
}
