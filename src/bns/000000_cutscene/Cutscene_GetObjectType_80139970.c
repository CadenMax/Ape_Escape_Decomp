#include "ctx.h"
#include "cutscene.h"

extern CutObjEntry *D_8013C5D0_objectEntries;

u8 Cutscene_GetObjectType_80139970(s32 idx) {
    return D_8013C5D0_objectEntries[idx].type;
}
