#include "ctx.h"

extern void Mem_Sfree_8008C144(void *ptr);

extern u8 *D_8013C5B4_work;
extern u8 *D_8013C5B8_workVerts;

void Cutscene_FreeWork_80137DF4(void) {
    Mem_Sfree_8008C144(D_8013C5B4_work);
    Mem_Sfree_8008C144(D_8013C5B8_workVerts); // AllocWork set this to a pointer inside the work block (no caller)
}
