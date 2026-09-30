#include "ctx.h"

extern u32 D_8013C5D8_objectCount;
extern u8 *D_8013C5E4_objectFlags;

void Cutscene_ClearObjectFlags_80139E80(void) {
    u32 i;

    for (i = 0; i < D_8013C5D8_objectCount; i++) {
        D_8013C5E4_objectFlags[i] = 0;
    }
}
