#include "ctx.h"
#include "hud.h"

typedef struct {
    char pad[0x144];
    s32 unk144;
    u8 pad2[1];
    u8 unk149;
} Struct800BBD10;

extern Struct800BBD10 D_800BBD10_messageObjs;
extern HudPanels D_800F4E70_hudPanels;
extern void Mem_Sfree_8008C144(s32 a0);

// // Frees the 0x800 message text buffer D_800BBD10_messageObjs.unk144 (Mem_Sfree), clears unk149 and sets D_800F4E70_hudPanels.flags bit 0x10 again; func_80071A58 runs it when the message window closes.
void MessageObj_FreeText_80071614(void) {
    Mem_Sfree_8008C144(D_800BBD10_messageObjs.unk144);
    D_800BBD10_messageObjs.unk149 = 0;
    D_800F4E70_hudPanels.flags = D_800F4E70_hudPanels.flags | 0x10;
}
