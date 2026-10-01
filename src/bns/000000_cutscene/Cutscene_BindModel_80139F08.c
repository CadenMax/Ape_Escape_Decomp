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

void Cutscene_BindModel_80139F08(Unk80139F08 *obj, s32 model) {
    s32 data;

    Model_Bind_80015AE0();
    data = model + 0xC;
    obj->unk4 = data;
    obj->unk18 = data;
}
