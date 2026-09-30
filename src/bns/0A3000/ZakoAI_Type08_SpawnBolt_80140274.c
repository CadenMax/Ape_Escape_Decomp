#include "ctx.h"

typedef struct Blk8 {
    u8 unk0[8];
} Blk8;

typedef struct Ent {
    Blk8 unk0;
    Blk8 unk8;
    s32 unk10;
} Ent;

extern Ent D_80144AD0_type08Bolts[];
extern s32 ZakoAI_Type08_FindFreeBolt_80140238(void);

void ZakoAI_Type08_SpawnBolt_80140274(Blk8 *arg0, Blk8 *arg1) {
    s32 idx;
    Ent *p;

    idx = ZakoAI_Type08_FindFreeBolt_80140238();
    if (idx != -1) {
        p = (Ent *)((u8 *)D_80144AD0_type08Bolts + idx * sizeof(Ent));
        p->unk0 = *arg0;
        p->unk8 = *arg1;
        p->unk10 = 3;
    }
}
