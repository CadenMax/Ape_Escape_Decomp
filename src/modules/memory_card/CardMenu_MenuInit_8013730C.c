#include "ctx.h"

typedef struct Color3 {
    u8 r;
    u8 g;
    u8 b;
    u8 pad;
} Color3;

typedef struct ColorPair {
    Color3 a;
    Color3 b;
} ColorPair;

extern s16 D_8013AF7A_actionCursor;
extern s16 D_8013AF8E_fadeState;
extern s16 D_8013AF90_fadeLevel;
extern s16 D_8013AF94_pocketEnabled;
extern s32 D_8013AFA0_carouselAngle;
extern s16 CardMenu_MenuPollThread_80138388[];

extern s32 Save_StageStatus_80096660(s32);
extern s16 CardMenu_TotalMonkeyCount_80137424(void);
extern s16 Save_TotalMonkeysCaught_80096390(s32);
extern void CardMenu_FormatNumber_80137C9C(s16, Color3 *);
extern ColorPair *CardMenu_GetMonkeyBookText_8013FC50(void);
extern void CardMenu_StartCheck_80137DC0(s32);
extern void CardMenu_ThreadStart_80141A40();

s32 CardMenu_MenuInit_8013730C(void) {
    Color3 caughtText;
    Color3 totalText;
    s32 flag;
    s16 id;
    ColorPair *ptr;

    flag = Save_StageStatus_80096660(0x18) > 0;
    id = CardMenu_TotalMonkeyCount_80137424();
    CardMenu_FormatNumber_80137C9C(Save_TotalMonkeysCaught_80096390(0), &caughtText);

    if (flag != 0) {
        CardMenu_FormatNumber_80137C9C(id, &totalText);
    } else {
        u8 c = 0x7F;
        totalText.r = c;
        totalText.g = c;
        totalText.b = 0;
    }

    ptr = CardMenu_GetMonkeyBookText_8013FC50();
    ptr->a.r = caughtText.r;
    ptr->a.g = caughtText.g;
    ptr->a.b = caughtText.b;
    ptr->b.r = totalText.r;
    ptr->b.g = totalText.g;
    ptr->b.b = totalText.b;
    ptr->b.pad = 0;
    D_8013AF7A_actionCursor = 1;
    D_8013AFA0_carouselAngle = -0x200;
    D_8013AF8E_fadeState = 0;
    D_8013AF90_fadeLevel = 0x1E;
    D_8013AF94_pocketEnabled = 0;
    CardMenu_StartCheck_80137DC0(1);
    CardMenu_ThreadStart_80141A40(CardMenu_MenuPollThread_80138388);
    return 0;
}
