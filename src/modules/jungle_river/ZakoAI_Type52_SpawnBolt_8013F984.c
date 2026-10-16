#include "ctx.h"

typedef struct Blob8 {
    char data[8];
} Blob8;

typedef struct Entry {
    Blob8 from;                         // bolt start point
    Blob8 to;                           // bolt end point
    s32 life;                           // frames left to draw, 0 = free
} Entry;

extern Entry D_801431B0_type52Bolts[];
extern s32 ZakoAI_Type52_FindFreeBolt_8013F948(void);

void ZakoAI_Type52_SpawnBolt_8013F984(Blob8 *from, Blob8 *to) {
    s32 idx;
    Entry *p;

    idx = ZakoAI_Type52_FindFreeBolt_8013F948();
    if (idx != -1) {
        p = &D_801431B0_type52Bolts[idx];
        p->from = *from;
        p->to = *to;
        p->life = 3;
    }
}
