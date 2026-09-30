#include "ctx.h"
#include "monkey.h"

typedef struct {
    u8 unk0[0x24];
} UnkAED6C;

extern UnkAED6C D_800AED6C[];
extern Monkey D_800E55C0_monkeys[];
extern void *D_800B4E04_radarTarget;
extern u8 *D_800B4DB0_monParams;

extern void DebugMenu_BindValue_8007D240(void *, void *, s32);
extern void DebugMenu_SetRange_8007D2F0(void *, s32, s32);
extern void DebugMenu_SetCallback_8007D2FC(void *, void *);
extern void DebugMenu_SetStep_8007D304(void *, s32);
extern int DebugMenu_MonParamsChanged_80043378(void);

void DebugMenu_SetupMonParams_80043110(s32 arg0) {
    UnkAED6C *p;
    Monkey *e;
    s32 i;
    void *fn;

    e = &D_800E55C0_monkeys[arg0];
    p = D_800AED6C;
    fn = (void *)DebugMenu_MonParamsChanged_80043378;

    DebugMenu_BindValue_8007D240(p, D_800B4E04_radarTarget, 0);
    DebugMenu_SetRange_8007D2F0(p, 0, 7);
    DebugMenu_SetCallback_8007D2FC(p++, fn);
    p++;
    for (i = 0; i < 8; p++, i++) {
        DebugMenu_BindValue_8007D240(p, &((s16 *)(D_800B4DB0_monParams + e->id * 0x88))[i + 6], 1);
        DebugMenu_SetStep_8007D304(p, 0xA);
    }
    p++;
    DebugMenu_BindValue_8007D240(p++, D_800B4DB0_monParams + e->id * 0x88 + 2, 1);
    DebugMenu_BindValue_8007D240(p++, D_800B4DB0_monParams + e->id * 0x88 + 4, 1);
    DebugMenu_BindValue_8007D240(p++, D_800B4DB0_monParams + e->id * 0x88 + 0x1E, 0);
    DebugMenu_BindValue_8007D240(p++, D_800B4DB0_monParams + e->id * 0x88 + 0x26, 0);
    DebugMenu_BindValue_8007D240(p++, D_800B4DB0_monParams + e->id * 0x88 + 0x2E, 0);
    DebugMenu_BindValue_8007D240(p++, D_800B4DB0_monParams + e->id * 0x88 + 0x3E, 0);
    DebugMenu_BindValue_8007D240(p++, D_800B4DB0_monParams + e->id * 0x88 + 0x36, 0);
    DebugMenu_BindValue_8007D240(p++, D_800B4DB0_monParams + e->id * 0x88 + 0x56, 0);
}
