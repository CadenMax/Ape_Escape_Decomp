#include "ctx.h"

typedef struct {
    unsigned char pad0[8];
    short field8;
    short fieldA;
} Entry;

extern Entry D_8013FC50_bonePoints[];

void ZakoAI_Type6C_InitBonePoints_8013E1C4(void)
{
    Entry *entry = D_8013FC50_bonePoints;

    entry->field8 = 10;
    entry->fieldA = 0x121;
    entry++;
    entry->field8 = 9;
    entry->fieldA = 0x102;
    entry++;
    entry->field8 = 4;
    entry->fieldA = 0x89;
    entry++;
    entry->field8 = 6;
    entry->fieldA = 0xBF;
    entry++;
    entry->field8 = 6;
    entry->fieldA = 0xB6;
}
