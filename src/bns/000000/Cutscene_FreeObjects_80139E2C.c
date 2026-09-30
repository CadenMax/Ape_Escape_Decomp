#include "ctx.h"

extern void Mem_Sfree_8008C144(u16 *ptr);
extern u16 *D_8013C5E4;
extern u16 *D_8013C5D4;

void Cutscene_FreeObjects_80139E2C(void) {
    Mem_Sfree_8008C144(D_8013C5E4);
    Mem_Sfree_8008C144(D_8013C5D4);
}
