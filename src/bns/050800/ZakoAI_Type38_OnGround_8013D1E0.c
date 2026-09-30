#include "ctx.h"
#include "zako.h"

typedef struct EntityEntry {
    u16 unk0;
    u16 unk2;
} EntityEntry;

s32 ZakoAI_Type38_OnGround_8013D1E0(Zako *arg0) {
    return (u32)(arg0->animFrame - ((EntityEntry *)arg0->animTable)[arg0->anim].unk0 - 9) >= 0x17;
}
