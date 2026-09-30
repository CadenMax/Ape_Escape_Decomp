#include "ctx.h"

typedef struct {
    s8 pad[0x14];
    void *unk14;
} Struct_800E0890;

extern Struct_800E0890 D_800E0890;
extern s32 D_800E9D20;
extern void Model_Bind_80015AE0(void *, s32);

void TimeNet_InitModel_80099090(s32 arg0) {
    Model_Bind_80015AE0(&D_800E0890, arg0);
    D_800E0890.unk14 = &D_800E9D20;
}
