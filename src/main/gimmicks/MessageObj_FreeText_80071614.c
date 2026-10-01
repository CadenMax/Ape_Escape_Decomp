#include "ctx.h"
#include "roomobj.h"
#include "hud.h"

extern MessageObjs D_800BBD10_messageObjs;
extern HudPanels D_800F4E70_hudPanels;
extern void Mem_Sfree_8008C144(s32 a0);

// Frees the 0x800 message text buffer D_800BBD10_messageObjs.text (Mem_Sfree), clears readState and sets D_800F4E70_hudPanels.flags bit 0x10 again; MessageObj_DrawAll_80071A58 runs it when the message window closes.
void MessageObj_FreeText_80071614(void) {
    Mem_Sfree_8008C144(D_800BBD10_messageObjs.text);
    D_800BBD10_messageObjs.readState = 0;
    D_800F4E70_hudPanels.flags = D_800F4E70_hudPanels.flags | 0x10;
}
