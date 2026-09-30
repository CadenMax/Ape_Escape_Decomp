#include "ctx.h"

typedef struct {
    s16 unk0;
    s16 unk2;
    u8 unk4[0x20];
} Unk80141;

extern Unk80141 D_801416E8_emptySlotLabels[2];
extern void MemCard_DrawText_80136000(void *, s16, s32, s32);

s32 MemCard_DrawEmptySlot_80140124(s32 slot) {
    s32 yOff;

    yOff = slot * 0x30;
    D_801416E8_emptySlotLabels[0].unk4[4] = slot + 0x6B;
    MemCard_DrawText_80136000(D_801416E8_emptySlotLabels[0].unk4, D_801416E8_emptySlotLabels[0].unk0, D_801416E8_emptySlotLabels[0].unk2 + yOff, 1);
    MemCard_DrawText_80136000(D_801416E8_emptySlotLabels[1].unk4, D_801416E8_emptySlotLabels[1].unk0, D_801416E8_emptySlotLabels[1].unk2 + yOff, 0);
    return 0;
}
