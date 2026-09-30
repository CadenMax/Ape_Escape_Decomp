#include "ctx.h"
#include "zako.h"

extern void ZakoAI_Type28_SpawnShot_8013EE30(Zako *, s32, s32);
extern void Obj_PlaySE_80055424(Zako *, s32);

void ZakoAI_Type28_Attack_8013F36C(Zako *arg0) {
    arg0->unk8F++;
    if ((u8)arg0->unk8F < 2) {
        ZakoAI_Type28_SpawnShot_8013EE30(arg0, 0x46, 0xA0);
        Obj_PlaySE_80055424(arg0, 0x4B);
    } else {
        Obj_PlaySE_80055424(arg0, 0x48);
    }
}
