#include "ctx.h"

typedef struct Unk80139F08 {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    s32 unkC;
    s32 unk10;
    s32 unk14;
    s32 unk18;
} Unk80139F08;

extern void Model_Bind_80015AE0(void);

void Cutscene_BindModel_80139F08(Unk80139F08 *arg0, s32 arg1) {
    s32 temp;

    Model_Bind_80015AE0();
    temp = arg1 + 0xC;
    arg0->unk4 = temp;
    arg0->unk18 = temp;
}
