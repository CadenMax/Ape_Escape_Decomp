#include "ctx.h"
#include "zako.h"

typedef struct EntityEntry {
    u16 unk0;
    u16 unk2;
} EntityEntry;

s32 ZakoAI_Type38_OnGround_8013D1E0(Zako *z) {
    return (u32)(z->animFrame - ((EntityEntry *)z->animTable)[z->anim].unk0 - 9) >= 0x17;
}
