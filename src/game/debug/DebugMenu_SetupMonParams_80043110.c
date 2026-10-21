#include "ctx.h"
#include "monkey.h"

typedef struct {
    u8 unk0[0x24];
} UnkAED6C;

extern UnkAED6C D_800AED6C_monParamMenuItems[];
extern Monkey D_800E55C0_monkeys[];
extern void *D_800B4E04_radarTarget;
extern MonParams *D_800B4DB0_monParams;

extern void DebugMenu_BindValue_8007D240(void *, void *, s32);
extern void DebugMenu_SetRange_8007D2F0(void *, s32, s32);
extern void DebugMenu_SetCallback_8007D2FC(void *, void *);
extern void DebugMenu_SetStep_8007D304(void *, s32);
extern int DebugMenu_MonParamsChanged_80043378(void);

void DebugMenu_SetupMonParams_80043110(s32 idx) {
    UnkAED6C *item;
    Monkey *m;
    s32 i;
    void *fn;

    m = &D_800E55C0_monkeys[idx];
    item = D_800AED6C_monParamMenuItems;
    fn = (void *)DebugMenu_MonParamsChanged_80043378;

    DebugMenu_BindValue_8007D240(item, D_800B4E04_radarTarget, 0);
    DebugMenu_SetRange_8007D2F0(item, 0, 7);
    DebugMenu_SetCallback_8007D2FC(item++, fn);
    item++;
    for (i = 0; i < 8; item++, i++) {
        DebugMenu_BindValue_8007D240(item, &D_800B4DB0_monParams[m->id].sight[i], 1);
        DebugMenu_SetStep_8007D304(item, 0xA);
    }

    item++;
    DebugMenu_BindValue_8007D240(item++, &D_800B4DB0_monParams[m->id].speed1, 1);
    DebugMenu_BindValue_8007D240(item++, &D_800B4DB0_monParams[m->id].speed2, 1);
    DebugMenu_BindValue_8007D240(item++, &D_800B4DB0_monParams[m->id].attacks[0].count, 0);
    DebugMenu_BindValue_8007D240(item++, &D_800B4DB0_monParams[m->id].attacks[1].count, 0);
    DebugMenu_BindValue_8007D240(item++, &D_800B4DB0_monParams[m->id].attacks[2].count, 0);
    DebugMenu_BindValue_8007D240(item++, &D_800B4DB0_monParams[m->id].attacks[4].count, 0);
    DebugMenu_BindValue_8007D240(item++, &D_800B4DB0_monParams[m->id].attacks[3].count, 0);
    DebugMenu_BindValue_8007D240(item++, &D_800B4DB0_monParams[m->id].attacks[7].count, 0);
}
