#include "ctx.h"

extern void Mem_Sfree_8008C144(u16 *ptr);
extern u16 *D_8013C5E4_objectFlags;
extern u16 *D_8013C5D4_objects;

void Cutscene_FreeObjects_80139E2C(void) {
    Mem_Sfree_8008C144(D_8013C5E4_objectFlags);
    Mem_Sfree_8008C144(D_8013C5D4_objects);
}
