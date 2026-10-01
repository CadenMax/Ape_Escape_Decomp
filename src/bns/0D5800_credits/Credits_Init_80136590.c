#include "ctx.h"

typedef struct {
    u8 unk0;
    s16 unk2;
    s32 unk4;
    s32 unk8;
    s32 unkC;
    s32 unk10;
    s32 unk14;
    s32 unk18;
    s32 unk1C;
    s32 unk20;
} Struct801380C0;

typedef struct {
    s8 data[8];
} Struct8;

extern Struct801380C0 D_801380C0_creditsState;
extern Struct8 D_80137838_vramClearRect;

extern void func_80028870(Struct8 *, int, int, int);
extern void func_800286EC(int);

void Credits_Init_80136590(void) {
    Struct8 rect;

    D_801380C0_creditsState.unk0 = 2;
    D_801380C0_creditsState.unk4 = 0;
    D_801380C0_creditsState.unk8 = 0x3C;
    D_801380C0_creditsState.unkC = 0;
    D_801380C0_creditsState.unk2 = 0;
    D_801380C0_creditsState.unk10 = 0;
    D_801380C0_creditsState.unk14 = 0;
    D_801380C0_creditsState.unk18 = 0;
    D_801380C0_creditsState.unk1C = 0;
    D_801380C0_creditsState.unk20 = 0;
    rect = D_80137838_vramClearRect;
    func_80028870(&rect, 0, 0, 0);
    func_800286EC(0);
}
