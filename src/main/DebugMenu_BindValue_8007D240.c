#include "ctx.h"

typedef struct Struct8007D240 {
    /* 0x00 */ s32 unk0;
    /* 0x04 */ s32 unk4;
    /* 0x08 */ s32 unk8;
    /* 0x0C */ void (*unkC)(void);
    /* 0x10 */ s32 unk10;
    /* 0x14 */ s32 unk14;
    /* 0x18 */ s32 unk18;
    /* 0x1C */ s32 unk1C;
    /* 0x20 */ s8 unk20;
} Struct8007D240;

extern void DebugMenu_NoCallback_8007D170(void);
extern s32 DebugMenu_ReadValue_8007D178(s32 arg0, s32 arg1);

void DebugMenu_BindValue_8007D240(Struct8007D240 *item, s32 addr, s32 type) {
    item->unk20 = type;
    item->unkC = &DebugMenu_NoCallback_8007D170;
    item->unk8 = addr;
    item->unk18 = DebugMenu_ReadValue_8007D178(addr, type);
    item->unk10 = -0x270F;
    item->unk14 = 0x270F;
    item->unk1C = 1;
}
