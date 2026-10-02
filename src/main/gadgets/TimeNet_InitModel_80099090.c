#include "ctx.h"

typedef struct {
    s8 pad[0x14];
    void *boneMats;                     // per-bone MATRIX array (D_800E9D20_boneMats)
} Struct_800E0890;

extern Struct_800E0890 D_800E0890_timeNetModel;
extern s32 D_800E9D20_boneMats;
extern void Model_Bind_80015AE0(void *, s32);

void TimeNet_InitModel_80099090(s32 model) {
    Model_Bind_80015AE0(&D_800E0890_timeNetModel, model);
    D_800E0890_timeNetModel.boneMats = &D_800E9D20_boneMats;
}
