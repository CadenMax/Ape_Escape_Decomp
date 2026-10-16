#include "ctx.h"
extern u8 D_800AFFA8_soundMenuItems[];
extern u8 D_800B029C_soundTestId[];
extern void *D_800B01A8_debugMenuSoundValue;
extern void DebugMenu_BindValue_8007D240(void *, void *, s32);
extern void DebugMenu_SetCallback_8007D2FC(void *, void *);
extern void DebugMenu_SoundTestPlay_8005CA34(void);

void DebugMenu_SetupSound_8005CA54(void) {
    void *p;
    void *q;

    q = D_800AFFA8_soundMenuItems;
    p = q;
    D_800B01A8_debugMenuSoundValue = q;
    DebugMenu_BindValue_8007D240(q, D_800B029C_soundTestId, 1);
    q = 0;
    DebugMenu_SetCallback_8007D2FC(p, DebugMenu_SoundTestPlay_8005CA34);
}
