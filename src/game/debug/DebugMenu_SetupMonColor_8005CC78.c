#include "ctx.h"

typedef struct UnkStruct8005CC78 {
    u8 unk0[0x24];
} UnkStruct8005CC78;

extern void DebugMenu_BindValue_8007D240(void *, void *, s32);
extern void DebugMenu_SetCallback_8007D2FC(void *, void (*)(void));
extern void DebugMenu_DrawColorSwatch_8005CBBC(void);
extern UnkStruct8005CC78 D_800AFC48_monColorItems[5];
extern void *D_800B0160_debugMenuMonColValue;
extern u8 D_800F46D8_monColor[];

void DebugMenu_SetupMonColor_8005CC78(void) {
    s32 i;

    D_800B0160_debugMenuMonColValue = &D_800AFC48_monColorItems[0];

    for (i = 0; i < 5; i++) {
        DebugMenu_BindValue_8007D240(&D_800AFC48_monColorItems[i], &D_800F46D8_monColor[i], 3);
        DebugMenu_SetCallback_8007D2FC(&D_800AFC48_monColorItems[i], DebugMenu_DrawColorSwatch_8005CBBC);
    }
}
