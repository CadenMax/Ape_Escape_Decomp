#include "ctx.h"
#include "zako.h"

extern void ZakoAI_Type28_FireShot_80140A90(Zako *, int, int);
extern void Obj_PlaySE_80055424(Zako *, int);

void ZakoAI_Type28_Fire_80140FD4(Zako *z) {
    u8 count;

    count = z->unk8F + 1;
    z->unk8F = count;

    if (count < 2) {
        ZakoAI_Type28_FireShot_80140A90(z, 0x46, 0xA0);
        Obj_PlaySE_80055424(z, 0x4B);
    } else {
        Obj_PlaySE_80055424(z, 0x48);
    }
}
