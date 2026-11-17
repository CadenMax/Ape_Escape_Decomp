// debug_mon.c: the debug menu's monkey pages: the monkey count rows and a monkey's parameters (sight,
// speeds, attack counts) with the callback that refreshes them, 0x80043080-0x80043398,
// DebugMenu_SetupMonCount .. DebugMenu_MonParamsChanged in address order. One of the developers' original
// files, recovered from the link layout: nop padding closes its text on both sides (3 words after
// Monkeys_Update, 2 before Room_SetAreaBoxes at 0x800433A0), and its data (D_800AED00_monCountMenuItems,
// D_800AED6C_monParamMenuItems) starts on a 16-byte boundary (build/tu-map/main.tsv).
// These are declared below as this file's shipped code needs them, not from their headers.
#define DECLARES_D_800AEC46_aliveMonkeys
#define DECLARES_D_800B4E04_radarTarget
#define DECLARES_D_800B00EC_debugMenuMain
#include "ctx.h"
#include "monkey.h"
#include "debug.h"

// Declared as `u8 D_800AEC46_aliveMonkeys[]` (monkey.h declares `s16 D_800AEC46_aliveMonkeys`): the shipped code in
// this file needs it.
extern u8 D_800AEC46_aliveMonkeys[];

// Declared as `void *D_800B4E04_radarTarget` (camera.h declares `void *D_800B4E04_radarTarget`): the shipped code in
// this file needs it.
extern void *D_800B4E04_radarTarget;

// The debug menu's main window D_800B00EC_debugMenuMain as these setups fill it.
typedef struct DebugMenuMain {
    u8 unk00[0x2C];
    void *monCountItems;                // "MON xN" row value: its sub-window item array
    u8 unk30[0x20];
    void *monParamItems;                // "MON PRM" row value: its sub-window item array
} DebugMenuMain;

int DebugMenu_MonParamsChanged_80043378(s32 v);

// Data only this file uses. A definition here is placed at its original address; what is still extern
// lives in the image's disassembly.
extern u8 D_800F459C_totalMonkeys[];

// Data other files use too (declared in their headers), defined in the file that owns it.
DebugMenuItem D_800AED00_monCountMenuItems[3] = {
    { DEBUG_ITEM_VALUE, 0, (u8 *)"total monkeys :", 0, 0, 0, 0, 0, 0, 0 },
    { DEBUG_ITEM_VALUE, 0, (u8 *)"alive monkeys :", 0, 0, 0, 0, 0, 0, 0 }, { 0 },
};
DebugMenuItem D_800AED6C_monParamMenuItems[20] = {
    { DEBUG_ITEM_VALUE, 0, (u8 *)"Param ID:", 0, 0, 0, 0, 0, 0, 0 },
    { DEBUG_ITEM_LABEL, 0, (u8 *)"~~~~~~~~~", 0, 0, 0, 0, 0, 0, 0 },
    { DEBUG_ITEM_VALUE, 0, (u8 *)"TO-MEI  :", 0, 0, 0, 0, 0, 0, 0 },
    { DEBUG_ITEM_VALUE, 0, (u8 *)"RUN     :", 0, 0, 0, 0, 0, 0, 0 },
    { DEBUG_ITEM_VALUE, 0, (u8 *)"WALK    :", 0, 0, 0, 0, 0, 0, 0 },
    { DEBUG_ITEM_VALUE, 0, (u8 *)"SEISHI  :", 0, 0, 0, 0, 0, 0, 0 },
    { DEBUG_ITEM_VALUE, 0, (u8 *)"HAI+FURI:", 0, 0, 0, 0, 0, 0, 0 },
    { DEBUG_ITEM_VALUE, 0, (u8 *)"HAI     :", 0, 0, 0, 0, 0, 0, 0 },
    { DEBUG_ITEM_VALUE, 0, (u8 *)"FUSE    :", 0, 0, 0, 0, 0, 0, 0 },
    { DEBUG_ITEM_VALUE, 0, (u8 *)"MARU    :", 0, 0, 0, 0, 0, 0, 0 },
    { DEBUG_ITEM_LABEL, 0, (u8 *)"~~~~~~~~~", 0, 0, 0, 0, 0, 0, 0 },
    { DEBUG_ITEM_VALUE, 0, (u8 *)"Speed1  :", 0, 0, 0, 0, 0, 0, 0 },
    { DEBUG_ITEM_VALUE, 0, (u8 *)"Speed2  :", 0, 0, 0, 0, 0, 0, 0 },
    { DEBUG_ITEM_VALUE, 0, (u8 *)"Mgun    :", 0, 0, 0, 0, 0, 0, 0 },
    { DEBUG_ITEM_VALUE, 0, (u8 *)"Missile :", 0, 0, 0, 0, 0, 0, 0 },
    { DEBUG_ITEM_VALUE, 0, (u8 *)"Banana  :", 0, 0, 0, 0, 0, 0, 0 },
    { DEBUG_ITEM_VALUE, 0, (u8 *)"Stone   :", 0, 0, 0, 0, 0, 0, 0 },
    { DEBUG_ITEM_VALUE, 0, (u8 *)"Coconut :", 0, 0, 0, 0, 0, 0, 0 },
    { DEBUG_ITEM_VALUE, 0, (u8 *)"Scratch :", 0, 0, 0, 0, 0, 0, 0 }, { 0 },
};

