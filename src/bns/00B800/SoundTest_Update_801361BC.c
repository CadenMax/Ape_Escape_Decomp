#include "ctx.h"

extern s32 D_80136B4C_page;
extern s32 SoundTest_MainMenu_80136244(void);
extern void SoundTest_CommonTest_80136698(void);
extern void SoundTest_SightTest_8013684C(void);

/* Runs the current page: 0 main menu, 1 Common Test, 2 Sight Test. */
s32 SoundTest_Update_801361BC(void) {
    switch (D_80136B4C_page) {
    case 0:
        if (SoundTest_MainMenu_80136244() < 0) {
            return -1;
        }
        break;
    case 1:
        SoundTest_CommonTest_80136698();
        break;
    case 2:
        SoundTest_SightTest_8013684C();
        break;
    }
    return 0;
}
