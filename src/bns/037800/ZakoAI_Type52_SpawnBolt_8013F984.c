#include "ctx.h"

typedef struct Blob8 {
    char data[8];
} Blob8;

typedef struct Entry {
    Blob8 a;
    Blob8 b;
    s32 c;
} Entry;

extern Entry D_801431B0_type52Bolts[];
extern s32 ZakoAI_Type52_FindFreeBolt_8013F948(void);

void ZakoAI_Type52_SpawnBolt_8013F984(Blob8 *arg0, Blob8 *arg1) {
    s32 idx;
    Entry *p;

    idx = ZakoAI_Type52_FindFreeBolt_8013F948();
    if (idx != -1) {
        p = &D_801431B0_type52Bolts[idx];
        p->a = *arg0;
        p->b = *arg1;
        p->c = 3;
    }
}
