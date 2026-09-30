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
extern s16 D_80138388[];

extern s32 Save_LevelStatus_80096660(s32);
extern s16 MemCard_TotalMonkeyCount_80137424(void);
extern s16 Save_TotalMonkeysCaught_80096390(s32);
extern void MemCard_FormatNumber_80137C9C(s16, Color3 *);
extern ColorPair *MemCard_GetMonkeyBookText_8013FC50(void);
extern void MemCard_StartCheck_80137DC0(s32);
extern void MemCard_ThreadStart_80141A40();

s32 MemCard_MenuInit_8013730C(void) {
    Color3 sp10;
    Color3 sp18;
    s32 flag;
    s16 id;
    ColorPair *ptr;

    flag = Save_LevelStatus_80096660(0x18) > 0;
    id = MemCard_TotalMonkeyCount_80137424();
    MemCard_FormatNumber_80137C9C(Save_TotalMonkeysCaught_80096390(0), &sp10);
    if (flag != 0) {
        MemCard_FormatNumber_80137C9C(id, &sp18);
    } else {
        u8 c = 0x7F;
        sp18.r = c;
        sp18.g = c;
        sp18.b = 0;
    }
    ptr = MemCard_GetMonkeyBookText_8013FC50();
    ptr->a.r = sp10.r;
    ptr->a.g = sp10.g;
    ptr->a.b = sp10.b;
    ptr->b.r = sp18.r;
    ptr->b.g = sp18.g;
    ptr->b.b = sp18.b;
    ptr->b.pad = 0;
    D_8013AF7A_actionCursor = 1;
    D_8013AFA0_carouselAngle = -0x200;
    D_8013AF8E_fadeState = 0;
    D_8013AF90_fadeLevel = 0x1E;
    D_8013AF94_pocketEnabled = 0;
    MemCard_StartCheck_80137DC0(1);
    MemCard_ThreadStart_80141A40(D_80138388);
    return 0;
}
