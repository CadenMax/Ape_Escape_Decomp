#include "ctx.h"

typedef struct {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    s32 unkC;
    s32 unk10;
} Struct_800F5B60;

extern Struct_800F5B60 D_800F5B60;

void Cutscene_SetRoomData_8009B8A8(s32 arg0) {
    D_800F5B60.unk0 = 0;
    D_800F5B60.unk8 = arg0;
    D_800F5B60.unkC = 0;
    D_800F5B60.unk10 = 0;
}
