#include "ctx.h"

extern void Mem_Sfree_8008C144(u16 *ptr);

extern u16 *D_8013C5B4;
extern u16 *D_8013C5B8;

void Cutscene_FreeWork_80137DF4(void) {
    Mem_Sfree_8008C144(D_8013C5B4);
    Mem_Sfree_8008C144(D_8013C5B8);
}
