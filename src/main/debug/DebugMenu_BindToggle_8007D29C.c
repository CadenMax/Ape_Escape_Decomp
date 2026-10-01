#include "ctx.h"

typedef struct Struct8007D29C {
    s32 unk0; // 0x00
    s32 unk4; // 0x04
    s32 unk8; // 0x08
    void (*unkC)(void); // 0x0C
    s32 unk10; // 0x10
    s32 unk14; // 0x14
    s32 unk18; // 0x18
    s32 unk1C; // 0x1C
    s8 unk20; // 0x20
} Struct8007D29C;

extern void DebugMenu_NoCallback_8007D170(void);
extern s32 DebugMenu_ReadValue_8007D178(s32, s32);

void DebugMenu_BindToggle_8007D29C(Struct8007D29C *item, s32 addr, s32 type) {
    item->unk20 = type;
    item->unkC = &DebugMenu_NoCallback_8007D170;
    item->unk8 = addr;
    item->unk18 = DebugMenu_ReadValue_8007D178(addr, type);
    item->unk1C = 1;
    item->unk10 = 0;
    item->unk14 = 1;
}
