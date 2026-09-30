#include "ctx.h"

typedef struct {
    char pad[0x144];
    s32 unk144;
    u8 pad2[1];
    u8 unk149;
} Struct800BBD10;

typedef struct {
    char pad[0x20];
    s32 unk20;
} Struct800F4E70;

extern Struct800BBD10 D_800BBD10_messageObjs;
extern Struct800F4E70 D_800F4E70_hudPanels;
extern void Mem_Sfree_8008C144(s32 a0);

// // Frees the 0x800 message text buffer D_800BBD10_messageObjs.unk144 (Mem_Sfree), clears unk149 and sets D_800F4E70_hudPanels.unk20 bit 0x10 again; func_80071A58 runs it when the message window closes.
void MessageObj_FreeText_80071614(void) {
    Mem_Sfree_8008C144(D_800BBD10_messageObjs.unk144);
    D_800BBD10_messageObjs.unk149 = 0;
    D_800F4E70_hudPanels.unk20 = D_800F4E70_hudPanels.unk20 | 0x10;
}
