#include "ctx.h"
#include "zako.h"

typedef struct Struct80052F48Entry {
    u16 unk0;
    u16 unk2;
} Struct80052F48Entry;

extern void Obj_PlaySE_80055424(Zako *, s32);
extern void Zako_SpawnEffect_80057524(Zako *, s32, s32, s32, s32);

// ZakoAI type 0x03: footstep SE 0x45 + dust effect on the first 13 frames of the chase anim
void ZakoAI_Type03_Footsteps_80052F48(Zako *arg0) {
    s32 temp;
    s32 var_v1;
    s32 var_a1;

    temp = arg0->animFrame - ((Struct80052F48Entry *)arg0->animTable)[arg0->anim].unk0;
    if (arg0->type == 3) {
        var_v1 = 4;
        var_a1 = 0;
    } else {
        var_v1 = 8;
        var_a1 = 3;
    }
    if ((temp < 0xD) && ((temp % var_v1) == var_a1)) {
        Obj_PlaySE_80055424(arg0, 0x45);
        Zako_SpawnEffect_80057524(arg0, 4, 0, 0, 0);
    }
}
