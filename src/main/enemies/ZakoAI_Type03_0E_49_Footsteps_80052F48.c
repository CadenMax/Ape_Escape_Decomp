#include "ctx.h"
#include "zako.h"

typedef struct Struct80052F48Entry {
    u16 start;                          // first frame of the animation
    u16 end;                            // last frame of the animation
} Struct80052F48Entry;

extern void Obj_PlaySE_80055424(Zako *, s32);
extern void Zako_SpawnEffect_80057524(Zako *, s32, s32, s32, s32);

// ZakoAI type 0x03: footstep SE 0x45 + dust effect on the first 13 frames of the chase anim
void ZakoAI_Type03_0E_49_Footsteps_80052F48(Zako *z) {
    s32 frame;
    s32 period;
    s32 phase;

    frame = z->animFrame - ((Struct80052F48Entry *)z->animTable)[z->anim].start;
    if (z->type == 3) {
        period = 4;
        phase = 0;
    } else {
        period = 8;
        phase = 3;
    }
    if ((frame < 0xD) && ((frame % period) == phase)) {
        Obj_PlaySE_80055424(z, 0x45);
        Zako_SpawnEffect_80057524(z, 4, 0, 0, 0);
    }
}
