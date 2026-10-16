#include "ctx.h"
#include "scriptctl.h"

extern ScriptCtl D_80139B70_scriptCtl;
extern void Text_SetPos_8008DE90(short a, short b);
extern void Text_Print_8008DEA8(int a);

void Results_PrintAtCursor_801373F4(int str) {
    Text_SetPos_8008DE90(D_80139B70_scriptCtl.x, D_80139B70_scriptCtl.y);
    Text_Print_8008DEA8(str);
}
