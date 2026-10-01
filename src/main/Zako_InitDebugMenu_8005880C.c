#include "ctx.h"

typedef struct UnkAF670 {
    u8 unk0[0x24];
} UnkAF670;

extern UnkAF670 D_800AF670_zakoMenuItems[];
extern UnkAF670 *D_800B0184_debugMenuZakoValue;
extern u8 D_800E78A4_zakoMask[];

extern void DebugMenu_BindToggle_8007D29C(void *, void *, s32);
extern void DebugMenu_BindValue_8007D240(void *, void *, s32);
extern void DebugMenu_SetCallback_8007D2FC(void *, void *);
extern void Zako_DebugSetLife_800587BC(void);

void Zako_InitDebugMenu_8005880C(void) {
    UnkAF670 *p;
    u8 *t;

    p = D_800AF670_zakoMenuItems;
    t = D_800E78A4_zakoMask;
    D_800B0184_debugMenuZakoValue = p;
    DebugMenu_BindToggle_8007D29C(p++, &t[0], 0);
    DebugMenu_BindValue_8007D240(p++, &t[1], 0);
    p++;
    DebugMenu_BindValue_8007D240(p++, &t[2], 0);
    DebugMenu_BindValue_8007D240(p++, &t[3], 0);
    DebugMenu_BindValue_8007D240(p++, &t[7], 0);
    DebugMenu_BindValue_8007D240(p++, &t[13], 0);
    DebugMenu_BindValue_8007D240(p, &t[4], 0);
    DebugMenu_SetCallback_8007D2FC(p++, Zako_DebugSetLife_800587BC);
    DebugMenu_BindValue_8007D240(p++, &t[10], 0);
    DebugMenu_BindValue_8007D240(p++, &t[12], 3);
    DebugMenu_BindValue_8007D240(p++, &t[11], 0);
    p++;
    DebugMenu_BindValue_8007D240(p++, &t[5], 0);
    DebugMenu_BindValue_8007D240(p++, &t[6], 0);
    DebugMenu_BindValue_8007D240(p++, &t[8], 0);
    DebugMenu_BindValue_8007D240(p, &t[9], 0);
}
