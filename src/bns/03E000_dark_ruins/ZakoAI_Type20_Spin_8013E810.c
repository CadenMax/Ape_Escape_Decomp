#include "ctx.h"

typedef struct {
    s32 unk00;
    s32 unk04;
    s32 unk08;
    s32 unk0C;
    s32 unk10;
    s32 unk14;
    s32 unk18;
    s32 unk1C;
    s32 unk20;
} UnkStruct8013E810;

extern UnkStruct8013E810 D_801413F0_type20Stack;

void ZakoAI_Type20_Spin_8013E810(void) {
    s32 temp;

    temp = D_801413F0_type20Stack.unk18 + (((D_801413F0_type20Stack.unk20 + 3) << 12) / 360);
    D_801413F0_type20Stack.unk18 = temp % 4096;
}
