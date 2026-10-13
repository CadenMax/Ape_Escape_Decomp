#include "ctx.h"
#include "scriptctl.h"

extern ScriptCtl D_80138CE0_scriptCtl;

extern void Text_SetPos_8008DE90(s16 arg0, s16 arg1);
extern void Text_Print_8008DEA8(s32 arg0);

void NewGadget_PrintBold_80137330(s32 str) {
    Text_SetPos_8008DE90(D_80138CE0_scriptCtl.x, D_80138CE0_scriptCtl.y);
    Text_Print_8008DEA8(str);
    Text_SetPos_8008DE90((s16) (D_80138CE0_scriptCtl.x + 1), D_80138CE0_scriptCtl.y);
    Text_Print_8008DEA8(str);
}
