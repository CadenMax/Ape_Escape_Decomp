#include "ctx.h"

extern u8 *D_8013C5E4_objectFlags;

u8 Cutscene_GetObjectFlags_80139E64(s32 arg0) {
    return D_8013C5E4_objectFlags[arg0];
}
