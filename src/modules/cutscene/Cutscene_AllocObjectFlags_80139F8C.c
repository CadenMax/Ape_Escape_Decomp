#include "ctx.h"

extern u8 *Mem_Smalloc_8008C17C();
extern void Cutscene_ClearObjectFlags_80139E80(void);
extern u8 *D_8013C5E4_objectFlags;

void Cutscene_AllocObjectFlags_80139F8C(void) {
    u8 **p = &D_8013C5E4_objectFlags;
    *p = Mem_Smalloc_8008C17C(); // size = Cutscene_BindObjects' object count, passed in a0 and never touched here
    Cutscene_ClearObjectFlags_80139E80();
}
