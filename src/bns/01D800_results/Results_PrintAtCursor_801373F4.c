#include "ctx.h"
#include "textcursor.h"

extern TextCursor D_80139B70_textCursor;
extern void Text_SetPos_8008DE90(short a, short b);
extern void Text_Print_8008DEA8(int a);

void Results_PrintAtCursor_801373F4(int str) {
    Text_SetPos_8008DE90(D_80139B70_textCursor.x, D_80139B70_textCursor.y);
    Text_Print_8008DEA8(str);
}
