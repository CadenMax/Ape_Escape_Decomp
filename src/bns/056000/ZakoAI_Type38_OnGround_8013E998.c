#include "ctx.h"
#include "zako.h"

typedef struct AnimEntry {
    u16 unk0;
    u16 unk2;
} AnimEntry;

s32 ZakoAI_Type38_OnGround_8013E998(Zako *arg0) {
    return ((u32)((u32)arg0->animFrame - ((AnimEntry *)arg0->animTable)[arg0->anim].unk0 - 9) < 0x17U) ^ 1;
}
