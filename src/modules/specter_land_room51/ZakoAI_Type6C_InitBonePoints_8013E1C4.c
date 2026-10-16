#include "ctx.h"

typedef struct {
    unsigned char pad0[8];
    short bone;                         // bone index for Zako_GetBonePoint_80051640 (D_800F47F0_poseMats)
    short vertex;                       // vertex index for Zako_GetBonePoint_80051640 (-1 = the bone origin)
} Entry;

extern Entry D_8013FC50_bonePoints[];

void ZakoAI_Type6C_InitBonePoints_8013E1C4(void)
{
    Entry *entry = D_8013FC50_bonePoints;

    entry->bone = 10;
    entry->vertex = 0x121;
    entry++;
    entry->bone = 9;
    entry->vertex = 0x102;
    entry++;
    entry->bone = 4;
    entry->vertex = 0x89;
    entry++;
    entry->bone = 6;
    entry->vertex = 0xBF;
    entry++;
    entry->bone = 6;
    entry->vertex = 0xB6;
}
