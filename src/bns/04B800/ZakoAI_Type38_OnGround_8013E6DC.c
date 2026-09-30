#include "ctx.h"
#include "zako.h"

typedef struct Unk88 {
    u16 unk0;
    u16 unk2;
} Unk88;

s32 ZakoAI_Type38_OnGround_8013E6DC(Zako *arg0) {
    return ((u32) ((arg0->animFrame - ((Unk88 *)arg0->animTable)[arg0->anim].unk0) - 9) < 0x17U) ^ 1;
}
