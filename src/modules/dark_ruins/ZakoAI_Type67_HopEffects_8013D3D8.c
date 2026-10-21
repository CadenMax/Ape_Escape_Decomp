#include "ctx.h"
#include "zako.h"

typedef struct AnimFrame {
    u16 start;                          // Zako.animTable entry: first frame
    u16 end;                            // Zako.animTable entry: last frame
} AnimFrame;

extern s32 Player_WithinXZ_80057114(s32, s32, s32);
extern void Obj_PlaySE_80055424(Zako *, s32);
extern void Zako_SpawnEffect_80057524(Zako *, s32, s32, s32, s32);

void ZakoAI_Type67_HopEffects_8013D3D8(Zako *z) {
    s32 frame;

    if (z->state != 2) {
        frame = z->animFrame - ((AnimFrame *)z->animTable)[z->anim].start;
        if (frame == 6) {
            if (Player_WithinXZ_80057114(z->posX, z->posZ, 0x800) != 0) {
                Obj_PlaySE_80055424(z, 0x68);
                return;
            }
        }

        if (frame == 0x15) {
            Zako_SpawnEffect_80057524(z, 5, 0, 0, 0);
        }
    }
}
