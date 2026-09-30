#include "ctx.h"
#include "zako.h"

typedef struct AnimFrame {
    u16 frame;
    u16 unk02;
} AnimFrame;

extern s32 Player_WithinXZ_80057114(s32, s32, s32);
extern void Obj_PlaySE_80055424(Zako *, s32);
extern void Zako_SpawnEffect_80057524(Zako *, s32, s32, s32, s32);

void ZakoAI_Type67_StepEffects_8013D3D8(Zako *arg0) {
    s32 temp_s1;

    if (arg0->state != 2) {
        temp_s1 = arg0->animFrame - ((AnimFrame *)arg0->animTable)[arg0->anim].frame;
        if (temp_s1 == 6) {
            if (Player_WithinXZ_80057114(arg0->posX, arg0->posZ, 0x800) != 0) {
                Obj_PlaySE_80055424(arg0, 0x68);
                return;
            }
        }
        if (temp_s1 == 0x15) {
            Zako_SpawnEffect_80057524(arg0, 5, 0, 0, 0);
        }
    }
}
