#include "ctx.h"

extern u8 *D_8013C5E4_objectFlags;

u8 Cutscene_GetObjectFlags_80139E64(s32 idx) {
    return D_8013C5E4_objectFlags[idx];
}
