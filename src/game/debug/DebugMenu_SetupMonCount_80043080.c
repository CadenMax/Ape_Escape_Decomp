#include "ctx.h"

typedef struct UnkStruct800B00EC {
    u8 unk00[0x2C];
    void *monCountItems;                // "MON xN" row value: its sub-window item array
    u8 unk30[0x20];
    void *monParamItems;                // "MON PRM" row value: its sub-window item array
} UnkStruct800B00EC;

extern UnkStruct800B00EC D_800B00EC_debugMenuMain;
extern u8 D_800AED00_monCountMenuItems[];
extern u8 D_800AED6C_monParamMenuItems[];
extern u8 D_800AEC46_aliveMonkeys[];
extern u8 D_800F459C_totalMonkeys[];

extern void DebugMenu_BindValue_8007D240(void *, void *, s32);
extern void DebugMenu_SetRange_8007D2F0(void *, s32, s32);

void DebugMenu_SetupMonCount_80043080(void) {
    UnkStruct800B00EC *p;

    p = &D_800B00EC_debugMenuMain;
    p->monCountItems = D_800AED00_monCountMenuItems;
    p->monParamItems = D_800AED6C_monParamMenuItems;
    DebugMenu_BindValue_8007D240(D_800AED00_monCountMenuItems, D_800F459C_totalMonkeys, 1);
    p = (UnkStruct800B00EC *)(D_800AED00_monCountMenuItems + 0x24);
    DebugMenu_SetRange_8007D2F0(D_800AED00_monCountMenuItems, 0, 8);
    DebugMenu_BindValue_8007D240(p, D_800AEC46_aliveMonkeys, 1);
    DebugMenu_SetRange_8007D2F0(p, 0, 4);
}
