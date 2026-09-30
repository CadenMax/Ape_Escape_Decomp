#include "ctx.h"

extern short D_80139B70_textCursor[2];
extern void Text_SetPos_8008DE90(short a, short b);
extern void Text_Print_8008DEA8(int a);

void Results_PrintAtCursor_801373F4(int arg0) {
    Text_SetPos_8008DE90(D_80139B70_textCursor[0], D_80139B70_textCursor[1]);
    Text_Print_8008DEA8(arg0);
}
