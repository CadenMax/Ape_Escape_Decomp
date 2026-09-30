#include "ctx.h"

typedef struct Struct8007D29C {
    /* 0x00 */ s32 unk0;
    /* 0x04 */ s32 unk4;
    /* 0x08 */ s32 unk8;
    /* 0x0C */ void (*unkC)(void);
    /* 0x10 */ s32 unk10;
    /* 0x14 */ s32 unk14;
    /* 0x18 */ s32 unk18;
    /* 0x1C */ s32 unk1C;
    /* 0x20 */ s8 unk20;
} Struct8007D29C;

extern void DebugMenu_NoCallback_8007D170(void);
extern s32 DebugMenu_ReadValue_8007D178(s32, s32);

void DebugMenu_BindToggle_8007D29C(Struct8007D29C *arg0, s32 arg1, s32 arg2) {
    arg0->unk20 = arg2;
    arg0->unkC = &DebugMenu_NoCallback_8007D170;
    arg0->unk8 = arg1;
    arg0->unk18 = DebugMenu_ReadValue_8007D178(arg1, arg2);
    arg0->unk1C = 1;
    arg0->unk10 = 0;
    arg0->unk14 = 1;
}
