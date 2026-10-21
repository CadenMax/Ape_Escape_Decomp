#include "ctx.h"
#include "zako.h"

typedef struct AnimRange {
    u16 start;
    u16 end;
} AnimRange;

extern s32 ZakoAI_Type0B_IsSpikeOffRidePoint_8013D224(void);
extern s32 ZakoAI_Type0B_IsSpikeOnRidePoint_8013D1C4(Zako *);
extern void Obj_PlaySE_80055424(Zako *, s32);

void ZakoAI_Type0B_ReactToRider_8013D294(Zako *e) {
    if (e->flags.w & 1) {
        if (ZakoAI_Type0B_IsSpikeOffRidePoint_8013D224() != 0) {
            if (e->anim != 1) {
                e->anim = 1;
                e->animFrame = ((AnimRange *)e->animTable)[1].start;
            }

            e->flags.w = e->flags.w & ~1;
        }
    } else if (ZakoAI_Type0B_IsSpikeOnRidePoint_8013D1C4(e) != 0) {
        if (e->anim != 1) {
            e->anim = 1;
            e->animFrame = ((AnimRange *)e->animTable)[1].start;
        }

        e->flags.w = e->flags.w | 1;
    }

    if (e->anim == 1) {
        if (e->animFrame == ((AnimRange *)e->animTable)[e->anim].start + 0xF) {
            Obj_PlaySE_80055424(e, 0xAD);
        } else if (e->animFrame == ((AnimRange *)e->animTable)[e->anim].end) {
            e->anim = 0;
            e->animFrame = ((AnimRange *)e->animTable)[0].start;
        }
    }
}
