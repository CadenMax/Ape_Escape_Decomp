#include "ctx.h"
#include "zako.h"

extern void ZakoAI_Type28_FireShot_80140A90(Zako *, int, int);
extern void Obj_PlaySE_80055424(Zako *, int);

void ZakoAI_Type28_Fire_80140FD4(Zako *arg0) {
    u8 temp;

    temp = arg0->unk8F + 1;
    arg0->unk8F = temp;
    if (temp < 2) {
        ZakoAI_Type28_FireShot_80140A90(arg0, 0x46, 0xA0);
        Obj_PlaySE_80055424(arg0, 0x4B);
    } else {
        Obj_PlaySE_80055424(arg0, 0x48);
    }
}
