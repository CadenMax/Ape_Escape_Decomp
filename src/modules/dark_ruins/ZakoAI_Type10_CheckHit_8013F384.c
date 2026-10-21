#include "ctx.h"
#include "zako.h"

typedef struct AnimEntry {
    u16 start;                          // Zako.animTable entry: first frame
    u16 unk2;
} AnimEntry;

extern void Zako_TakeHit_80052600(Zako *);
extern void Zako_PlayHitEffect_80052884(Zako *);

s32 ZakoAI_Type10_CheckHit_8013F384(Zako *self) {
    if ((self->contact >> 0x1C) == 0xB) {
        self->flags.w = self->flags.w & 0xFF3FFFFF;
        self->prevAnim = self->anim;
        self->anim = self->hitAnim;
        self->animFrame = ((AnimEntry *)self->animTable)[self->anim].start;
        Zako_TakeHit_80052600(self);
        Zako_PlayHitEffect_80052884(self);
        return 1;
    }

    return 0;
}
