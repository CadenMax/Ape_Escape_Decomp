#include "ctx.h"
#include "zako.h"

typedef struct AnimEntry {
    u16 start;                          // Zako.animTable entry: first frame
    u16 end;                            // Zako.animTable entry: last frame
} AnimEntry;

s32 ZakoAI_Type38_OnGround_8013E998(Zako *z) {
    return ((u32)((u32)z->animFrame - ((AnimEntry *)z->animTable)[z->anim].start - 9) < 0x17U) ^ 1;
}
