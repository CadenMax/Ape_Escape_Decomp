#include "ctx.h"
#include "player.h"

typedef struct UnkStruct8005CB3C {
    u8 unk0[0x24];
} UnkStruct8005CB3C;

extern UnkStruct8005CB3C D_800AFCFC_kakeruMenuItems[18];
extern KakeruParams D_800EC0D0_kakeruParams;

extern void DebugMenu_BindValue_8007D240(void *, void *, s32);
extern void DebugMenu_SetCallback_8007D2FC(void *, void *);
extern void DebugMenu_SetupSound_8005CA54(void);
extern void Kakeru_DefaultParams_8005CAA4(void);

void DebugMenu_SetupKakeru_8005CB3C(void) {
    u32 i;
    UnkStruct8005CB3C *p;
    u32 *q;

    i = 0;
    q = (u32 *)&D_800EC0D0_kakeruParams.vrsn;
    p = &D_800AFCFC_kakeruMenuItems[0];
    do {
        DebugMenu_BindValue_8007D240(p, q, 2);
        q++;
        i++;
        p++;
    } while (i < 18U);

    DebugMenu_SetCallback_8007D2FC(&D_800AFCFC_kakeruMenuItems[0], &Kakeru_DefaultParams_8005CAA4);
    DebugMenu_SetupSound_8005CA54();
}
