#include "ctx.h"
#include "textcursor.h"

extern TextCursor D_80138CE0_textCursor;

extern void Text_SetPos_8008DE90(s16 arg0, s16 arg1);
extern void Text_Print_8008DEA8(s32 arg0);

void NewGadget_PrintBold_80137330(s32 str) {
    Text_SetPos_8008DE90(D_80138CE0_textCursor.x, D_80138CE0_textCursor.y);
    Text_Print_8008DEA8(str);
    Text_SetPos_8008DE90((s16) (D_80138CE0_textCursor.x + 1), D_80138CE0_textCursor.y);
    Text_Print_8008DEA8(str);
}
