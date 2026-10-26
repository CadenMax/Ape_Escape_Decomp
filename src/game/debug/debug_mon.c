// debug_mon.c: the debug menu's monkey pages: the monkey count rows and a monkey's parameters (sight,
// speeds, attack counts) with the callback that refreshes them, 0x80043080-0x80043398,
// DebugMenu_SetupMonCount .. DebugMenu_MonParamsChanged in address order. One of the developers' original
// files, recovered from the link layout: nop padding closes its text on both sides (3 words after
// Monkeys_Update, 2 before Room_SetAreaBoxes at 0x800433A0), and its data (D_800AED00_monCountMenuItems,
// D_800AED6C_monParamMenuItems) starts on a 16-byte boundary (build/tu-map/main.tsv).
#include "ctx.h"
#include "monkey.h"
#include "debug.h"

// The debug menu's main window D_800B00EC_debugMenuMain as these setups fill it.
typedef struct DebugMenuMain {
    u8 unk00[0x2C];
    void *monCountItems;                // "MON xN" row value: its sub-window item array
    u8 unk30[0x20];
    void *monParamItems;                // "MON PRM" row value: its sub-window item array
} DebugMenuMain;

// A debug menu item (0x24 bytes).
typedef struct {
    u8 unk0[0x24];
} DebugMenuItem;

extern DebugMenuMain D_800B00EC_debugMenuMain;
extern DebugMenuItem D_800AED00_monCountMenuItems[];
extern u8 D_800AEC46_aliveMonkeys[];
extern u8 D_800F459C_totalMonkeys[];
extern DebugMenuItem D_800AED6C_monParamMenuItems[];
extern Monkey D_800E55C0_monkeys[];
extern void *D_800B4E04_radarTarget;
extern MonParams *D_800B4DB0_monParams;

int DebugMenu_MonParamsChanged_80043378(s32 v);

void DebugMenu_SetupMonCount_80043080(void) {
    DebugMenuMain *p;

    p = &D_800B00EC_debugMenuMain;
    p->monCountItems = D_800AED00_monCountMenuItems;
    p->monParamItems = D_800AED6C_monParamMenuItems;
    DebugMenu_BindValue_8007D240((struct Item *)D_800AED00_monCountMenuItems, D_800F459C_totalMonkeys, 1);
    p = (DebugMenuMain *)&D_800AED00_monCountMenuItems[1]; // the second count row, through the same pointer
    DebugMenu_SetRange_8007D2F0((struct Item *)D_800AED00_monCountMenuItems, 0, 8);
    DebugMenu_BindValue_8007D240((struct Item *)p, D_800AEC46_aliveMonkeys, 1);
    DebugMenu_SetRange_8007D2F0((struct Item *)p, 0, 4);
}

void DebugMenu_SetupMonParams_80043110(s32 idx) {
    DebugMenuItem *item;
    Monkey *m;
    s32 i;
    void *fn;

    m = &D_800E55C0_monkeys[idx];
    item = D_800AED6C_monParamMenuItems;
    fn = DebugMenu_MonParamsChanged_80043378;

    DebugMenu_BindValue_8007D240((struct Item *)item, D_800B4E04_radarTarget, 0);
    DebugMenu_SetRange_8007D2F0((struct Item *)item, 0, 7);
    DebugMenu_SetCallback_8007D2FC((struct Item *)(item++), fn);
    item++;
    for (i = 0; i < 8; item++, i++) {
        DebugMenu_BindValue_8007D240((struct Item *)item, &D_800B4DB0_monParams[m->id].sight[i], 1);
        DebugMenu_SetStep_8007D304((struct Item *)item, 0xA);
    }

    item++;
    DebugMenu_BindValue_8007D240((struct Item *)(item++), &D_800B4DB0_monParams[m->id].speed1, 1);
    DebugMenu_BindValue_8007D240((struct Item *)(item++), &D_800B4DB0_monParams[m->id].speed2, 1);
    DebugMenu_BindValue_8007D240((struct Item *)(item++), &D_800B4DB0_monParams[m->id].attacks[0].count, 0);
    DebugMenu_BindValue_8007D240((struct Item *)(item++), &D_800B4DB0_monParams[m->id].attacks[1].count, 0);
    DebugMenu_BindValue_8007D240((struct Item *)(item++), &D_800B4DB0_monParams[m->id].attacks[2].count, 0);
    DebugMenu_BindValue_8007D240((struct Item *)(item++), &D_800B4DB0_monParams[m->id].attacks[4].count, 0);
    DebugMenu_BindValue_8007D240((struct Item *)(item++), &D_800B4DB0_monParams[m->id].attacks[3].count, 0);
    DebugMenu_BindValue_8007D240((struct Item *)(item++), &D_800B4DB0_monParams[m->id].attacks[7].count, 0);
}

// DebugMenu_MonParamsChanged_80043378 - verified byte-identical
// Menu callback: DebugMenu_Run calls cb(v) with the new value, which goes on as SetupMonParams' idx.
int DebugMenu_MonParamsChanged_80043378(s32 v)
{
    DebugMenu_SetupMonParams_80043110(v);
    return 1;
}
