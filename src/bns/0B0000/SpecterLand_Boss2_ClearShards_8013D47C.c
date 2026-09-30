#include "ctx.h"
#include "specterboss2.h"

extern Boss2Shard D_80144C18_shards[];

void SpecterLand_Boss2_ClearShards_8013D47C(void) {
    s32 i;

    for (i = 0x4F; i >= 0; i--) {
        D_80144C18_shards[i].life = 0;
    }
}
