#include "ctx.h"

typedef struct Unk80139F44 {
    s16 unk0;
    u8 unk2;
} Unk80139F44;

extern u8 *D_8013C5E4_objectFlags;

void Cutscene_CmdSetObjectFlags_80139F44(u16 *arg0, Unk80139F44 *arg1) {
    s32 i;
    s32 count;

    count = (s32)((u32)(*arg0 - 2) >> 1);
    for (i = 0; i < count; i++) {
        D_8013C5E4_objectFlags[arg1[i].unk0] = arg1[i].unk2;
    }
}
