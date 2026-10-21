#include "ctx.h"
#include "zako.h"

typedef struct SubD8AC {
    u8 pad0[0x10];
    u16 anim4Start;                     // animTable[4].start
} SubD8AC;

extern s32 ZakoAI_Type04_CheckSight_8013D648(Zako *, s32, s32);
extern void ZakoAI_Type04_StartAlert_8013D7D4(Zako *);
extern void ZakoAI_Type04_FacePathPoint_8013D7B4(Zako *, s32);
extern void Zako_NextPathPoint_800584E8(Zako *, s32, s32);

void ZakoAI_Type04_LookForSpike_8013D8AC(Zako *z) {
    s32 sight;
    u32 flags;
    s32 frame;

    sight = ZakoAI_Type04_CheckSight_8013D648(z, 0x600, 1);
    if (sight & 1) {
        ZakoAI_Type04_StartAlert_8013D7D4(z);
        ZakoAI_Type04_FacePathPoint_8013D7B4(z, 0);
        return;
    }

    if (sight & 2) {
        z->state = 6;
        z->anim = 4;
        flags = z->flags.w;
        frame = ((SubD8AC *)z->animTable)->anim4Start;
        z->flags.w = (flags & ~0x40) | ((((flags >> 6) & 1) ^ 1) << 6);
        z->animFrame = frame;
        Zako_NextPathPoint_800584E8(z, 0, frame);
        ZakoAI_Type04_FacePathPoint_8013D7B4(z, 1);
    }
}