// Declared as `DebugMenuMain D_800B00EC_debugMenuMain` (debug.h declares `DebugMenuItem D_800B00EC_debugMenuMain[10]`): the shipped
// code in this file needs it.
extern DebugMenuMain D_800B00EC_debugMenuMain;

void DebugMenu_SetupMonCount_80043080(void) {
    DebugMenuMain *p;

    p = &D_800B00EC_debugMenuMain;
    p->monCountItems = D_800AED00_monCountMenuItems;
    p->monParamItems = D_800AED6C_monParamMenuItems;
    DebugMenu_BindValue_8007D240((DebugMenuItem *)D_800AED00_monCountMenuItems, D_800F459C_totalMonkeys, DEBUG_VALUE_S16);
    p = (DebugMenuMain *)&D_800AED00_monCountMenuItems[1]; // the second count row, through the same pointer
    DebugMenu_SetRange_8007D2F0((DebugMenuItem *)D_800AED00_monCountMenuItems, 0, 8);
    DebugMenu_BindValue_8007D240((DebugMenuItem *)p, D_800AEC46_aliveMonkeys, DEBUG_VALUE_S16);
    DebugMenu_SetRange_8007D2F0((DebugMenuItem *)p, 0, 4);
}

void DebugMenu_SetupMonParams_80043110(s32 idx) {
    DebugMenuItem *item;
    Monkey *m;
    s32 i;
    void *fn;

    m = &D_800E55C0_monkeys[idx];
    item = D_800AED6C_monParamMenuItems;
    fn = DebugMenu_MonParamsChanged_80043378;

    DebugMenu_BindValue_8007D240((DebugMenuItem *)item, D_800B4E04_radarTarget, DEBUG_VALUE_S8);
    DebugMenu_SetRange_8007D2F0((DebugMenuItem *)item, 0, 7);
    DebugMenu_SetCallback_8007D2FC((DebugMenuItem *)(item++), fn);
    item++;
    for (i = 0; i < 8; item++, i++) {
        DebugMenu_BindValue_8007D240((DebugMenuItem *)item, &D_800B4DB0_monParams[m->id].sight[i], DEBUG_VALUE_S16);
        DebugMenu_SetStep_8007D304((DebugMenuItem *)item, 0xA);
    }

    item++;
    DebugMenu_BindValue_8007D240((DebugMenuItem *)(item++), &D_800B4DB0_monParams[m->id].speed1, DEBUG_VALUE_S16);
    DebugMenu_BindValue_8007D240((DebugMenuItem *)(item++), &D_800B4DB0_monParams[m->id].speed2, DEBUG_VALUE_S16);
    DebugMenu_BindValue_8007D240((DebugMenuItem *)(item++), &D_800B4DB0_monParams[m->id].attacks[0].count, DEBUG_VALUE_S8);
    DebugMenu_BindValue_8007D240((DebugMenuItem *)(item++), &D_800B4DB0_monParams[m->id].attacks[1].count, DEBUG_VALUE_S8);
    DebugMenu_BindValue_8007D240((DebugMenuItem *)(item++), &D_800B4DB0_monParams[m->id].attacks[2].count, DEBUG_VALUE_S8);
    DebugMenu_BindValue_8007D240((DebugMenuItem *)(item++), &D_800B4DB0_monParams[m->id].attacks[4].count, DEBUG_VALUE_S8);
    DebugMenu_BindValue_8007D240((DebugMenuItem *)(item++), &D_800B4DB0_monParams[m->id].attacks[3].count, DEBUG_VALUE_S8);
    DebugMenu_BindValue_8007D240((DebugMenuItem *)(item++), &D_800B4DB0_monParams[m->id].attacks[7].count, DEBUG_VALUE_S8);
}

// Menu callback: DebugMenu_Run calls cb(v) with the new value, which goes on as SetupMonParams' idx.
int DebugMenu_MonParamsChanged_80043378(s32 v)
{
    DebugMenu_SetupMonParams_80043110(v);
    return 1;
}
