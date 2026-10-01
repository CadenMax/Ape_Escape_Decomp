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

void ZakoAI_Type08_SpawnBolt_80140274(Blk8 *pos, Blk8 *vel) {
    s32 idx;
    Ent *bolt;

    idx = ZakoAI_Type08_FindFreeBolt_80140238();
    if (idx != -1) {
        bolt = (Ent *)((u8 *)D_80144AD0_type08Bolts + idx * sizeof(Ent));
        bolt->unk0 = *pos;
        bolt->unk8 = *vel;
        bolt->unk10 = 3;
    }
}
