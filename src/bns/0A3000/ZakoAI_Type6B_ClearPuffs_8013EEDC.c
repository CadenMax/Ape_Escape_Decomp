#include "ctx.h"

typedef struct Unk80144A28 {
    u8 unk00[0x10];
    u8 unk10;
    u8 pad[3];
} Unk80144A28;

extern Unk80144A28 D_80144A28_type6BPuffs[];

extern void ZakoAI_Type6B_UpdatePuffs_8013F0CC(void);
extern void Zako_AddFrameHook_800575A8(void (*arg0)(void));

void ZakoAI_Type6B_ClearPuffs_8013EEDC(void) {
    s32 i;

    for (i = 7; i >= 0; i--) {
        D_80144A28_type6BPuffs[i].unk10 = 0;
    }
    Zako_AddFrameHook_800575A8(&ZakoAI_Type6B_UpdatePuffs_8013F0CC);
}
