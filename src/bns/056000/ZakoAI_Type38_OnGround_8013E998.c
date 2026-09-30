#include "ctx.h"
#include "zako.h"

typedef struct AnimEntry {
    u16 unk0;
    u16 unk2;
} AnimEntry;

s32 ZakoAI_Type38_OnGround_8013E998(Zako *z) {
    return ((u32)((u32)z->animFrame - ((AnimEntry *)z->animTable)[z->anim].unk0 - 9) < 0x17U) ^ 1;
}
