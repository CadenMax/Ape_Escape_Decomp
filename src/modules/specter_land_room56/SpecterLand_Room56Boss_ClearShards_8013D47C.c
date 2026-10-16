#include "ctx.h"
#include "room56boss.h"

extern Room56BossShard D_80144C18_shards[];

void SpecterLand_Room56Boss_ClearShards_8013D47C(void) {
    s32 i;

    for (i = 0x4F; i >= 0; i--) {
        D_80144C18_shards[i].life = 0;
    }
}
