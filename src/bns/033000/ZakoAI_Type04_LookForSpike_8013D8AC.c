#include "ctx.h"
#include "zako.h"

typedef struct SubD8AC {
    u8 pad0[0x10];
    u16 unk10;
} SubD8AC;

extern s32 ZakoAI_Type04_CheckSight_8013D648(Zako *, s32, s32);
extern void ZakoAI_Type04_StartAlert_8013D7D4(Zako *);
extern void ZakoAI_Type04_FacePathPoint_8013D7B4(Zako *, s32);
extern void Zako_NextPathPoint_800584E8(Zako *, s32, s32);

void ZakoAI_Type04_LookForSpike_8013D8AC(Zako *arg0) {
    s32 temp;
    u32 flags;
    s32 val;

    temp = ZakoAI_Type04_CheckSight_8013D648(arg0, 0x600, 1);
    if (temp & 1) {
        ZakoAI_Type04_StartAlert_8013D7D4(arg0);
        ZakoAI_Type04_FacePathPoint_8013D7B4(arg0, 0);
        return;
    }
    if (temp & 2) {
        arg0->state = 6;
        arg0->anim = 4;
        flags = arg0->flags.w;
        val = ((SubD8AC *)arg0->animTable)->unk10;
        arg0->flags.w = (flags & ~0x40) | ((((flags >> 6) & 1) ^ 1) << 6);
        arg0->animFrame = val;
        Zako_NextPathPoint_800584E8(arg0, 0, val);
        ZakoAI_Type04_FacePathPoint_8013D7B4(arg0, 1);
    }
}
