#include "ctx.h"
#include "zako.h"

typedef struct Unk88 {
    u16 start;                          // Zako.animTable entry: first frame
    u16 unk2;
} Unk88;

s32 ZakoAI_Type38_OnGround_8013E6DC(Zako *z) {
    return ((u32) ((z->animFrame - ((Unk88 *)z->animTable)[z->anim].start) - 9) < 0x17U) ^ 1;
}
