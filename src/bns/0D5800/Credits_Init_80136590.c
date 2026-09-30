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

extern Struct801380C0 D_801380C0;
extern Struct8 D_80137838_vramClearRect;

extern void func_80028870(Struct8 *, int, int, int);
extern void func_800286EC(int);

void Credits_Init_80136590(void) {
    Struct8 sp10;

    D_801380C0.unk0 = 2;
    D_801380C0.unk4 = 0;
    D_801380C0.unk8 = 0x3C;
    D_801380C0.unkC = 0;
    D_801380C0.unk2 = 0;
    D_801380C0.unk10 = 0;
    D_801380C0.unk14 = 0;
    D_801380C0.unk18 = 0;
    D_801380C0.unk1C = 0;
    D_801380C0.unk20 = 0;
    sp10 = D_80137838_vramClearRect;
    func_80028870(&sp10, 0, 0, 0);
    func_800286EC(0);
}
