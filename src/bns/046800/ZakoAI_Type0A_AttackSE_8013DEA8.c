#include "ctx.h"
#include "zako.h"

typedef struct SubEntry {
    u16 unk0;
    u16 unk2;
} SubEntry;

extern void Obj_PlaySE_80055424(Zako *, s32);

void ZakoAI_Type0A_AttackSE_8013DEA8(Zako *arg0) {
    s32 temp;
    s32 var_a1;

    temp = arg0->animFrame - ((SubEntry *)arg0->animTable)[arg0->anim].unk0;
    if (temp == 0x14) {
        var_a1 = 0xB4;
        Obj_PlaySE_80055424(arg0, var_a1);
        return;
    }
    var_a1 = 0x69;
    if (temp == 0x19) {
        Obj_PlaySE_80055424(arg0, var_a1);
    }
}
