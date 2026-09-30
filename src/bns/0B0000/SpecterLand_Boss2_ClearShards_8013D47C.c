#include "ctx.h"

typedef struct Unk8013D47C {
    u8 unk0[10];
    u8 unkA;
    u8 unkB;
} Unk8013D47C;

extern Unk8013D47C D_80144C18_shards[];

void SpecterLand_Boss2_ClearShards_8013D47C(void) {
    s32 i;

    for (i = 0x4F; i >= 0; i--) {
        D_80144C18_shards[i].unkA = 0;
    }
}
