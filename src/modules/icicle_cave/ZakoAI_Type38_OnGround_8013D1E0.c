#include "ctx.h"
#include "zako.h"

typedef struct EntityEntry {
    u16 start;                          // Zako.animTable entry: first frame
    u16 end;                            // Zako.animTable entry: last frame
} EntityEntry;

s32 ZakoAI_Type38_OnGround_8013D1E0(Zako *z) {
    return (u32)(z->animFrame - ((EntityEntry *)z->animTable)[z->anim].start - 9) >= 0x17;
}
